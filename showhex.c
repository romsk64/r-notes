#include <stdio.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include <stdbool.h>

#if defined(_WIN32) || defined(_WIN64)
#   include <windows.h>
#endif

#define FLAG_NOT_WRITE_ADDRESS 0 /* не писать адреса */
#define FLAG_NOT_WRITE_ASCII   1 /* не писать столбец с ASCII символами */


void printHex(uint8_t *content, const size_t contentLength, uint32_t flags) {
    if (!content) {
        return;
    }

    uint8_t *originalContentPointer = content;
    size_t reading;

    if (!(flags & (1u << FLAG_NOT_WRITE_ADDRESS))) {
        /* один пробел - отделение от левой части */
        /* три - для отделения от правой части */
        /* еще восемь под адрес */
        printf(
            "            00 01 02 03 04 05 06 07 08 09 0A 0B 0C 0D 0E 0F\n"
        );
    }

    for (size_t i = 0; i < contentLength; i += 16, content += 16) {
        size_t remaining = contentLength - i;
        reading = (remaining < 16) ? remaining : 16;

        if (!(flags & (1u << FLAG_NOT_WRITE_ADDRESS))) {
            printf(" %08zX   ", i);
        }

        for (uint_least8_t j = 0; j < 16; j++) {
            if (!j) {
                printf("%02X", content[j]);
            }
            else if (j < reading) {
                printf(" %02X", content[j]);
            }
            else {
                printf("   ");
            }
        }

        if (!(flags & (1u << FLAG_NOT_WRITE_ASCII))) {
            printf("\t");

            for (uint_least8_t j = 0; j < 16; j++) {
                /* 32 - SPACE, 127 - DEL */
                if (content[j] > 32 && content[j] < 127) {
                    if (!j) {
                        printf("%c", content[j]);
                    }
                    else {
                        printf(" %c", content[j]);
                    }
                }
                else {
                    if (!j) {
                        printf(".");
                    }
                    else {
                        printf(" .");
                    }
                }
            }
        }

        printf("\n");
    }
}

int main(int argc, char *argv[]) {
    if (argc == 1) {
        printf("Incorrect usage!\n");
        return 1;
    }

    char *filename = NULL;
    uint32_t flags = 0;

    for (int i = 0; i < argc; i++) {
        if (strcmp(argv[i], "--no-addr") == 0) {
            flags |= 1u << FLAG_NOT_WRITE_ADDRESS;
        }

        else if (strcmp(argv[i], "--no-ascii") == 0) {
            flags |= 1u << FLAG_NOT_WRITE_ASCII;
        }

        else if (strcmp(argv[i], "-p") == 0
                || strcmp(argv[i], "--plain") == 0) {
            flags |= 1u << FLAG_NOT_WRITE_ADDRESS;
            flags |= 1u << FLAG_NOT_WRITE_ASCII;
        }

        else {
            filename = argv[i];
        }
    }

    uint8_t content;

#if defined(_WIN32) || defined(_WIN64)
        HANDLE hFile = CreateFileW();
#endif

    printHex(..., flags);

    return 0;
}
