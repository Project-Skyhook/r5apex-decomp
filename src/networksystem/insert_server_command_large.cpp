// Source Engine networksystem: CVEngineServer::InsertServerCommand implementation.
#include "tier0/platform.h"
#include <string.h>

extern "C" __declspec(dllimport) void EnterCriticalSection(void*);
extern "C" __declspec(dllimport) void LeaveCriticalSection(void*);
extern "C" byte g_CommandLock_15FA75EB8[];
extern "C" byte g_CommandBuffer_15FA851A8[];
extern "C" void Warning_140295820(const char*, ...);
extern "C" void InsertText_14046EDF0(void*, const char*, int, int);

// @decomp va=0x140315290 symbol=InsertServerCommand_140315290 status=cleaned name=CVEngineServer::InsertServerCommand subsys=network
extern "C" DECOMP_NOINLINE void InsertServerCommand_140315290(void*, const char* text)
{
    if (!text)
        Warning_140295820("InsertServerCommand with NULL string\n");

    size_t length = strlen(text);
    if (!length || (text[length - 1] != '\n' && text[length - 1] != ';'))
        return;

    EnterCriticalSection(g_CommandLock_15FA75EB8);
    EnterCriticalSection(g_CommandLock_15FA75EB8);
    InsertText_14046EDF0(g_CommandBuffer_15FA851A8, text, 0, -1);
    LeaveCriticalSection(g_CommandLock_15FA75EB8);
    LeaveCriticalSection(g_CommandLock_15FA75EB8);
}
