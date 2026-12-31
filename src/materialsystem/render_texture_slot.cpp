#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct RenderDevice
{
    void (__fastcall** methods)(RenderDevice*);
};

extern "C" void sub_1404133C0(u8);
extern "C" void sub_1404134D0();
extern "C" RenderDevice* g_RenderDevice_14D3F7F10;
extern "C" const s16 g_DefaultSlot_141322DF8;
extern "C" const s16 g_SlotBias_141322F68;
extern "C" u32 g_RenderFlags_14D3FC740;
extern "C" s16 g_ActiveSlot_141AB6B28;
extern "C" u8** g_SlotPages_167200588;
}

// @decomp va=0x1403d4420 symbol=RenderContext_SetTextureSlot_1403D4420 status=cleaned name=CMatRenderContext::vfunc_73 subsys=rendering
extern "C" DECOMP_NOINLINE void RenderContext_SetTextureSlot_1403D4420(void*)
{
    sub_1404133C0(0);
    sub_1404134D0();

    s16 slot = static_cast<s16>(g_DefaultSlot_141322DF8 + 2);
    if (static_cast<u8>(~(g_RenderFlags_14D3FC740 >> 5)) & 1)
        slot = g_ActiveSlot_141AB6B28;

    const s32 offset = slot - g_SlotBias_141322F68;
    const unsigned bits = _mm_cvtsi128_si32(_mm_cvtsi32_si128(static_cast<unsigned>(offset)));
    const s32 index = static_cast<s32>(bits);
    u8* page = g_SlotPages_167200588[static_cast<u32>(index) >> 7];
    void* entry = page + static_cast<u64>(index & 0x7f) * 0x58 + 0x18;
    RenderDevice* device = g_RenderDevice_14D3F7F10;
    auto setState = reinterpret_cast<void(__fastcall*)(RenderDevice*, s32, s32, void*)>(device->methods[8]);
    setState(device, 0x2d, 1, entry);
}
