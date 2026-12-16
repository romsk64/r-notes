#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h>


int convertUtf8ToUtf16(
    const char *filename,
    size_t filenameLengthBytes,
    wchar_t *filenameUtf16
) {
    int filenameUtf16SizeNeeded = MultiByteToWideChar(
        CP_UTF8,
        0,
        filename,
        filenameLengthBytes,
        filenameUtf16,
        0
    );

    if (filenameUtf16SizeNeeded <= 0)
        return 1;

    filenameUtf16 = malloc(filenameUtf16SizeNeeded);
    if (!filenameUtf16)
        return ERR_MEMORY_ALLOCATION_ERROR;

    int written = MultiByteToWideChar(
        CP_UTF8,
        0,
        filename,
        filenameLengthBytes,
        filenameUtf16,
        filenameUtf16SizeNeeded
    );

    if (written <= 0)
        return 1;

    return 0;
}


#define LanguageTokenEqual              0x0000 // "="
#define LanguageTokenPlus               0x0001 // "+"
#define LanguageTokenMinus              0x0002 // "-"
#define LanguageTokenDot                0x0003 // "."
#define LanguageTokenComma              0x0004 // ","
#define LanguageTokenStar               0x0005 // "*"
#define LanguageTokenSlash              0x0006 // "/"
#define LanguageTokenBackslash          0x0007 // "\"
#define LanguageTokenQuote              0x0008 // "'"
#define LanguageTokenDoubleQuote        0x0009 // '"'
#define LanguageTokenLesser             0x000A // "<"
#define LanguageTokenGreater            0x000B // ">"
#define LanguageTokenRoundBracketBegin  0x000C // "("
#define LanguageTokenRoundBracketEnd    0x000D // ")"
#define LanguageTokenSquareBracketBegin 0x000E // "["
#define LanguageTokenSquareBracketEnd   0x000F // "]"
#define LanguageTokenFigureBracketBegin 0x0010 // "{"
#define LanguageTokenFigureBracketEnd   0x0011 // "}"


typedef uint16_t TOKEN;
typedef TOKEN* FLATIR;


int lexicalAnalysis(
    TOKEN *restrict tokens,
    size_t tokensSize,
    FILE *restrict file
) {
    if (!tokens || !file) {
        return -1;
    }

    fseek(file, 0, SEEK_SET);

    return 0;
}


int main(int argc, char **argv) {
    if (argc == 1) {
        return 1;
    }

    return 0;
}
