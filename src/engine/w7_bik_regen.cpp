// Source Engine Core: BIK material texture plane regenerators (Y, Cr, Cb, A)

#include "tier0/platform.h"
#include <cstring>

struct BIKPlane
{
    u8* m_pData;  // +0x00
    u32 m_pad08;  // +0x08
    s32 m_nPitch; // +0x0C
};

struct BIKFrameSlot
{
    BIKPlane m_Y;  // +0x00
    BIKPlane m_Cr; // +0x10
    BIKPlane m_Cb; // +0x20
    BIKPlane m_A;  // +0x30
}; // sizeof = 0x40

struct BIKVideoInfo
{
    union {
        struct {
            u8           m_pad00[0x4C];
            u32          m_nCurFrame; // +0x4C
            BIKFrameSlot m_Frames[1]; // +0x50
        };
        BIKFrameSlot m_RawSlots[3];   // +0x00 (+2 = +0x80)
    };
};

struct IVTFTexture
{
    virtual void v0() = 0;  virtual void v1() = 0;  virtual void v2() = 0;  virtual void v3() = 0;
    virtual void v4() = 0;  virtual void v5() = 0;  virtual void v6() = 0;  virtual void v7() = 0;
    virtual void v8() = 0;  virtual void v9() = 0;  virtual void v10() = 0; virtual void v11() = 0;
    virtual void v12() = 0; virtual void v13() = 0; virtual void v14() = 0; virtual void v15() = 0;
    virtual void v16() = 0; virtual void v17() = 0;
    virtual s32 Width() = 0;                 // +0x90 (18)
    virtual s32 Height() = 0;                // +0x98 (19)
    virtual s32 RowSizeInBytes(s32 mip) = 0; // +0xA0 (20)
    virtual void v21() = 0;
    virtual s32 Format() = 0;                // +0xB0 (22)
    virtual s32 FaceCount() = 0;             // +0xB8 (23)
    virtual s32 FrameCount() = 0;            // +0xC0 (24)
    virtual void v25() = 0; virtual void v26() = 0; virtual void v27() = 0; virtual void v28() = 0;
    virtual void v29() = 0; virtual void v30() = 0; virtual void v31() = 0; virtual void v32() = 0;
    virtual void v33() = 0; virtual void v34() = 0; virtual void v35() = 0; virtual void v36() = 0;
    virtual void v37() = 0; virtual void v38() = 0;
    virtual s32 ComputeTotalSize() = 0;      // +0x138 (39)
    virtual void v40() = 0; virtual void v41() = 0;
    virtual u8* ImageData() = 0;             // +0x150 (42)
};

struct CBIKTextureRegenerator
{
    void*         m_vtable;  // +0x00
    BIKVideoInfo* m_pInfo;   // +0x08
    s32           m_nWidth;  // +0x10
    s32           m_nHeight; // +0x14
};

extern bool g_bWarnedBIKFormat[30];

static inline bool IsSupportedBIKFormat(s32 fmt)
{
    switch (fmt)
    {
    case 0:
    case 2:
    case 3:
    case 5:
    case 8:
    case 12:
    case 16:
    case 17:
    case 18:
    case 19:
    case 21:
    case 23:
    case 24:
    case 25:
    case 27:
    case 29:
        return true;
    default:
        return false;
    }
}

extern "C" {

// Copies the active BIK frame's Y (luma) plane row-by-row into the VTF texture buffer.
// @decomp va=0x1402acce0 symbol=BIKYRegen_Regenerate status=cleaned name=CBIKMaterialYTextureRegenerator::RegenerateTextureBits subsys=engine_core
void BIKYRegen_Regenerate(CBIKTextureRegenerator* pThis, void* /*pTex*/, IVTFTexture* pVTF)
{
    s32 w = pThis->m_nWidth;
    s32 h = pThis->m_nHeight;
    if (pVTF->FrameCount() > 1 || pVTF->FaceCount() > 1 || pVTF->Height() > 1 || pVTF->Width() > 1)
    {
        std::memset(pVTF->ImageData(), 0xFF, pVTF->ComputeTotalSize());
        return;
    }

    BIKFrameSlot* pFrame = &pThis->m_pInfo->m_Frames[pThis->m_pInfo->m_nCurFrame];
    u8* pSrc = pFrame->m_Y.m_pData;
    s32 srcPitch = pFrame->m_Y.m_nPitch;
    u16 dstPitch = (u16)pVTF->RowSizeInBytes(0);
    u8* pDst = pVTF->ImageData();
    s32 fmt = pVTF->Format();

    if (!IsSupportedBIKFormat(fmt))
    {
        if (!g_bWarnedBIKFormat[fmt])
            g_bWarnedBIKFormat[fmt] = true;
    }

    for (s32 y = 0; y < h; ++y)
    {
        std::memcpy(pDst, pSrc, w);
        pSrc += srcPitch;
        pDst += dstPitch;
    }
}

// Copies the active BIK frame's Cr (chroma-red) plane row-by-row into the VTF texture buffer.
// @decomp va=0x1402ad090 symbol=BIKCrRegen_Regenerate status=cleaned name=CBIKMaterialCrTextureRegenerator::RegenerateTextureBits subsys=engine_core
void BIKCrRegen_Regenerate(CBIKTextureRegenerator* pThis, void* /*pTex*/, IVTFTexture* pVTF)
{
    s32 w = pThis->m_nWidth;
    s32 h = pThis->m_nHeight;
    if (pVTF->FrameCount() > 1 || pVTF->FaceCount() > 1 || pVTF->Height() > 1 || pVTF->Width() > 1)
    {
        std::memset(pVTF->ImageData(), 0xFF, pVTF->ComputeTotalSize());
        return;
    }

    BIKFrameSlot* pFrame = &pThis->m_pInfo->m_Frames[pThis->m_pInfo->m_nCurFrame];
    u8* pSrc = pFrame->m_Cr.m_pData;
    s32 srcPitch = pFrame->m_Cr.m_nPitch;
    u16 dstPitch = (u16)pVTF->RowSizeInBytes(0);
    u8* pDst = pVTF->ImageData();
    s32 fmt = pVTF->Format();

    if (!IsSupportedBIKFormat(fmt))
    {
        if (!g_bWarnedBIKFormat[fmt])
            g_bWarnedBIKFormat[fmt] = true;
    }

    for (s32 y = 0; y < h; ++y)
    {
        std::memcpy(pDst, pSrc, w);
        pSrc += srcPitch;
        pDst += dstPitch;
    }
}

// Copies the active BIK frame's Cb (chroma-blue) plane row-by-row into the VTF texture buffer.
// @decomp va=0x1402ad240 symbol=BIKCbRegen_Regenerate status=cleaned name=CBIKMaterialCbTextureRegenerator::RegenerateTextureBits subsys=engine_core
void BIKCbRegen_Regenerate(CBIKTextureRegenerator* pThis, void* /*pTex*/, IVTFTexture* pVTF)
{
    s32 w = pThis->m_nWidth;
    s32 h = pThis->m_nHeight;
    if (pVTF->FrameCount() > 1 || pVTF->FaceCount() > 1 || pVTF->Height() > 1 || pVTF->Width() > 1)
    {
        std::memset(pVTF->ImageData(), 0xFF, pVTF->ComputeTotalSize());
        return;
    }

    BIKFrameSlot* pFrame = &pThis->m_pInfo->m_Frames[pThis->m_pInfo->m_nCurFrame];
    u8* pSrc = pFrame->m_Cb.m_pData;
    s32 srcPitch = pFrame->m_Cb.m_nPitch;
    u16 dstPitch = (u16)pVTF->RowSizeInBytes(0);
    u8* pDst = pVTF->ImageData();
    s32 fmt = pVTF->Format();

    if (!IsSupportedBIKFormat(fmt))
    {
        if (!g_bWarnedBIKFormat[fmt])
            g_bWarnedBIKFormat[fmt] = true;
    }

    for (s32 y = 0; y < h; ++y)
    {
        std::memcpy(pDst, pSrc, w);
        pSrc += srcPitch;
        pDst += dstPitch;
    }
}

// Copies the active BIK frame's alpha plane into the VTF texture buffer, or fills 0xFF if absent.
// @decomp va=0x1402acea0 symbol=BIKARegen_Regenerate status=cleaned name=CBIKMaterialATextureRegenerator::RegenerateTextureBits subsys=engine_core
void BIKARegen_Regenerate(CBIKTextureRegenerator* pThis, void* /*pTex*/, IVTFTexture* pVTF)
{
    s32 w = pThis->m_nWidth;
    s32 h = pThis->m_nHeight;
    if (pVTF->FrameCount() > 1 || pVTF->FaceCount() > 1 || pVTF->Height() > 1 || pVTF->Width() > 1)
    {
        std::memset(pVTF->ImageData(), 0xFF, pVTF->ComputeTotalSize());
        return;
    }

    BIKVideoInfo* pInfo = pThis->m_pInfo;
    u64 cur = pInfo->m_nCurFrame;
    u8* pSrc = pInfo->m_RawSlots[cur + 2].m_Y.m_pData;
    s32 srcPitch = pInfo->m_Frames[cur].m_A.m_nPitch;
    u16 dstPitch = (u16)pVTF->RowSizeInBytes(0);
    u8* pDst = pVTF->ImageData();
    s32 fmt = pVTF->Format();

    if (!IsSupportedBIKFormat(fmt))
    {
        if (!g_bWarnedBIKFormat[fmt])
            g_bWarnedBIKFormat[fmt] = true;
    }

    if (pSrc)
    {
        for (s32 y = 0; y < h; ++y)
        {
            std::memcpy(pDst, pSrc, w);
            pSrc += srcPitch;
            pDst += dstPitch;
        }
    }
    else
    {
        for (s32 y = 0; y < h; ++y)
        {
            std::memset(pDst, 0xFF, w);
            pDst += dstPitch;
        }
    }
}

} // extern "C"
