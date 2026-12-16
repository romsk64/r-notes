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


typedef enum TokenList {
    LanguageTokenEqual, // "="
    LanguageTokenPlus, // "+"
    LanguageTokenMinus, // "-"
    LanguageTokenIncrement, // "++"
    LanguageTokenDecrement, // "--"
    LanguageTokenDot, // "."
    LanguageTokenComma, // ","
    LanguageTokenStar, // "*"
    LanguageTokenSlash, // "/"
    LanguageTokenBackslash, // "\"
    LanguageTokenQuote, // "'"
    LanguageTokenDoubleQuote, // "\"
    LanguageTokenTwoEqual, // "=="
    LanguageTokenLesser, // "<"
    LanguageTokenGreater, // ">"
    LanguageTokenEqualOrLesser, // "<="
    LanguageTokenEqualOrGreater, // ">="
    LanguageTokenArrow // "->"
} TokenList;


typedef struct Token {
    TokenList tokenId;
    char *string;
    size_t stringLength;
} Token;


int lexicalAnalysis(
    Token *tokens,
    size_t tokensSize,
    FILE *file
) {
    if (!tokens || !file)
        return -1;


    return 0;
}


int main(int argc, char **argv) {
    if (argc == 1) {
        return 1;
    }

    return 0;
}
