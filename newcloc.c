// new cloc on C

#include <stdio.h>
#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include <windows.h>


typedef struct MappedFile {
    char *filename;
    HANDLE hFile;
    HANDLE hMappedFile;
} MappedFile;


int main(int argc, char **argv) {
    if (argc == 1) {
        fprintf(stderr, "No filename!");
        return 1;
    }

    return 0;
}
