// CBaseAnimating skin name lookup helper.
#include "tier0/platform.h"

struct ModelInfoVTable
{
    void* pad_00;
    void* (*GetModel)(void*, s32);
};

struct IModelInfo
{
    ModelInfoVTable* vtbl;
};

extern "C" IModelInfo* g_ModelInfo_14D4EC360;
extern "C" void Warning_1408DDB70(const char* fmt, ...);

struct StudioHdrData
{
    u8 pad_00[0xe0];
    s32 m_nNumSkinRef;      // +0xe0
    s32 m_nNumSkinFamilies; // +0xe4
    s32 m_nSkinIndex;       // +0xe8
};

struct CStudioHdrWrap
{
    u8 pad_00[0x08];
    StudioHdrData* m_pStudioHdr;
};

struct AnimatingEnt
{
    u8 pad_00[0xde];
    s16 m_nModelIndex;      // +0xde
    u8 pad_e0[0xfd8 - 0xe0];
    CStudioHdrWrap* m_pStudioHdr; // +0xfd8
};

extern "C" void BaseAnimating_LockStudioHdr_140B4F170(AnimatingEnt* self);

// @decomp va=0x140b51b70 symbol=BaseAnimating_GetSkinName_140B51B70 status=cleaned name=CBaseAnimating::GetSkinName subsys=particles
extern "C" DECOMP_NOINLINE const char* BaseAnimating_GetSkinName_140B51B70(AnimatingEnt* self, s32 skinIdx)
{
    if (!self->m_pStudioHdr)
    {
        s32 modelIdx = self->m_nModelIndex;
        if (g_ModelInfo_14D4EC360->vtbl->GetModel(g_ModelInfo_14D4EC360, modelIdx))
            BaseAnimating_LockStudioHdr_140B4F170(self);
    }
    CStudioHdrWrap* hdr = self->m_pStudioHdr;
    if (!hdr || !hdr->m_pStudioHdr)
    {
        Warning_1408DDB70("Invalid skin index %i (total 0)\n", skinIdx);
        return "";
    }
    StudioHdrData* data = hdr->m_pStudioHdr;
    if (skinIdx < 0 || skinIdx > data->m_nNumSkinFamilies)
    {
        Warning_1408DDB70("Invalid skin index %i (total %i)\n", skinIdx, data->m_nNumSkinFamilies);
        return "";
    }
    if (skinIdx == 0)
        return "";
    u8* skinBase = reinterpret_cast<u8*>(data) + data->m_nSkinIndex;
    size_t tableBytes = static_cast<size_t>(data->m_nNumSkinRef) * static_cast<size_t>(data->m_nNumSkinFamilies) * 2;
    size_t aligned = (reinterpret_cast<size_t>(skinBase) + tableBytes + 3) & ~static_cast<size_t>(3);
    s32* nameOffsets = reinterpret_cast<s32*>(aligned);
    return reinterpret_cast<const char*>(data) + nameOffsets[skinIdx - 1];
}
