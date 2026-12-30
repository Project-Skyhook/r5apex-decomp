#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct ResourceView
{
    const char* path;
    u32 handles[5];
    bool ready;
    byte pad1d[3];
};
struct ResourceSlot
{
    byte data[0xb8];
};
}

extern "C" void* g_Resources_167ED7BA0;
extern "C" ResourceSlot g_ResourceSlots_167D40BD8[];
extern "C" volatile long g_Counters_167215204[];
extern "C" u32 FS_OpenAsyncHandle_140439300(const char* path, int flags, s64* outSize);

// @decomp va=0x140441bd0 symbol=AcquireResourceViewHandle status=cleaned subsys=rendering
extern "C" DECOMP_NOINLINE u32 AcquireResourceViewHandle(s64 handle, int index)
{
    if (g_Resources_167ED7BA0)
    {
        auto view = reinterpret_cast<ResourceView*>(&g_ResourceSlots_167D40BD8[handle & 511]) + index;
        if (view)
        {
            const int shifts[] = {32, 48};
            u16 slot = u16(handle >> shifts[index]);
            u32 file = view->handles[slot];
            if (file != ~0u)
            {
                _InterlockedIncrement(&g_Counters_167215204[(u64(file) & 1023) * 4]);
                return _mm_cvtsi128_si32(_mm_cvtsi32_si128(file));
            }
            return FS_OpenAsyncHandle_140439300(view->path, 4, nullptr);
        }
    }
    return ~0u;
}
