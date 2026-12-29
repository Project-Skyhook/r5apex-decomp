// @decomp-flags /fp:precise
// Shared animation sequence event query helper.
#include "tier0/platform.h"

struct MdlHeaderA42
{
    u8  pad00[0x0c];
    u32 flags;          // +0x0c
    u8  pad10[0x0c];
    s32 eventOffset;    // +0x1c
};

struct SeqTblA42
{
    u8  pad00[0xc0];
    s32 numSeq;         // +0xc0
    s32 localSeqIdx;    // +0xc4
};

struct VirtualGroupA42
{
    u8  pad00[0x08];
    u8* data;           // +0x08
};

struct ModelWrapA42
{
    u8               pad00[0x08];
    SeqTblA42*       pSeqTbl;   // +0x08
    VirtualGroupA42* pVGroup;   // +0x10
};

struct AnimObjA42
{
    u8            pad00[0x10];
    void**        vtbl10;       // +0x10
    u8            pad18[0xb18];
    float         weights[8];   // +0xb30
    s32           layerIdx[8];  // +0xb50
    s32           numLayers;    // +0xb70
    u8            padb74[0x04];
    s32           cachedSeq;    // +0xb78
    u8            padb7c[0x3b0];
    s32           seqIdx;       // +0xf2c
    u8            padf30[0x1b0];
    ModelWrapA42* pModel;       // +0x10e0
};

extern "C" void Anim_LoadModel_1407ca870(AnimObjA42* self);
extern "C" void Anim_InitHeader_1407bf310(MdlHeaderA42* hdr);

// @decomp va=0x140a42a10 symbol=Anim_HasActivity51_140A42A10 status=cleaned name=sub_140a42a10 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool Anim_HasActivity51_140A42A10(AnimObjA42* self)
{
    s32 seq = self->seqIdx;
    if (seq != self->cachedSeq)
        return false;

    if (!self->pModel)
    {
        if (reinterpret_cast<void* (*)(void*)>(self->vtbl10[0x58 / 8])(&self->vtbl10))
            Anim_LoadModel_1407ca870(self);
    }

    ModelWrapA42* mdl = self->pModel;
    MdlHeaderA42* hdr;
    if (!mdl->pVGroup)
    {
        SeqTblA42* tbl = mdl->pSeqTbl;
        s32 idx = (static_cast<u32>(seq) < static_cast<u32>(tbl->numSeq)) ? seq : 0;
        hdr = reinterpret_cast<MdlHeaderA42*>(reinterpret_cast<u8*>(tbl) + static_cast<s64>(idx) * 0xd0 + tbl->localSeqIdx);
    }
    else
    {
        hdr = *reinterpret_cast<MdlHeaderA42**>(mdl->pVGroup->data + static_cast<s64>(seq) * 0x18 + 8);
    }

    if ((hdr->flags & 0x10000) == 0)
        Anim_InitHeader_1407bf310(hdr);

    u8* events = reinterpret_cast<u8*>(hdr) + hdr->eventOffset;
    s32 count = self->numLayers;
    for (s32 i = 0; i < count; ++i)
    {
        u8* ev = events + static_cast<s64>(self->layerIdx[i]) * 0x110;
        s32 act;
        if (*reinterpret_cast<u32*>(ev + 8) & 0x400)
            act = *reinterpret_cast<u16*>(ev + 4);
        else
            act = *reinterpret_cast<s32*>(ev + 4);
        if (act == 0x51 && self->weights[i] > 0.0f)
            return true;
    }
    return false;
}
