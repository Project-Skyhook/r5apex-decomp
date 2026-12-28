// Networked entity dirty-flag setters and bitfield mutators.
// @decomp-flags /fp:precise

#include "tier0/platform.h"
#include <intrin.h>

struct CDirtyFlagTableND
{
    u8 _pad00[0x40];
    s16 m_Flags[1]; // +0x40
};

struct CNetGlobalsND
{
    u8 _pad00[0x78];
    CDirtyFlagTableND* m_pDirtyTbl; // +0x78
};

struct CNetBaseND
{
    u8 _pad00[0x58];
    s16 m_nNetIndex; // +0x58
};

extern "C" {
extern CNetGlobalsND* g_pNetGlobals_14d4ec368;
void OnFieldDirty_140b5dfd0(void* pObj, s32 nFlag);
}

static FORCEINLINE void MarkDirtyND(CNetBaseND* pObj)
{
    if (pObj->m_nNetIndex != -1)
    {
        _InterlockedOr16(&g_pNetGlobals_14d4ec368->m_pDirtyTbl->m_Flags[pObj->m_nNetIndex], 0x200);
    }
}

struct CNetVecPairND
{
    u8 _pad00[0x58];
    s16 m_nNetIndex; // +0x58
    u8 _pad5a[0x1a6];
    s32 m_v0[2];     // +0x200, +0x204
    s32 m_v1[2];     // +0x208, +0x20c
    s32 m_v2[2];     // +0x210, +0x214
};


struct CNetQuadND
{
    u8 _pad00[0x58];
    s16 m_nNetIndex; // +0x58
    u8 _pad5a[0x29e];
    s32 m_arr[4];    // +0x2f8..+0x304
};

// @decomp va=0x140b608b0 symbol=ResetNetQuadND status=cleaned name=sub_140b608b0 subsys=particles
extern "C" DECOMP_NOINLINE void ResetNetQuadND(CNetQuadND* pObj)
{
    if (pObj->m_arr[0] != 0) { MarkDirtyND(reinterpret_cast<CNetBaseND*>(pObj)); pObj->m_arr[0] = 0; }
    if (pObj->m_arr[1] != 0) { MarkDirtyND(reinterpret_cast<CNetBaseND*>(pObj)); pObj->m_arr[1] = 0; }
    if (pObj->m_arr[2] != 0) { MarkDirtyND(reinterpret_cast<CNetBaseND*>(pObj)); pObj->m_arr[2] = 0; }
    if (pObj->m_arr[3] != 0) { MarkDirtyND(reinterpret_cast<CNetBaseND*>(pObj)); pObj->m_arr[3] = 0; }
}

struct CNetBitfieldND
{
    u8 _pad00[0x58];
    s16 m_nNetIndex; // +0x58
    u8 _pad5a[0x446];
    u32 m_nFlags;    // +0x4a0
};


struct CNetChildND
{
    u8 _pad00[0x58];
    s16 m_nNetIndex;    // +0x58
    u8 _pad5a[0xca3];
    u8 m_bFlagCFD;      // +0xcfd
    u8 _padcfe[0x7e2];
    f32 m_flValues[1];  // +0x14e0
};

struct CNetSlotND
{
    s32 m_nValueIndex;     // +0x00
    u8 _pad04[0x1c];
    CNetChildND* m_pChild; // +0x20
    u8 _pad28[0x08];
}; // size 0x30

struct CNetOwnerND
{
    u8 _pad00[0x58];
    s16 m_nNetIndex;       // +0x58
    u8 _pad5a[0x11a6];
    CNetSlotND m_Slots[1]; // +0x1200
};

