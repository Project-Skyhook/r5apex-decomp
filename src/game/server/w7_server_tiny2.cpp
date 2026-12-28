// Server-side tiny integer and EHANDLE lookup helpers.

#include "tier0/platform.h"

struct CEntInfo_ST2
{
    void* m_pEntity;
    u32 m_Serial;
    u8 pad0c[0x24];
}; // 0x30

extern "C" CEntInfo_ST2 g_EntList_ST2[];

static FORCEINLINE void* Resolve_ST2(u32 h)
{
    if (h == 0xffffffffu)
        return nullptr;
    CEntInfo_ST2* info = &g_EntList_ST2[h & 0xffffu];
    return (info->m_Serial == (h >> 16)) ? info->m_pEntity : nullptr;
}

struct HandleVec_ST2
{
    u32* m_pData;   // +0x00
    u8 pad08[0x10];
    s32 m_nSize;    // +0x18
};

extern "C" HandleVec_ST2** g_pHandleVecs_e477c0;

struct StrMapEntry_ST2
{
    const char* name; // +0x00
    void* value;      // +0x08
}; // size 0x10

struct StrMap_ST2
{
    u8 pad00[0x38];
    s32 m_nCount;              // +0x38
    u32 pad3c;
    StrMapEntry_ST2 m_Entries[1]; // +0x40 (value=+0x40, name=+0x48!)
};

struct RangeSub_ST2
{
    s32 lo;     // +0x00
    s32 hi;     // +0x04
    u64 pad08;
    s32 extra;  // +0x10
};

struct RangeOwner_ST2
{
    u64 pad00;
    RangeSub_ST2* m_pData; // +0x08
};

struct RangePairOut_ST2
{
    u64 pad00;
    s32 aHi[3];  // +0x08
    s32 aLo[2];  // +0x14
    s32 bHi[3];  // +0x1c
    s32 bLo[2];  // +0x28
    u64 z30;     // +0x30
    u32 z38;     // +0x38
    s32 bExtra;  // +0x3c
    s32 aExtra;  // +0x40
    u32 z44;     // +0x44
};

// @decomp va=0x140d54160 symbol=RangePair_Fill_d54160 status=matched subsys=server_and_world
extern "C" DECOMP_NOINLINE void RangePair_Fill_d54160(const RangeOwner_ST2* a, const RangeOwner_ST2* b, RangePairOut_ST2* out)
{
    s32 ahi = a ? a->m_pData->hi : -1;
    out->aHi[0] = ahi;
    out->aHi[1] = ahi;
    out->aHi[2] = ahi;
    s32 alo = a ? a->m_pData->lo : -1;
    out->aLo[0] = alo;
    out->aLo[1] = alo;
    s32 bhi = b->m_pData->hi;
    out->bHi[0] = bhi;
    out->bHi[1] = bhi;
    out->bHi[2] = bhi;
    s32 blo = b->m_pData->lo;
    out->bLo[0] = blo;
    out->bLo[1] = blo;
    out->z30 = 0;
    out->z38 = 0;
    out->z44 = 0;
    out->bExtra = b->m_pData->extra;
    out->aExtra = a ? a->m_pData->extra : 0;
}
