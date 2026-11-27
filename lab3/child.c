#include "common.h"

#include <fcntl.h>
#include <limits.h>
#include <stdio.h>
#include <sys/mman.h>

int send_result(SharedData *data, sem_t *empty, sem_t *ready,
                long long sum, State state) {
    if (sem_wait(empty) < 0) return 1;
    data->sum = sum;
    data->state = state;
    return sem_post(ready) < 0;
}

int calculate(SharedData *data, sem_t *empty, sem_t *ready) {
    long long number = 0, sum = 0;
    int sign = 1, has_number = 0, has_sign = 0, has_line = 0;
    char c;
    ssize_t count;

    do {
        count = read(STDIN_FILENO, &c, 1);
        if (count < 0) return 1;
        if (count == 0) c = '\n';

        if (c >= '0' && c <= '9') {
            number = number * 10 + (c - '0');
            if (number > (sign > 0 ? INT_MAX : -(long long)INT_MIN)) return 1;
            has_number = 1;
        } else if (c == '-' || c == '+') {
            if (has_number || has_sign) return 1;
            sign = c == '-' ? -1 : 1;
            has_sign = 1;
        } else if (c == ' ' || c == '\t' || c == '\r' || c == '\n') {
            if (has_sign && !has_number) return 1;
            if (has_number) {
                long long value = sign * number;
                if ((value > 0 && sum > LLONG_MAX - value) ||
                    (value < 0 && sum < LLONG_MIN - value)) return 1;
                sum += value;
                has_line = 1;
            }
            number = 0;
            sign = 1;
            has_number = 0;
            has_sign = 0;
            if (c == '\n' && has_line) {
                if (send_result(data, empty, ready, sum, RESULT) != 0) return 1;
                sum = 0;
                has_line = 0;
            }
        } else {
            return 1;
        }
    } while (count > 0);
    return 0;
}

int main(int argc, char *argv[]) {
    (void)argc;
    sem_t *ready = sem_open(argv[3], 0);
    if (ready == SEM_FAILED) {
        perror("sem_open ready");
        return 1;
    }
    sem_t *empty = sem_open(argv[2], 0);
    if (empty == SEM_FAILED) perror("sem_open empty");
    int memory = shm_open(argv[1], O_RDWR, 0600);
    SharedData *data = MAP_FAILED;
    if (memory != -1) {
        data = mmap(NULL, sizeof(SharedData), PROT_READ | PROT_WRITE,
                    MAP_SHARED, memory, 0);
        if (data == MAP_FAILED) perror("mmap");
        close(memory);
    } else {
        perror("shm_open");
    }

    int result = 1;
    if (empty != SEM_FAILED && data != MAP_FAILED) {
        result = calculate(data, empty, ready);
        if (send_result(data, empty, ready, 0, result == 0 ? FINISH : READ_ERROR) != 0) {
            result = 1;
        }
    } else {
        sem_post(ready);
    }

    if (data != MAP_FAILED) munmap(data, sizeof(SharedData));
    if (empty != SEM_FAILED) sem_close(empty);
    sem_close(ready);
    return result;
}
