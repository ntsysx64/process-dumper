#include <stdio.h>
#include <Windows.h>

#include "utils/proc/proc.h"
#include "utils/dump/dump.h"
#include "utils/args/args.h"

int wmain(int argc, wchar_t* argv[])
{
    argsContext args;
    initArgs(&args);

    if (!argsIsValid(argc)) {
        printUsage();
        return 1;
    }

    parseArgs(&args, argc, argv);
    DWORD pId = GetPidByName(args.procName);

    BOOL isDump = dump(&args, pId);
    if (isDump) {
        printf("Process dumped correctly !\n");
    } else {
        printf("Process dump failed !\n");
        return 1;
    }

    return 0;
}