#include <stdbool.h>
#include <stdio.h>
#include <Windows.h>
#include <TlHelp32.h>

#include "../args/args.h"
#include "../thread/thread.h"

BOOL dump(argsContext* args, DWORD pId)
{
    HANDLE snap = CreateToolhelp32Snapshot(TH32CS_SNAPMODULE, pId);
    if (snap == INVALID_HANDLE_VALUE) {
        return FALSE;
    }
    
    HANDLE hProc = OpenProcess(PROCESS_ALL_ACCESS, false, pId);
    if (hProc == NULL) {
        return FALSE;
    }

    MODULEENTRY32W me;
    me.dwSize = sizeof(me);

    FILE* offFile = NULL;
    if (args->dumpOffset) {
        CreateDirectoryW(L"output", NULL);
        _wfopen_s(&offFile, L"output\\offsets.txt", L"w");
    }

    if (Module32FirstW(snap, &me)) {
        do {
            wchar_t* ext = wcsrchr(me.szModule, L'.');
            BOOL isExe = (ext && _wcsicmp(ext, L".exe") == 0);
            BOOL isDll = (ext && _wcsicmp(ext, L".dll") == 0);

            if (isExe && !args->dumpExe) {
                continue;
            }
            if (isDll && !args->dumpDll) {
                continue;
            }

            if (offFile) {
                fwprintf(offFile, L"%ls base=%p size=%lu bytes\n", me.szModule, me.modBaseAddr, me.modBaseSize);
            }
 
            if (args->addBreak && isExe) {
                BYTE oldOpcode = 0x0;
                uintptr_t breakAddr = (uintptr_t)me.modBaseAddr + args->breakOffset;

                BOOL isBreaked = addBreakPoint(hProc, (uintptr_t)me.modBaseAddr, args->breakOffset, &oldOpcode);
                if (!isBreaked) {
                    return FALSE;
                }

                BOOL detected = waitEvent(hProc, pId, breakAddr, oldOpcode);
                if (!detected) {
                    return FALSE;
                }
            }

            LPVOID pMalloc = malloc(me.modBaseSize);
            ReadProcessMemory(hProc, (LPCVOID)me.modBaseAddr, pMalloc, (SIZE_T)me.modBaseSize, NULL);

            CreateDirectoryW(L"output", NULL);
            wchar_t path[MAX_PATH] = L"output//";
            wcscat_s(path, MAX_PATH, me.szModule);

            HANDLE hFile = CreateFileW(path, GENERIC_WRITE, 0, NULL, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
            if (hFile == INVALID_HANDLE_VALUE) {
                return FALSE;
            }

            WriteFile(hFile, pMalloc, (DWORD)me.modBaseSize, NULL, NULL);
            CloseHandle(hFile);
            free(pMalloc);
        } while (Module32NextW(snap, &me));
    }

    if (offFile) {
        fclose(offFile);
    }

    CloseHandle(snap);
    CloseHandle(hProc);
    return TRUE;
}