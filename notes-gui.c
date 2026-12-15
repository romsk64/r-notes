#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include <windows.h>
#include <ui.h>

#define MEMORY_ALLOCATION_ERROR 10
#define FILE_OPENING_ERROR 20

#if defined(_WIN32) || defined(_WIN64)
    #define DIRECTORY_SEPARATOR '\\'
#elif defined(__linux__)
    #define DIRECTORY_SEPARATOR '/'
#endif


inline wchar_t *utf8toUtf16(const char *source) {
}


// функция для получения пути к имполняемому файлу
char *getExeFilePath(void) {
    DWORD size = MAX_PATH;
    wchar_t *buffer = NULL; // потом сделать

    return ...;
}


// функция для того чтобы обрезать путь до голой директории без имени файла
// аллоцирует динамическую память
// принимает аллокатор, при ошибках он обязан отдавать NULL
char *filesystemPathGetDir(const char *path, void *(*memalloc)(size_t size)) {
    if (!path) {
        return NULL;
    }
    if (!memalloc) {
        memalloc = malloc;
    }

#if defined(_WIN32) || defined(_WIN64)
    const char *lastDirectorySeparator = strrchr(path, '\\');
#elif defined(__linux__)
    const char *lastDirectorySeparator = strrchr(path, '/');
#endif

    if (!lastDirectorySeparator) {
        char *result = memalloc(16);
        if (!result) {
            return NULL;
        }

        result[0] = '.';
        result[1] = '\0';
        return result;
    }

#if defined(_WIN32) || defined(_WIN64)
    if (lastDirectorySeparator == path && *lastDirectorySeparator == '\\') {
        char *result = memalloc(16);
        if (!result) {
            return NULL;
        }

        result[0] = '\\';
        result[1] = '\0';
        return result;
    }
#elif defined(__linux__)
    if (lastDirectorySeparator == path && *lastDirectorySeparator == '/') {
        char *result = memalloc(16);
        if (!result) {
            return NULL;
        }

        result[0] = '/';
        result[1] = '\0';
        return result;
    }
#endif

    ptrdiff_t directorySeparatorIndex = lastDirectorySeparator - path;
    char *result = memalloc((size_t)directorySeparatorIndex + 1);
    if (!result) {
        return NULL;
    }

    memcpy(result, path, directorySeparatorIndex);
    result[directorySeparatorIndex] = '\0';

    return result;
}

// функция которая обрезает путь до родительской директории
// аллоцирует динамическую память
// при ошибке возвращает NULL
char *filesystemPathJoinParent(
    const char *path,
    void *(*memalloc)(size_t size)
) {
    if (!path) {
        return NULL;
    }
    if (!memalloc) {
        memalloc = malloc;
    }

    size_t i = strlen(path) - 1;
    size_t pathLength = strlen(path);
    while (i != (size_t)-1) {
        if (!isspace(path[i])) {
            if (path[i] == DIRECTORY_SEPARATOR) {
                pathLength = i;
            }
            else {
                break;
            }
        }

        i--;
    }

    // char *directorySeparatorPointer = strrchr(path, DIRECTORY_SEPARATOR);
    // if (!directorySeparatorPointer) {
    //     return NULL;
    // }
    char *directorySeparatorPointer = &(path[pathLength - 1]);
    i = 0;
    while (i != DIRECTORY_SEPARATOR) {
        directorySeparatorPointer--;
        // потом короче доделать тут логику
    }

    // это уже некорректно будет скорее всего когда я доделаю цикл
    uintptr_t directorySeparatorIndex = directorySeparatorPointer - path;

    char *result = memalloc(
        (size_t)((directorySeparatorIndex + (size_t)15u) & ~(size_t)15u)
    );
    if (!result) {
        return NULL;
    }

    memcpy(result, path, directorySeparatorIndex + 1);
    result[directorySeparatorIndex] = '\0';

    return result;
}


char *filesystemPathJoin(const char *src)
/* короче я задолбался писать это как единую функцию так что ждите
 * гордую систему с кучей различных функций
 */
// // функция для сохранения файла заметки
// int NotesGuiLogicSaveNote(
//     const char *exeFilePath,
//     const char *noteName,
//     char *noteText,
//     size_t noteTextLength
// ) {
//     if (noteName == NULL || exeFilePath == NULL || noteText == NULL) {
//         return 1;
//     }
//
//     char *notePath = (char *)malloc(
//         ((strlen(exeFilePath) + strlen(noteName)
//             + strlen(".txt") + strlen("notes/")) + 15u) & ~15u
//     );
//     if (notePath == NULL) {
//         return MEMORY_ALLOCATION_ERROR;
//     }
//
//     // преобразование старого пути к новому
//     memcpy(notePath, exeFilePath, strlen(exeFilePath));
//     memcpy(notePath + strlen(exeFilePath), "\0", 1);
//     {
// #if defined(_WIN32) || defined(_WIN64)
//         size_t i = strlen(notePath);
//         while (i != SIZE_MAX) {
//             if (notePath[i] == '\\') {
//                 if (strncmp(
//                     &notePath[i - strlen("bin\\")], "bin\\", strlen("bin\\")
//                 ) == 0) {
//                     i -= strlen("bin\\");
//                 }
//
//                 notePath[i] = '\0';
//                 break;
//             }
//
//             i--;
//         }
//     }
//     strcat(notePath, "notes\\");
// #elif defined(__linux__)
//         size_t i = strlen(notePath);
//         while (i != SIZE_MAX) {
//             if (notePath[i] == '/') {
//                 if (strncmp(
//                     &notePath[i - strlen("bin/")], "bin/", strlen("bin/")
//                 ) == 0) {
//                     i -= strlen("bin/");
//                 }
//
//                 notePath[i] = '\0';
//                 break;
//             }
//
//             i--;
//         }
//     }
//     strcat(notePath, "notes/");
// #else
//     #error "Unsupported system!"
// #endif
//     strcat(notePath, noteName);
//     strcat(notePath, ".txt");
//     // ============================
//
//     // выгрузка текста в файл
//     FILE *file = fopen(notePath, "w");
//     if (file == NULL) {
//         free(notePath);
//         return FILE_OPENING_ERROR;
//     }
//
//     fwrite(noteText, sizeof(char), noteTextLength, file);
//     fclose(file);
//
//     free(notePath);
//     return 0;
// }


int NotesGuiMainWindowOnClosing(uiWindow *window, void *data) {
    uiQuit();
    return 1;
}


int main(void) {
    uiInitOptions initOptions = {0};
    const char *initError = uiInit(&initOptions);
    if (initError) {
        fprintf(stderr, "Ошибка: %s!", initError);
        uiFreeInitError(initError);
        return 1;
    }

    uiWindow *window = uiNewWindow("Notes GUI", 800, 600, 1);
    uiWindowOnClosing(window, NotesGuiMainWindowOnClosing, NULL);
    uiControlShow(uiControl(window));

    uiMain();

    uiUninit();
    return 0;
}
