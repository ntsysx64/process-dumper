#include <Windows.h>

#include "thread.h"

BOOL addBreakPoint(HANDLE hProc, uintptr_t moduleBase, uintptr_t offset, BYTE* oldOpcode)
{
    BYTE newOpcode = 0xCC;

    BOOL rRead = ReadProcessMemory(hProc, (LPCVOID)(moduleBase + offset), oldOpcode, 1, NULL);
    if (!rRead) {
        return FALSE;
    }

    BOOL rWrite = WriteProcessMemory(hProc, (LPVOID)(moduleBase + offset), &newOpcode, 1, NULL);
    if (rWrite) {
        return TRUE;
    }
    return FALSE;
}

BOOL waitEvent(HANDLE hProc, DWORD pId, uintptr_t addr, BYTE oldOpcode)
{
    DEBUG_EVENT event;
    BOOL attachVu = FALSE;

    if (!DebugActiveProcess(pId))
        return FALSE;

    while (WaitForDebugEvent(&event, INFINITE))
    {
        if (event.dwDebugEventCode == EXCEPTION_DEBUG_EVENT &&
            event.u.Exception.ExceptionRecord.ExceptionCode == EXCEPTION_BREAKPOINT)
        {
            if (!attachVu) {
                attachVu = TRUE;
                ContinueDebugEvent(event.dwProcessId, event.dwThreadId, DBG_CONTINUE);
                continue;
            }

            WriteProcessMemory(hProc, (LPVOID)addr, &oldOpcode, 1, NULL);

            HANDLE hThread = OpenThread(THREAD_ALL_ACCESS, FALSE, event.dwThreadId);
            if (hThread) {
                CONTEXT ctx;
                ctx.ContextFlags = CONTEXT_CONTROL;
                if (GetThreadContext(hThread, &ctx)) {
                    restaureThreadContext(&ctx);
                    SetThreadContext(hThread, &ctx);
                }
                CloseHandle(hThread);
            }

            ContinueDebugEvent(event.dwProcessId, event.dwThreadId, DBG_CONTINUE);
            DebugActiveProcessStop(pId);
            return TRUE;
        }

        ContinueDebugEvent(event.dwProcessId, event.dwThreadId, DBG_EXCEPTION_NOT_HANDLED);
    }

    DebugActiveProcessStop(pId);
    return FALSE;
}

void restaureThreadContext(CONTEXT* ctx)
{
    #ifdef _WIN64
        ctx->Rip -= 1;
    #else
        ctx->Eip -= 1;
    #endif
}