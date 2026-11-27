#include <dlfcn.h>
#include <stdio.h>

typedef float (*PiFunc)(int);
typedef float (*AreaFunc)(float, float);

int main(void) {
    char *paths[] = {"./lib1.dylib", "./lib2.dylib"};
    int lib_version = 0;
    int command;

    do {
        void *lib = dlopen(paths[lib_version], RTLD_NOW);

        PiFunc pi = (PiFunc)dlsym(lib, "pi");
        AreaFunc area = (AreaFunc)dlsym(lib, "area");
        if (!pi || !area) {
            printf("Не нашлось pi или area в %s\n , сорян :(", paths[lib_version]);
            dlclose(lib);
            return 1;
        }

        command = -1;
        while (scanf("%d", &command) == 1 && command != 0) {
            if (command == 1) {
                int k;
                if (scanf("%d", &k) != 1) break;
                printf("%.7g\n", pi(k));
            } else if (command == 2) {
                float a, b;
                if (scanf("%f %f", &a, &b) != 2) break;
                printf("%.7g\n", area(a, b));
            }
        }

        dlclose(lib);
        lib_version = 1 - lib_version;
    } while (command == 0);

    return 0;
}
