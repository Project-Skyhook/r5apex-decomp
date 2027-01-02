#include <intrin.h>
#include "tier0/platform.h"

namespace SharedCCA1D0
{
struct ModelInfo;
struct ModelInfoVtbl
{
    void* reserved;
    void* (*GetModel)(ModelInfo*, s32);
};

struct ModelInfo
{
    ModelInfoVtbl* vtbl;
};

struct RawStudio
{
    byte pad00[0x134];
    s32 m_nNumPoseParams; // +0x134
};

struct VirtualModel
{
    byte pad00[0x60];
    s32 m_nNumPoseParams; // +0x60
};

struct StudioHdr
{
    byte pad00[0x08];
    RawStudio* m_pStudioHdr;  // +0x08
    VirtualModel* m_pVModel;  // +0x10
};

struct BaseAnimating
{
    byte pad00[0xde];
    s16 m_nModelIndex;     // +0xde
    byte padE0[0xef8];
    StudioHdr* m_pStudio;  // +0xfd8
};

extern "C" ModelInfo* g_pModelInfo_14D4EC360;
extern "C" void LockStudioHdr_140B4F170(BaseAnimating* self);
extern "C" bool IsValidStudio_14033D9C0(StudioHdr* hdr);
extern "C" float SetPoseParam_140CC6BD0(BaseAnimating* self, StudioHdr* hdr, s32 idx, float val);

static __forceinline StudioHdr* GetModelPtr(BaseAnimating* self)
{
    StudioHdr* hdr = self->m_pStudio;
    if (!hdr)
    {
        if (g_pModelInfo_14D4EC360->vtbl->GetModel(g_pModelInfo_14D4EC360, self->m_nModelIndex))
            LockStudioHdr_140B4F170(self);
        hdr = self->m_pStudio;
    }
    if (hdr && hdr->m_pStudioHdr)
        return hdr;
    return nullptr;
}
} // namespace SharedCCA1D0

// @decomp va=0x140cca1d0 symbol=ResetPoseParameters_140CCA1D0 status=cleaned name=ResetPoseParameters subsys=server_and_world
extern "C" DECOMP_NOINLINE void ResetPoseParameters_140CCA1D0(SharedCCA1D0::BaseAnimating* self)
{
    using namespace SharedCCA1D0;
    if (!self->m_pStudio)
    {
        const s32 index = self->m_nModelIndex;
        _ReadBarrier();
        if (g_pModelInfo_14D4EC360->vtbl->GetModel(g_pModelInfo_14D4EC360, index))
            LockStudioHdr_140B4F170(self);
    }
    StudioHdr* hdr = self->m_pStudio;
    if (!hdr || !hdr->m_pStudioHdr || !IsValidStudio_14033D9C0(hdr))
        return;

    s32 count;
    if (!hdr->m_pVModel)
    {
        if (!hdr->m_pStudioHdr)
            return;
        count = hdr->m_pStudioHdr->m_nNumPoseParams;
    }
    else
        count = hdr->m_pVModel->m_nNumPoseParams;

    for (s32 i = 0; i < count; ++i)
        SetPoseParam_140CC6BD0(self, GetModelPtr(self), i, 0.0f);
}
