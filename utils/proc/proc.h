#pragma once
#include <Windows.h>

#include "../args/args.h"

DWORD launchProcess(wchar_t* procName);

DWORD GetPidByName(wchar_t* procName);