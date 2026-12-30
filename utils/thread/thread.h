#pragma once
#include <Windows.h>

BOOL addBreakPoint(HANDLE hProc, uintptr_t moduleBase, uintptr_t offset, BYTE* oldOpcode);

BOOL waitEvent(HANDLE hProc, DWORD pId, uintptr_t addr, BYTE oldOpcode);

void restaureThreadContext(CONTEXT* ctx);;