// ASM Reformat
// Программа для реформатировки ассемблерного кода
// Made by romsk64, 2026

#include <stdio.h>
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <stdbool.h>
#include <stdlib.h>

#if defined(RFMT_WINDOWS)
    #include <windows.h>
#endif

#if defined(__GNUC__) || defined(__clang__)
    #define ALWAYSINLINE inline __attribute__((always_inline))
#endif

#define RFMTCODE_FLAG_CASEMNEM_BEGIN         "--case-mnemonic="
#define RFMTCODE_FLAG_CASEMNEM_END_UPPERCASE "upper"
#define RFMTCODE_FLAG_CASEMNEM_END_LOWERCASE "lower"

#define RFMTCODE_FLAG_CASEREG_BEGIN          "--case-register="
#define RFMTCODE_FLAG_CASEREG_END_UPPERCASE  "upper"
#define RFMTCODE_FLAG_CASEREG_END_LOWERCASE  "lower"

#define RFMTCODE_FLAG_STARTLABELS_BEGIN      "--start-labels="
#define RFMTCODE_FLAG_STARTMNEMS_BEGIN       "--start-mnemonics="
#define RFMTCODE_FLAG_STARTARGS_BEGIN        "--start-operands="
#define RFMTCODE_FLAG_STARTCOMMENTS_BEGIN    "--start-comments="


// === работа со строками ===
// начинается ли строка с подстроки
bool strStartsWith(
    const char *string,
    const char *prefix
) {
    if (string == NULL || prefix == NULL) {
        return false;
    }

    while (*prefix) { // пока префикс != '\0'
        if (*string != *prefix) {
            return false;
        }

        string++;
        prefix++;
    }

    return true; // если префикс закончился '\0' и ни одного несовпадения
}

bool strEndsWith(
    const char *string,
    const char *postfix
) {
    if (string == NULL || postfix == NULL) {
        return false;
    }

    bool result;
    const size_t postfixLength = strlen(postfix);
    const size_t stringLength = strlen(string);
    const size_t lengthDiff = stringLength - postfixLength; // разница между stringLength и postfixLength

    if (postfixLength > stringLength) {
        return false;
    }

    result = strncmp(string + lengthDiff, postfix, postfixLength) == 0;
    return result;
}


// === формат ===
// структура хранения конфигурации формата
struct FMT_CONFIG {
    uint32_t labelStartSymbol; // номер символа с которого начинаются метки
    uint32_t mnemStartSymbol; // номер символа с которого начинаются мнемоники
    uint32_t argsStartSymbol; // номер символа с которого начинаются аргументы (операнды)
    uint32_t commentStartSymbol; // номер символа с которого начинаются комментарии

    bool isLabelAboveCode; // находится ли метки над кодом
    bool isMnemonicsInUpperCase; // находятся ли мнемоники в верхнем регистре или нет
    bool isRegistersInUpperCase; // находятся ли регистры в верхнем регистре или нет

    uint8_t startCommentSymbol; // символ(-ы) начала комментариев
                                // 1 - символ ";"
                                // 2 - символ "#"
                                // 3 - символ "//"
};


// === помощь ===
ALWAYSINLINE void helpPrintVersion() {
#if defined(RFMT_WINDOWS) && defined(RFMT_UTF8_SUPPORT)
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    const char *strVersion = \
"ASM Reformat - реформатировщик ассемблерного кода\n";

    printf(strVersion);
#endif
}


int main(int argc, char *argv[]) {
    if (argc == 1) {
        helpPrintVersion();
        return 0;
    }

    struct FMT_CONFIG fmtConfig = {0};

    for (int i = 0; i < argc; i++) {
        if (strStartsWith(argv[i], RFMTCODE_FLAG_CASEMNEM_BEGIN)) {
            if (strEndsWith(argv[i], RFMTCODE_FLAG_CASEMNEM_END_UPPERCASE)) {
                fmtConfig.isMnemonicsInUpperCase = true;
            } // а по умолчанию - false
        }

        else if (strStartsWith(argv[i], RFMTCODE_FLAG_CASEREG_BEGIN)) {
            if (strEndsWith(argv[i], RFMTCODE_FLAG_CASEMNEM_END_UPPERCASE)) {
                fmtConfig.isRegistersInUpperCase = false;
            } // а по умолчанию также false
        }

        else if (strStartsWith(argv[i], RFMTCODE_FLAG_STARTLABELS_BEGIN)) {


        else {
            printf("Unknown flag \"%s\"!\n", argv[i]);
            return 1;
        }
    }

    return 0;
}
