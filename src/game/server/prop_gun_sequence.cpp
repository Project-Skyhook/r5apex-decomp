#include "tier0/pointer_bits.h"

namespace
{
struct ModelInfoVtbl
{
    void* v0;
    void* (*GetModel)(void*, s32);
};
struct ModelInfo { ModelInfoVtbl* vtbl; };
struct Globals { u8 pad[0x10]; float curtime; };

extern "C" ModelInfo* g_pModelInfo_14D4EC360;
extern "C" Globals* g_pGlobals_14D4EC368;
extern "C" void LockStudioHdr_140B4F170(u8* self);
extern "C" s32 LookupSeq_1401D7130(void* hdr, const char* name);
extern "C" void ApplySeq_140CC72D0(u8* self, s32 seq, void* outA, void* outB);
}

// @decomp va=0x140cdf470 size=157 status=cleaned symbol=Entity_SetupPropGunSeq_140CDF470 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Entity_SetupPropGunSeq_140CDF470(u8* self)
{
    self[0x1619] = 2;
    if (!*reinterpret_cast<void**>(self + 0xfd8))
    {
        s32 mdlIdx = *reinterpret_cast<s16*>(self + 0xde);
        if (g_pModelInfo_14D4EC360->vtbl->GetModel(g_pModelInfo_14D4EC360, mdlIdx))
            LockStudioHdr_140B4F170(self);
    }
    u8* hdr = *reinterpret_cast<u8**>(self + 0xfd8);
    if (!hdr || !*reinterpret_cast<void**>(hdr + 8))
        hdr = nullptr;
    auto* timing = PointerOps::ThroughCarry(self);
    auto* animating = PointerOps::ThroughSimd(self);
    s32 seq = LookupSeq_1401D7130(hdr, "ja_c_propGun");
    u32 sequenceIndex;
    _addcarry_u32(0, seq, 0, &sequenceIndex);
    ApplySeq_140CC72D0(animating, int(sequenceIndex), animating + 0x160c, PointerOps::ThroughSimd(self + 0x161c));
    *reinterpret_cast<float*>(timing + 0x1628) = g_pGlobals_14D4EC368->curtime;
}
