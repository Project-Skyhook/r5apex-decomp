#include "tier0/platform.h"
#include <windows.h>
#include <intrin.h>

namespace
{
struct PageHdr
{
    u8 pad00[0x368];
    u32 flags; // +0x368
    u8 pad36C[0x34];
    u32 state; // +0x3a0
};

extern "C" size_t g_PageOverhead_167F4F518; // 0x167f4f518
extern "C" size_t g_PageGranularity_167F4F520; // 0x167f4f520
extern "C" void __fastcall Page_InitState_1404696E0(); // 0x1404696e0
extern "C" PageHdr* __fastcall Page_Register_14046BF60(void* base, size_t size); // 0x14046bf60
}

// @decomp va=0x14046c080 symbol=Page_AllocRegion status=cleaned name=Page_AllocRegion subsys=engine_core
extern "C" DECOMP_NOINLINE PageHdr* Page_AllocRegion(size_t size)
{
    size = static_cast<size_t>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(static_cast<unsigned __int64>(size))));

    Page_InitState_1404696E0();
    if (size < (size_t(-1) - 0x41f) - g_PageOverhead_167F4F518)
    {
        size_t gran = g_PageGranularity_167F4F520;
        size_t total = size;
        if (!total)
            total = gran;
        else
            total += 0x420;
        total = ((total - 1) + gran) & ~(gran - 1);
        void* baseInput = VirtualAlloc(nullptr, total, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE);
        unsigned __int64 baseBits = _mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<unsigned __int64>(baseInput)));
        void* base = reinterpret_cast<void*>(baseBits);
        if (reinterpret_cast<size_t>(base) - 1 <= size_t(-3))
        {
            PageHdr* hdr = Page_Register_14046BF60(base, total);
            hdr->flags |= 2;
            hdr->state = 1;
            return hdr;
        }
    }
    return nullptr;
}
