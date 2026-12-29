// Thread-test worker completion and shutdown helper
#include "tier0/platform.h"

namespace
{
struct Allocator
{
    virtual void Reserved0() = 0;
    virtual void Reserved1() = 0;
    virtual void Reserved2() = 0;
    virtual void Reserved3() = 0;
    virtual void Reserved4() = 0;
    virtual void Free(void*) = 0;
};
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();

static FORCEINLINE Allocator* MemAlloc()
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = CreateAllocator_140462930();
    return g_Allocator_14D40B538;
}

extern "C" __declspec(dllimport) unsigned WaitForSingleObject(void*, unsigned);
extern "C" __declspec(dllimport) unsigned GetLastError();
extern "C" __declspec(dllimport) int CloseHandle(void*);
}

// @decomp va=0x140462f70 symbol=FinishWorkers_140462F70 status=cleaned name=FinishWorkers subsys=engine_core
extern "C" DECOMP_NOINLINE void FinishWorkers_140462F70(void** workers)
{
    int* header = reinterpret_cast<int*>(workers - 1);
    int count = *header;
    for (int i = 0; i < count; ++i)
    {
        if (workers[i])
        {
            unsigned result = WaitForSingleObject(workers[i], ~0u);
            if (result != 258 && result && result != ~0u)
                GetLastError();
        }
        CloseHandle(workers[i]);
    }
    MemAlloc()->Free(header);
}
