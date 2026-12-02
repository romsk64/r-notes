// библиотека для парсинга CLI для C99

#include <cliforc.h>
// #include <utf8.h>

#include <stdint.h>
#include <stdbool.h>
#include <string.h>

#include <windows.h>


typedef enum CLI_Languages {
    CLI_LANG_RU = 1,
    CLI_LANG_EN = 2
} CLI_Languages;

typedef struct CLI_ParamInfo {
    CLI_Languages language;
    char *info;
} CLI_ParamInfo;

typedef struct CLI_Flag {
    char *shortName;
    char *longName;
    bool *flagVariable;
    CLI_ParamInfo *paramInfo;
    size_t paramInfoLangsCount;
} CLI_Flag;

typedef struct CLI_Option {
    char *shortName;
    char *longName;
    void *dataVariable;
    CLI_ParamInfo *paramInfo;
    size_t paramInfoLangsCount;
} CLI_Option;

typedef struct CLI_Anything {
    void *dataVariable;
    CLI_ParamInfo *paramInfo;
    size_t paramInfoLangsCount;
} CLI_Anything;

typedef struct CLI_App {
    CLI_Flag *flags;
    size_t flagsCount;

    CLI_Option *options;
    size_t optionsCount;

    CLI_Anything *anything;
    size_t anythingCount;

    char *programName;
    CLI_ParamInfo *programDescription;
    size_t paramInfoLangsCount;
    const char *programVersion;

    void *(*memoryAllocate)(size_t byteCount);
    void *(*memoryReallocate)(void *pointer, size_t byteCount);
    void (*memoryDeallocate)(void *pointer);


    char *helpString__;
    char *versionString__;
} CLI_App;


int CLI_Init(CLI_App *app) {
    unsigned int language = 0;
    size_t helpStringLength = 0;
    size_t versionStringLength = 0;

#if defined(_WIN32) || defined(_WIN64)
    LANGID languageId = GetUserDefaultUILanguage();
    uint16_t primaryLanguageId = (uint16_t)PRIMARYLANGID(languageId);
    if (primaryLanguageId == LANG_RUSSIAN)
        language = CLI_LANG_RU;
    else if (primaryLanguageId == LANG_ENGLISH)
        language = CLI_LANG_EN;
#endif

    if (language == CLI_LANG_RU) {
        // высчет для флагов
        for (size_t i = 0; i < app->flagsCount; i++) {
            if (app->flags + i) {
                helpStringLength += strlen(app->flags->shortName + i)
                    + 2
                    + strlen(app->flags->
        }
        // высчет для параметров (options)
        for (size_t i = 0; i < app->optionsCount; i++) {
            if (app->options + i) {
                helpStringLength += strlen(app->options-> + i);

    return 0;
}
