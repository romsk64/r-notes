#include <stdio.h>
#include <stddef.h>


int main(int argc, char *argv[]) {
    if (argc == 1)
        return 1;

    char *filename;
    uint32_t flags;

    for (int i = 0; i < argc; i++) {
        if (strcmp(argv[i], "--no-addr") == 0) { /* не писать адрес */
            return 0;
        }

        else {
            filename = argv[i];
        }
    }

    FILE *file = fopen(filename, "r");
    return 0;
}
