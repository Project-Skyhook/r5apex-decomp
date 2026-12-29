// Server-side range-pair descriptor population helper.

#include "tier0/platform.h"

struct RangeBounds
{
    s32 lo;    // +0x00
    s32 hi;    // +0x04
    u64 pad08;
    s32 extra; // +0x10
};

struct RangeOwner
{
    u64 pad00;
    RangeBounds* m_pData; // +0x08
};

struct RangePairOutput
{
    u64 pad00;
    s32 aHi[3]; // +0x08
    s32 aLo[2]; // +0x14
    s32 bHi[3]; // +0x1c
    s32 bLo[2]; // +0x28
    u64 z30;    // +0x30
    u32 z38;    // +0x38
    s32 bExtra; // +0x3c
    s32 aExtra; // +0x40
    u32 z44;    // +0x44
};

// Broadcasts bounds (hi, lo, extra) from optional owner a (defaulting to -1/0)
// and required owner b into RangePairOutput.
// @decomp va=0x140d54160 symbol=RangePair_Fill status=cleaned name=RangePair_Fill subsys=server_and_world
extern "C" DECOMP_NOINLINE void RangePair_Fill(const RangeOwner* a, const RangeOwner* b, RangePairOutput* out)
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
