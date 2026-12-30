#pragma once
#include <Windows.h>

typedef struct
{
    wchar_t* procName;
    BOOL dumpExe;
    BOOL dumpDll;
    BOOL dumpOffset;
    BOOL addBreak;
    uintptr_t breakOffset;
} argsContext;

BOOL argsIsValid(int argc);

void initArgs(argsContext* args);

void printUsage();

void parseArgs(argsContext* args, int argc, wchar_t* argv[]);