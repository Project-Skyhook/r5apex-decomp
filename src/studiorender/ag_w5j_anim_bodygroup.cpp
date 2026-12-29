// Animation helper: CBaseAnimating bodygroup model name lookup.
#include "tier0/platform.h"

namespace AnimTwinsW5J
{
struct StudioModel
{
    u8  pad_00[0x40];
    s32 m_nNameIndex;
};

struct BodyPart
{
    u8  pad_00[0x0c];
    s32 m_nModelIndex;
};

struct StudioHdrData
{
    u8  pad_00[0xec];
    s32 m_nNumBodyParts;
    s32 m_nBodyPartIndex;
};

struct CStudioHdrWrap
{
    u8             pad_00[0x08];
    StudioHdrData* m_pStudioHdr;
};

struct AnimEntity
{
    u8              pad_00[0x10];
    void*           m_pRenderableVtbl;
    u8              pad_18[0x10c8];
    CStudioHdrWrap* m_pStudioHdr;
};

extern "C"
{
    void LockStudioHdr_1407CA870(AnimEntity* self);
    bool IsValidBodygroupModel_1407CA9F0(CStudioHdrWrap* hdr, s32 group, s32 modelIdx);
    void Warning_1408DDB70(const char* fmt, ...);
}

// @decomp va=0x1407cb140 size=207 symbol=Anim_GetBodygroupModelName_1407CB140 status=cleaned name=sub_1407cb140 subsys=animation
extern "C" DECOMP_NOINLINE const char* Anim_GetBodygroupModelName_1407CB140(AnimEntity* self, s32 group, s32 modelIdx)
{
    if (!self->m_pStudioHdr)
    {
        void* mdl = reinterpret_cast<void* (*)(void*)>(
            (*reinterpret_cast<void***>(&self->m_pRenderableVtbl))[0x58 / 8])(&self->m_pRenderableVtbl);
        if (mdl)
            LockStudioHdr_1407CA870(self);
    }
    CStudioHdrWrap* hdr = self->m_pStudioHdr;
    if (group < 0 || group >= hdr->m_pStudioHdr->m_nNumBodyParts)
    {
        Warning_1408DDB70("Body group index must be in [0, %i)", hdr->m_pStudioHdr->m_nNumBodyParts);
        return "";
    }
    if (!IsValidBodygroupModel_1407CA9F0(hdr, group, modelIdx))
        return "";
    StudioHdrData* data = hdr->m_pStudioHdr;
    u8* raw = reinterpret_cast<u8*>(data);
    s64 modelOff = static_cast<s64>(modelIdx) * 0x88;
    BodyPart* part = reinterpret_cast<BodyPart*>(raw + data->m_nBodyPartIndex) + group;
    StudioModel* model = reinterpret_cast<StudioModel*>(reinterpret_cast<u8*>(part) + part->m_nModelIndex + modelOff);
    return reinterpret_cast<const char*>(model) + model->m_nNameIndex;
}
} // namespace AnimTwinsW5J
