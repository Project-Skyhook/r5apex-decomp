// Source Engine CBaseAnimating studio bodygroup helpers.

#include "tier0/platform.h"

struct StudioModel
{
    u8  pad_00[0x40];
    s32 m_nNameOffset;
    u8  pad_44[0x44];
};
static_assert(sizeof(StudioModel) == 0x88, "StudioModel size");

struct BodyPart
{
    u8  pad_00[0x0c];
    s32 m_nModelIndex;
};
static_assert(sizeof(BodyPart) == 0x10, "BodyPart size");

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

struct AnimatingEnt
{
    u8              pad_00[0xde];
    s16             m_nModelIndex;
    u8              pad_e0[0xef8];
    CStudioHdrWrap* m_pStudioHdr;
};

extern "C" {
extern void* g_pModelInfo_14d4ec360;

void __cdecl    Warning_1408ddb70(const char* fmt, ...);
void __fastcall CBaseAnimating_LockStudioHdr(AnimatingEnt* self);
bool __fastcall CStudioHdr_IsValidBodygroupModel_1407CA9F0(CStudioHdrWrap* hdr, s32 group, s32 idx);
}

// @decomp va=0x140b4fa10 symbol=BaseAnimating_GetBodygroupModelNameByIdx_140B4FA10 status=cleaned name=CBaseAnimating::GetBodygroupModelNameByIdx subsys=particles
extern "C" DECOMP_NOINLINE const char* BaseAnimating_GetBodygroupModelNameByIdx_140B4FA10(
    AnimatingEnt* self, s32 group, s32 modelIdx)
{
    if (!self->m_pStudioHdr)
    {
        s32 mi = self->m_nModelIndex;
        void* mdl = reinterpret_cast<void*(*)(void*, s32)>(
            (*reinterpret_cast<void***>(g_pModelInfo_14d4ec360))[1])(g_pModelInfo_14d4ec360, mi);
        if (mdl)
            CBaseAnimating_LockStudioHdr(self);
    }
    CStudioHdrWrap* hdr = self->m_pStudioHdr;
    if (!hdr || !hdr->m_pStudioHdr)
        hdr = nullptr;
    if (group < 0 || group >= hdr->m_pStudioHdr->m_nNumBodyParts)
    {
        Warning_1408ddb70("Body group index must be in [0, %i)", hdr->m_pStudioHdr->m_nNumBodyParts);
        return "";
    }
    if (!CStudioHdr_IsValidBodygroupModel_1407CA9F0(hdr, group, modelIdx))
        return "";
    StudioHdrData* data = hdr->m_pStudioHdr;
    u8* raw = reinterpret_cast<u8*>(data);
    s64 modelOff = static_cast<s64>(modelIdx) * 0x88;
    BodyPart* part = reinterpret_cast<BodyPart*>(raw + data->m_nBodyPartIndex) + group;
    StudioModel* model = reinterpret_cast<StudioModel*>(reinterpret_cast<u8*>(part) + part->m_nModelIndex + modelOff);
    return reinterpret_cast<const char*>(model) + model->m_nNameOffset;
}
