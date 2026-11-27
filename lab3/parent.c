#include "common.h"

#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/mman.h>
#include <sys/wait.h>

int print_number(long long number) {
    char buffer[32];
    size_t position = sizeof(buffer) - 1;
    int negative = number < 0;
    buffer[position] = '\n';

    do {
        int digit = number % 10;
        if (digit < 0) digit = -digit;
        buffer[--position] = '0' + digit;
        number /= 10;
    } while (number != 0);
    if (negative) buffer[--position] = '-';

    for (; position < sizeof(buffer); position++) {
        if (write(STDOUT_FILENO, &buffer[position], 1) != 1) return 1;
    }
    return 0;
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: ./parent filename\n");
        return 1;
    }

    int file = open(argv[1], O_RDONLY);
    if (file == -1) {
        perror("open");
        return 1;
    }

    char memory_name[32], empty_name[32], ready_name[32];
    make_name(memory_name, 'm');
    make_name(empty_name, 'e');
    make_name(ready_name, 'r');

    int result = 1;
    pid_t pid = -1;
    SharedData *data = MAP_FAILED;
    sem_t *empty = SEM_FAILED, *ready = SEM_FAILED;
    int memory = shm_open(memory_name, O_CREAT | O_EXCL | O_RDWR, 0600);

    if (memory != -1 && ftruncate(memory, sizeof(SharedData)) == 0) {
        data = mmap(NULL, sizeof(SharedData), PROT_READ | PROT_WRITE,
                    MAP_SHARED, memory, 0);
    }
    if (data == MAP_FAILED) {
        perror("shared memory");
    } else {
        data->sum = 0;
        data->state = READ_ERROR;
        empty = sem_open(empty_name, O_CREAT | O_EXCL, 0600, 1);
        if (empty == SEM_FAILED) perror("sem_open empty");
        ready = sem_open(ready_name, O_CREAT | O_EXCL, 0600, 0);
        if (ready == SEM_FAILED) perror("sem_open ready");
    }


    if (empty != SEM_FAILED && ready != SEM_FAILED) {
        pid = fork();
        if (pid == -1) perror("fork");
    }

    if (pid == 0) {
        if (dup2(file, STDIN_FILENO) != -1) {
            if (file != STDIN_FILENO) close(file);
            close(memory);
            char *args[] = {"./child", memory_name, empty_name, ready_name, NULL};
            execv("./child", args);
            perror("execv");
        } else {
            perror("dup2");
        }
        data->state = READ_ERROR;
        sem_post(ready);
        exit(1);
    }

    if (pid > 0) {
        while (sem_wait(ready) == 0) {
            if (data->state == FINISH) {
                result = 0;
                break;
            }
            if (data->state == READ_ERROR) break;
            if (print_number(data->sum) != 0) {
                perror("write");
                break;
            }
            if (sem_post(empty) < 0) {
                perror("sem_post");
                break;
            }
        }

        if (waitpid(pid, NULL, 0) == -1) {
            perror("waitpid");
            result = 1;
        }
    }

    if (close(file) == -1) {
        perror("close");
        result = 1;
    }
    if (data != MAP_FAILED) munmap(data, sizeof(SharedData));
    if (empty != SEM_FAILED) {
        sem_close(empty);
        sem_unlink(empty_name);
    }
    if (ready != SEM_FAILED) {
        sem_close(ready);
        sem_unlink(ready_name);
    }
    if (memory != -1) {
        close(memory);
        shm_unlink(memory_name);
    }
    if (result != 0) fprintf(stderr, "Cannot process input file\n");
    return result;
}
