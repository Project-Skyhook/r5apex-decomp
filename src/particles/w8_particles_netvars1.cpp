// Networked entity variable setters and quantization helpers (batch 1).
// @decomp-flags /fp:precise

#include "tier0/platform.h"
#include <intrin.h>
#include <math.h>

struct CDirtyFlagTableNV
{
    u8 _pad00[0x40];
    s16 m_Flags[1]; // +0x40
};

struct CNetGlobalsNV
{
    u8 _pad00[0x10];
    f32 m_flCurTime;                // +0x10
    u8 _pad14[0x64];
    CDirtyFlagTableNV* m_pDirtyTbl; // +0x78
};

struct CNetCfgNV
{
    u8 _pad00[0x68];
    f32 m_flEps; // +0x68
};

extern "C" {
extern CNetGlobalsNV* g_pNetGlobals_14d4ec368;
extern CNetCfgNV* g_pNetCfg_142348c78;
void OnChildDirty_140b5dfd0(void* pObj, s32 nFlag);
void SetChildFloatSub_140b42670(void* pSlot, f32 flVal);
f32 FloorF_141201848(f32 x);
}

static FORCEINLINE void MarkDirtyNV(void* pObj)
{
    s16 nIdx = *reinterpret_cast<s16*>(reinterpret_cast<u8*>(pObj) + 0x58);
    if (nIdx != -1)
    {
        _InterlockedOr16(&g_pNetGlobals_14d4ec368->m_pDirtyTbl->m_Flags[nIdx], 0x200);
    }
}

struct CNetChildNV
{
    u8 _pad00[0x58];
    s16 m_nNetIndex;       // +0x58
    u8 _pad5a[0x84];
    s16 m_nDefaultVal;     // +0xde
    u8 _pade0[0xc1d];
    u8 m_bSuppressNotify;  // +0xcfd
    u8 _padcfe[0x6b7];
    u8 m_bByteArr[0x0b];   // +0x13b5
    s32 m_nArr13C0[9];     // +0x13c0
    s32 m_nArr13E4[9];     // +0x13e4
    f32 m_flArr1408[9];    // +0x1408
    f32 m_flArr142C[9];    // +0x142c
    f32 m_flArr1450[9];    // +0x1450
    f32 m_flArr1474[9];    // +0x1474
    u8 _pad1498[0x24];
    s32 m_nArr14BC[9];     // +0x14bc
};

struct CNetSlotNV
{
    u8 m_bFlag0;           // +0x00
    u8 _pad01[0x03];
    s32 m_nField04;        // +0x04
    s32 m_nIndex;          // +0x08
    u8 _pad0c[0x04];
    f32 m_flVal10;         // +0x10
    s32 m_nField14;        // +0x14
    s32 m_nHandle18;       // +0x18
    u32 m_nField1C;        // +0x1c
    u32 m_nField20;        // +0x20
    u32 m_nField24;        // +0x24
    CNetChildNV* m_pChild; // +0x28
}; // size 0x30

struct CNetOwnerNV
{
    u8 _pad00[0x58];
    s16 m_nNetIndex;       // +0x58
    u8 _pad5a[0x119e];
    CNetSlotNV m_Slots[9]; // +0x11f8
};

static FORCEINLINE void SetChildIntInnerNV(CNetSlotNV* pSlot, s32 nVal)
{
    CNetChildNV* pChild = pSlot->m_pChild;
    s32 nElem = pSlot->m_nIndex;
    if (pChild->m_nArr14BC[nElem] != nVal)
    {
        MarkDirtyNV(pChild);
        pChild->m_nArr14BC[nElem] = nVal;
    }
}






struct CNetQuantObjNV
{
    u8 _pad00[0x58];
    s16 m_nNetIndex;  // +0x58
    u8 _pad5a[0xf8a];
    f32 m_flRaw;      // +0xfe4
    u8 _padfe8[0x04];
    f32 m_flTime;     // +0xfec
    f32 m_flQuant;    // +0xff0
};


struct CNetRGBNV
{
    u8 _pad00[0x58];
    s16 m_nNetIndex; // +0x58
    u8 _pad5a[0x86];
    u8 m_r;          // +0xe0
    u8 m_g;          // +0xe1
    u8 m_b;          // +0xe2
};

// @decomp va=0x140b6cc20 symbol=SetNetRGBNV status=cleaned name=sub_140b6cc20 subsys=particles
extern "C" DECOMP_NOINLINE void SetNetRGBNV(CNetRGBNV* pObj, s32 r, s32 g, s32 b)
{
    if (pObj->m_r != static_cast<u8>(r)) { MarkDirtyNV(pObj); pObj->m_r = static_cast<u8>(r); }
    if (pObj->m_g != static_cast<u8>(g)) { MarkDirtyNV(pObj); pObj->m_g = static_cast<u8>(g); }
    if (pObj->m_b != static_cast<u8>(b)) { MarkDirtyNV(pObj); pObj->m_b = static_cast<u8>(b); }
}
