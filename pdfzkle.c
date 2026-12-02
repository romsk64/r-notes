// программа для изменения закладок в PDF файле

#include <stdio.h>
#include <stdint.h>


typedef struct MappedFile {
    char *filename;
    HANDLE hOriginalFile;
    HANDLE hMappedFile;
    size_t segmentSize;
    size_t segmentId;
    uint8_t *mappedFileData;
} MappedFile;


// получение всех закладок
int parsePdfFileMarks(
    MappedFile *const pdffile,

) {
    return 0;
}

int main(int argc, char **argv) {
    return 0;
}
