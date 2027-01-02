#include <intrin.h>

#include "tier0/platform.h"
#include <windows.h>
#include <string.h>
extern "C" {
extern CRITICAL_SECTION g_ThreadIdLock_1641E4450;
extern u8 g_ThreadIdUsed_167F4F430[0x80];
extern DWORD g_ThreadIdTlsIndex_1641E444C;
void Engine_WarnThreadIds_140464C60(const char*, ...);
}

// @decomp va=0x140462ce0 symbol=Thread_AllocThreadId status=cleaned name=sub_140462ce0 subsys=engine_core
extern "C" DECOMP_NOINLINE void Thread_AllocThreadId()
{
    EnterCriticalSection(&g_ThreadIdLock_1641E4450);
    s32 id = 1;
    for (s64 index = id; index < 0x80; ++id, ++index)
    {
        u8 used = g_ThreadIdUsed_167F4F430[index];
        _ReadBarrier();
        if (!used)
        {
            u64 val = 0;
            memcpy(&val, &id, sizeof(id));
            if (g_ThreadIdTlsIndex_1641E444C != (DWORD)-1)
                TlsSetValue(g_ThreadIdTlsIndex_1641E444C, reinterpret_cast<LPVOID>(val));
            g_ThreadIdUsed_167F4F430[id] = 1;
            goto done;
        }
    }
    Engine_WarnThreadIds_140464C60("Out of thread ids. Decrease the number of threads or increase MAX_THREADS_SUPPORTED\n");
done:
    LeaveCriticalSection(&g_ThreadIdLock_1641E4450);
}
