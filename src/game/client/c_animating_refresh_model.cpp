// @decomp-flags /GA
#include "tier0/pointer_bits.h"

namespace
{
struct VirtualSequence
{
    void* reserved;
    void* sequence;
    void* tail;
};
static_assert(sizeof(VirtualSequence) == 0x18, "Sequence stride");

struct StudioSeq
{
    u8 pad0[0xc0];
    s32 numSeq;
};

struct StudioVirt
{
    u8 pad0[0x08];
    VirtualSequence* entries;
    u8 pad10[0x10];
    s32 count;
};

struct StudioHdr
{
    u8 pad0[0x08];
    StudioSeq* seq;
    StudioVirt* vhdr;
};

struct AnimEnt
{
    struct Vtbl
    {
        void* pad0[0x120 / 8];
        void* (*GetOverlayMgr)(AnimEnt*);
        void* pad1[(0x1f8 - 0x128) / 8];
        void (*SetDirty)(AnimEnt*, bool dirty);
        void (*ClearModel)(AnimEnt*);
        void* pad2[(0x258 - 0x208) / 8];
        void (*OnModelChanged)(AnimEnt*);
    }* vtbl;
    u8 pad8[0x770];
    void* model;
    u8 pad780[0x440];
    u8 samples[0x36c];
    s32 sequence;
};

extern "C"
{
    void* CBaseAnimating_GetModelPtr(AnimEnt* ent);
    void Ent_SetSequence_1407C9A70(AnimEnt* ent, s32 seq);
    void ClearSamples_140898F30(void* sub);
    void BaseAnimating_ResetLayer(void* mgr, s32 slot);
    void Ent_AddEFlags_1407D7E40(AnimEnt* ent, s32 flags);
}

}

// Resets sequence, bone sub-state, and overlay slots when an entity's model changes.
// @decomp va=0x1407ca780 symbol=AnimEnt_RefreshModel status=cleaned name=CBaseAnimating::RefreshModel subsys=animation
extern "C" DECOMP_NOINLINE void AnimEnt_RefreshModel(void*, AnimEnt* ent)
{
    if (ent->model)
    {
        ent->vtbl->ClearModel(ent);
        ent->vtbl->SetDirty(ent, true);
    }

    s32 seq = ent->sequence;
    auto* hdr = static_cast<StudioHdr*>(CBaseAnimating_GetModelPtr(ent));
    bool valid = false;
    if (hdr && seq >= 0)
    {
        StudioVirt* vhdr = hdr->vhdr;
        if (!vhdr)
            valid = (seq < hdr->seq->numSeq);
        else if (seq < vhdr->count)
            valid = vhdr->entries[seq].sequence != nullptr;
    }
    if (!valid)
    {
        ent->sequence = -1;
        Ent_SetSequence_1407C9A70(ent, 0);
    }

    ClearSamples_140898F30(ent->samples);
    void* mgr = PointerOps::ThroughSimd(ent)->vtbl->GetOverlayMgr(ent);
    if (mgr)
    {
        for (s32 i = 0; i < 4; ++i)
            BaseAnimating_ResetLayer(mgr, i);
    }

    ent->vtbl->OnModelChanged(ent);
    Ent_AddEFlags_1407D7E40(ent, 0x38);
}
