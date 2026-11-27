#include <stdio.h>

float pi(int k);
float area(float a, float b);

int main(void) {
    int command;
    while (scanf("%d", &command) == 1) {
        if (command == 1) {
            int k;
            if (scanf("%d", &k) != 1 || k <= 0) break;
            printf("%.7g\n", pi(k));
        } else if (command == 2) {
            float a, b;
            if (scanf("%f %f", &a, &b) != 2 || a <= 0 || b <= 0) break;
            printf("%.7g\n", area(a, b));
        }
    }
    return 0;
}
