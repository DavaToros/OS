#include <semaphore.h>
#include <unistd.h>

typedef enum { RESULT, FINISH, READ_ERROR } State;

typedef struct {
    long long sum;
    State state;
} SharedData;

void make_name(char *name, char kind) {
    name[0] = '/';
    name[1] = 'l';
    name[2] = '3';
    name[3] = kind;
    name[4] = '_';

    char digits[20];
    int count = 0;
    unsigned long pid = (unsigned long)getpid();
    do {
        digits[count++] = '0' + pid % 10;
        pid /= 10;
    } while (pid > 0);

    int position = 5;
    while (count > 0) name[position++] = digits[--count];
    name[position] = '\0';
}
