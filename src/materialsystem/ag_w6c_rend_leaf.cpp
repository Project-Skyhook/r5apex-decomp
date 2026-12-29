// Source Engine: Compact rendering allocator helper.
#include "tier0/platform.h"
#include <cstring>

struct MemAlloc_w6cr { void (**vtable)(); };

extern "C" {
    extern MemAlloc_w6cr* g_pMemAlloc_14d40b538;
    DECOMP_NOINLINE MemAlloc_w6cr* CreateGlobalMemAlloc_462930();
}

// @decomp va=0x1403dadc0 symbol=AllocStrDup_3dadc0 status=cleaned name=sub_1403dadc0 subsys=rendering
extern "C" DECOMP_NOINLINE char* AllocStrDup_3dadc0(const char* src)
{
    MemAlloc_w6cr* alloc = g_pMemAlloc_14d40b538;
    if (!alloc)
    {
        alloc = CreateGlobalMemAlloc_462930();
        g_pMemAlloc_14d40b538 = alloc;
    }
    typedef void* (*AllocFn)(MemAlloc_w6cr*, u64);
    char* dst = static_cast<char*>(reinterpret_cast<AllocFn>(alloc->vtable[1])(alloc, std::strlen(src) + 1));
    std::strcpy(dst, src);
    return dst;
}
