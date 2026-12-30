#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct ThreadTask
{
    void* (*run)(void*);
    void* argument;
};
extern "C" void Thread_AllocId_140462CE0();
extern "C" void Delete_14117FCF0(void*, size_t);
extern "C" byte g_Lock_1641E4450[];
extern "C" u32 g_Index_1641E444C;
extern "C" bool g_InUse_167F4F430[];
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void*);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(u32);
}

// @decomp va=0x140462d70 symbol=Thread_RunTask status=cleaned subsys=engine_core
extern "C" DECOMP_NOINLINE u32 Thread_RunTask(ThreadTask* task)
{
    ThreadTask work = *task;
    Thread_AllocId_140462CE0();
    Delete_14117FCF0(task, sizeof(ThreadTask));
    void* result = work.run(work.argument);
    EnterCriticalSection(g_Lock_1641E4450);
    int id = g_Index_1641E444C != 0xffffffffu ? int(intptr_t(TlsGetValue(g_Index_1641E444C))) : 0;
    _ReadBarrier();
    if (id)
        g_InUse_167F4F430[id] = false;
    LeaveCriticalSection(g_Lock_1641E4450);
    return u32(uintptr_t(result));
}
