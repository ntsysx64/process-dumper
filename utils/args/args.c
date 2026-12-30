#include <stdio.h>
#include <stdlib.h>
#include <Windows.h>

#include "args.h"

BOOL argsIsValid(int argc)
{
    if (argc < 2) {
        return FALSE;
    }
    return TRUE;
}

void initArgs(argsContext* args)
{
    args->procName = NULL;
    args->dumpExe = TRUE;
    args->dumpDll = TRUE;
    args->dumpOffset = FALSE;
    args->addBreak = FALSE;
    args->breakOffset = 0;
}

void printUsage()
{
    printf("Usage: process-dumper.exe [process name] [--skip_exe] [--skip_dll] [--offset] [--add-break <offset>]\n");
}

void parseArgs(argsContext* args, int argc, wchar_t* argv[])
{
    if (!argsIsValid(argc)) {
        printUsage();
        return;
    }

    args->procName = argv[1];

    for (int i = 2; i < argc; i++) {
        if (wcscmp(argv[i], L"--skip_exe") == 0) {
            args->dumpExe = FALSE;
        }
        else if (wcscmp(argv[i], L"--skip_dll") == 0) {
            args->dumpDll = FALSE;
        }
        else if (wcscmp(argv[i], L"--offset") == 0) {
            args->dumpOffset = TRUE;
        }
        else if (wcscmp(argv[i], L"--add-break") == 0) {
            if (i + 1 >= argc) {
                printf("--add-break : offset missing.\n");
            }
            else {
                args->breakOffset = wcstoull(argv[i + 1], NULL, 0);
                args->addBreak = TRUE;
                i++;
            }
        }
        else {
            printf("Unknow args : %ls\n", argv[i]);
        }
    }
}