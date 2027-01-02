// @decomp-flags /favor:AMD64
#include "tier0/pointer_bits.h"

struct ShaderBindSlot_40ff10
{
    void* resource; // 0x00
    void* view;     // 0x08
    u64 pad10;      // 0x10
};

struct ShaderState_40ff10
{
    u8 pad00[0x130];
    ShaderBindSlot_40ff10 slots[13];
};

extern "C" ShaderState_40ff10 g_shaderState_14D3FC4D0;
extern "C" void Shader_SubmitDraw_14040D850(
    void* res, u64 a2, s32 a3, void* a4,
    s32 a5, s32 a6, u8 a7, void* a8,
    s32 a9, s32 a10, s32 a11, void* a12,
    s32 a13, void* a14);

// @decomp va=0x14040ff10 symbol=Shader_SubmitSlot_14040FF10 status=cleaned name=Shader_SubmitSlot subsys=rendering
extern "C" DECOMP_NOINLINE void Shader_SubmitSlot_14040FF10(u16 slotIdx, s32 start, s32 end)
{
    ShaderState_40ff10* st = PointerOps::ThroughSimd(&g_shaderState_14D3FC4D0);
    ShaderBindSlot_40ff10& slot = st->slots[slotIdx];
    Shader_SubmitDraw_14040D850(
        slot.resource, 0x6243000001ULL, 0x38, st,
        0, -1, 0, slot.view,
        start, end - start, 2, nullptr,
        4, nullptr);
}
