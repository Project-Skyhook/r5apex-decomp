#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct ResEntry
{
    u64 pad00;
    void* ptr;
    u64 pad10[2];
};

extern "C" ResEntry g_TexViews_167198980[];
extern "C" void* g_pD3D11Ctx_14D3F7F10;
}

// @decomp va=0x1403f0a30 size=135 status=cleaned symbol=D3D11_BindSRVs_1403F0A30
extern "C" DECOMP_NOINLINE void D3D11_BindSRVs_1403F0A30(u32 startSlotInput, u32 count, const u32* handles)
{
    unsigned startSlotBits = _mm_cvtsi128_si32(_mm_cvtsi32_si128(static_cast<unsigned>(startSlotInput)));
    u32 startSlot = static_cast<u32>(startSlotBits);
    void* views[8];
    for (u64 i = 0; i < count; ++i)
    {
        u32 h = handles[i];
        if (h != 0xffffffffu)
        {
            views[i] = g_TexViews_167198980[h & 0x7ff].ptr;
        } else
        {
            views[i] = nullptr;
        }
    }
    void** vt = *reinterpret_cast<void***>(g_pD3D11Ctx_14D3F7F10);
    reinterpret_cast<void (__fastcall*)(void*, u32, u32, void**)>(vt[0x40 / 8])(
        g_pD3D11Ctx_14D3F7F10, startSlot, count, views);
    vt = *reinterpret_cast<void***>(g_pD3D11Ctx_14D3F7F10);
    reinterpret_cast<void (__fastcall*)(void*, u32, u32, void**)>(vt[0xc8 / 8])(
        g_pD3D11Ctx_14D3F7F10, startSlot, count, views);
}
