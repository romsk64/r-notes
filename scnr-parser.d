import std.stdio;
import std.mmfile;
import std.getopt;


enum Standards {
    vscnr,
    rtmf
}

enum WorkingModes {
    text,
    notes,
    structure
}

enum Languages {
    englishUnatedStates,
    englishGreatBritain,
    russian
}

__gshared Languages language;

static this() {
    version (Windows) {
        import core.sys.windows.windows;
        SetConsoleOutputCP(CP_UTF8);
        SetConsoleCP(CP_UTF8);

        LANGID languageId = GetUserDefaultUILanguage();
        if (PRIMARYLANGID(languageId) == LANG_ENGLISH) {
            if (SUBLANGID(languageId) == SUBLANG_ENGLISH_US) {
                language = Languages.englishUnatedStates;
            }
            else if (SUBLANGID(languageId) == SUBLANG_ENGLISH_UK) {
                language = Languages.englishGreatBritain;
            }
        }
        else if (PRIMARYLANGID(languageId) == LANG_RUSSIAN) {
            language = Languages.russian;
        }
        else {
            language = Languages.englishUnatedStates;
        }
    }

    else {
        language = Languages.englishUnatedStates;
    }
}


char[] processingNameVSCNR(const(char)[] name) {
    char[] processedName = new char[]((name.length + 15u) & ~15u);

    for (size_t i = 0, j = 0; i < name.length; i++) {
        if (name[i] == '\\') {
            i++;

            processedName[j] = name[i];
        }
        else {
            processedName[j] = name[i];
        }

        j++;
    }

    return processedName;
}

char[][] gettingNamesVSCNR(const(char)[] fileContent) {
    bool isInName = false;
    ulong nameStartIndex = -1;
    ulong nameEndIndex = -1;
    char[][] names = new char[][]();

    for (size_t i = 0; i < fileContent.length; i++) {
        if (fileContent[i] == '[' && !isInName) {
            if (i) {
                i--;
            }

            if (fileContent[i] != '\\') {
                nameStartIndex = i + 1;
                isInName = true;
            }

            if (i) {
                i++;
            }
        }

        else if (fileContent[i] == ']' && isInName) {
            if (i) {
                i--;
            }

            if (fileContent[i] != '\\') {
                nameEndIndex = i + 0;
                isInName = false;

                names ~= processingNameVSCNR(
                    fileContent[nameStartIndex..nameEndIndex]
                );
            }

            if (i) {
                i++;
            }
        }
    }

    return names;
}


int main(string[] args) {
    if (args.length == 1) {
        if (language == Languages.englishUnatedStates
            || language == Languages.englishGreatBritain) {
            stderr.writeln("No filename!\n");
        }
        else if (language == Languages.russian) {
            stderr.writeln("Имя файла не передано!\n");
        }

        return 1;
    }

    Standards standard = Standards.rtmf;
    string outFilename;
    string filename;
    WorkingModes workingMode = WorkingModes.text;
    bool enabledDebugMode = false;

    try {
        if (language == Languages.englishUnatedStates
            || language == Languages.englishGreatBritain)
        {
            GetoptResult helpInformation = getopt(
                args,
                "S|standard", "Standard choosing (vscnr/rtmf)", &standard,
                "o|output", "Result filename", &outFilename,
                "s|source", "Source filename", &filename,
                "m|mode", "Working Mode (text/notes/structure)", &workingMode,
                "|debug-mode", "Debug messages writing", &enabledDebugMode
            );

            if (helpInformation.helpWanted) {
                defaultGetoptPrinter(
                    "Using: scnr-parser [options]",
                    helpInformation.options
                );

                return 0;
            }
        }
        else if (language == Languages.russian) {
            GetoptResult helpInformation = getopt(
                args,
                "S|standard", "Выбор стандарта (vscnr/rtmf)", &standard,
                "o|output", "Имя файла с результатом", &outFilename,
                "s|source", "Имя исходного файла", &filename,
                "m|mode", "Режим работы (text/notes/structure)", &workingMode,
                "|debug-mode", "Вывод отладочных сообщений", &enabledDebugMode
            );

            if (helpInformation.helpWanted) {
                defaultGetoptPrinter(
                    "Использование: scnr-parser [опции]",
                    helpInformation.options
                );

                return 0;
            }
        }
    }
    catch (GetOptException e) {
        if (language == Languages.englishUnatedStates
            || language == Languages.englishGreatBritain)
        {
            stderr.writeln("Error in arguments: ", e.msg);
        }
        else if (language == Languages.russian) {
            stderr.writeln("Ошибка в аргументах: ", e.msg);
        }

        return 1;
    }

    scope MmFile memMappedFile = new MmFile;
    const(char)[] fileContent = cast(const(char)[]) memMappedFile;


    return 0;
}
