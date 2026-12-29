// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast
#include "tier0/platform.h"
#include <algorithm>

namespace ClientSortB0
{

struct Sub20
{
    f32 a[4];
    f32 b[4];
    f32 c[4];
};

struct Sub80
{
    f32 data[4];
};

struct Sub90
{
    f32 x, y;
};

struct ElemB0
{
    u32   f00;
    u32   f04;
    u16   f08;
    u16   f0a;
    u16   f0c;
    u16   f0e;
    u64   f10;
    u64   f18;
    Sub20 f20;
    u64   f50;
    u64   f58;
    u64   f60;
    u32   f68;
    u32   f6c;
    u32   f70;
    u32   f74;
    u32   f78;
    u32   f7c;
    Sub80 f80;
    Sub90 f90;
    u64   f98;
    u32   fa0;
    u32   m_bits0 : 24;
    u32   m_bits1 : 1;
    u32   m_bits2 : 1;
    u32   m_bits3 : 6;
    u8    pad_a8[8];

    DECOMP_NOINLINE ElemB0(const ElemB0& o);
    ElemB0() {}
};
static_assert(sizeof(ElemB0) == 0xB0, "ElemB0 must be 0xB0 bytes");

// @decomp va=0x1407b6500 symbol=??0ElemB0@ClientSortB0@@QEAA@AEBU01@@Z status=cleaned name=ClientSortB0::ElemB0::ElemB0(copy) subsys=client_entities
DECOMP_NOINLINE ElemB0::ElemB0(const ElemB0& o)
{
    f00 = o.f00;
    f04 = o.f04;
    f08 = o.f08;
    f0a = o.f0a;
    f0c = o.f0c;
    f0e = o.f0e;
    f10 = o.f10;
    f20 = o.f20;
    f50 = o.f50;
    f58 = o.f58;
    f60 = o.f60;
    f68 = o.f68;
    f6c = o.f6c;
    f70 = o.f70;
    f74 = o.f74;
    f78 = o.f78;
    f7c = o.f7c;
    f80 = o.f80;
    f90 = o.f90;
    f98 = o.f98;
    fa0 = o.fa0;
    m_bits0 = o.m_bits0;
    m_bits1 = o.m_bits1;
    m_bits2 = o.m_bits2;
}

static void Instantiate(const ElemB0* src, ElemB0* dst)
{
    new (dst) ElemB0(*src);
}

} // namespace ClientSortB0

void* g_ClientSortB0Keep = (void*)&ClientSortB0::Instantiate;
