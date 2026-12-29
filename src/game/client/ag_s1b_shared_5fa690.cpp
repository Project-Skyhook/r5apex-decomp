// Returns sequence activity ID from an entity's studio header.
#include "tier0/platform.h"

namespace Shared5FA690Impl
{
struct StudioHdrInner
{
    u8 m_pad00[0xC0];
    s32 m_nSeqCount; // +0xC0
};

struct StudioHdrExt
{
    u8 m_pad00[0x20];
    s32 m_nSeqCount; // +0x20
};

struct CStudioHdr
{
    u8 m_pad00[0x08];
    StudioHdrInner* m_pInner; // +0x08
    StudioHdrExt* m_pExt;     // +0x10
};

struct IClientModelVtbl
{
    u8 m_pad00[0x58];
    void* (*GetModel)(void* self);
};

struct IClientModel
{
    IClientModelVtbl* vtbl;
};

struct C_BaseEntity
{
    u8 m_pad00[0x10];
    IClientModel* m_pModel; // +0x10
    u8 m_pad18[0x10C8];
    CStudioHdr* m_pHdr;     // +0x10E0
};

extern "C" void Entity_LoadStudioHdr_1407CA870(C_BaseEntity* self);
extern "C" s32 StudioHdr_GetSeqActivity_140B41C30(CStudioHdr* hdr, s32 seq, s32 flags);
} // namespace Shared5FA690Impl

using namespace Shared5FA690Impl;

// @decomp va=0x1405fa690 symbol=Entity_GetSequenceActivity_1405FA690 status=cleaned name=sub_1405fa690 subsys=client_entities
extern "C" DECOMP_NOINLINE s32 Entity_GetSequenceActivity_1405FA690(C_BaseEntity* self, s32 seq)
{
    if (seq == -1)
        return -1;

    if (!self->m_pHdr)
    {
        IClientModel* mdl = reinterpret_cast<IClientModel*>(&self->m_pModel);
        if (mdl->vtbl->GetModel(mdl))
            Entity_LoadStudioHdr_1407CA870(self);
    }

    CStudioHdr* hdr = self->m_pHdr;
    if (!hdr || seq < 0)
        return -1;

    s32 count;
    if (!hdr->m_pExt)
        count = hdr->m_pInner->m_nSeqCount;
    else
        count = hdr->m_pExt->m_nSeqCount;
    if (seq >= count)
        return -1;

    return StudioHdr_GetSeqActivity_140B41C30(hdr, seq, 0);
}
