#include "tier0/platform.h"

namespace
{
struct EntSlot
{
    void* ent;
    u32 serial;
    u8 pad_0c[0x14];
};
static_assert(sizeof(EntSlot) == 0x20, "EntSlot");
extern "C" EntSlot g_entList_141F33F58[];

struct CHandle
{
    u32 v;
    FORCEINLINE void* Get() const
    {
        if (v == 0xffffffffu)
            return nullptr;
        const EntSlot* s = &g_entList_141F33F58[static_cast<u16>(v)];
        return (s->serial == (v >> 16)) ? s->ent : nullptr;
    }
};

static FORCEINLINE void* GetActor(const u32& h)
{
    if (h == ~0u)
        return nullptr;
    return g_entList_141F33F58[h & 0xffffu].serial == h >> 16
        ? g_entList_141F33F58[h & 0xffffu].ent : nullptr;
}

struct OwnerEnt
{
    struct Vtbl
    {
        void* pad_00[0x550 / 8];
        u8* (*GetSubObj)(OwnerEnt*); // +0x550
    }* vtbl;
};

struct AnimEnt
{
    u8 pad_00[0xa8];
    u16 m_nFlagA8;          // +0xa8
    u8 pad_aa[0xf2c - 0xaa];
    u32 m_nFieldF2C;        // +0xf2c
    u8 pad_f30[0x16d8 - 0xf30];
    CHandle m_hOwner;       // +0x16d8
    u8 pad_16dc[0x1ac1 - 0x16dc];
    u8 m_bMismatch;         // +0x1ac1
    u8 pad_1ac2[2];
    CHandle m_hActor;       // +0x1ac4
};

extern "C" u8 g_bSeqEnabled_1423312E8;
extern "C" s32 Actor_GetSeqA_140A582A0(void* actor, s32 code);
extern "C" s32 Actor_GetSeqB_140A57DC0(void* actor, s32 code);
extern "C" s32 Anim_LookupSeq_1407C84E0(AnimEnt* self, s32 seqId, const char* name, s32 flags);
extern "C" s32 Anim_SelectSeq_1405F9D40(AnimEnt* self, u32 field, s32 idx);
extern "C" void Anim_SetSeq_1407C4D20(AnimEnt* self, s32 idx);

}

// @decomp va=0x1407e3320 symbol=AnimEnt_TryTriggerSeq_1407E3320 status=cleaned name=TryTriggerSequence subsys=animation
extern "C" DECOMP_NOINLINE void AnimEnt_TryTriggerSeq_1407E3320(AnimEnt* self, const char* name, s32 flags)
{
    OwnerEnt* owner = static_cast<OwnerEnt*>(self->m_hOwner.Get());
    u8* sub = owner ? owner->vtbl->GetSubObj(owner) : nullptr;
    if (self->m_nFlagA8 == 0)
        return;
    u8* actor = static_cast<u8*>(GetActor(self->m_hActor.v));
    if (!g_bSeqEnabled_1423312E8)
        return;
    // An active sequence requires the owning player and actor to be present.
    s32 seqId;
    if (sub[0x1881] != 0)
    {
        seqId = Actor_GetSeqA_140A582A0(actor, 0x1cc);
    }
    else
    {
        s32 mode = *reinterpret_cast<s32*>(actor + 0x24e4);
        s32 code;
        if (static_cast<u32>(mode) - 1u <= 2 && actor[mode + 0x29df] != 0)
            code = mode + 0x1d0;
        else
            code = 0x1d0;
        seqId = Actor_GetSeqB_140A57DC0(actor, code);
    }
    s32 idx = Anim_LookupSeq_1407C84E0(self, seqId, name, flags);
    if (idx >= 0)
    {
        s32 chosen = Anim_SelectSeq_1405F9D40(self, self->m_nFieldF2C, idx);
        Anim_SetSeq_1407C4D20(self, chosen);
        self->m_bMismatch = (chosen != idx);
    }
}
