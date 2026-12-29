// @decomp-ltcg

// ---------------------------------------------------------------------------
// Source Engine client entities: PopEffectHeap.
// ---------------------------------------------------------------------------

extern "C" __declspec(selectany) int _fltused = 0x9875;
// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast
#include "tier0/platform.h"
#include <intrin.h>

namespace ClientEffectHeap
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
    struct { Sub80 first; Sub90 second; } f80;
    u64   f98;
    u32   fa0;
    union { u32 flags; struct {
    u32   m_bits0 : 24;
    u32   m_bits1 : 1;
    u32   m_bits2 : 1;
    u32   m_bits3 : 6;
    }; };
    u8    pad_a8[8];

    ElemB0& operator=(const ElemB0&);
    template<bool MovingUp = false> FORCEINLINE void Copy(const ElemB0&);
    ElemB0() {}
};
static_assert(sizeof(ElemB0) == 0xB0, "ElemB0 must be 0xB0 bytes");

template<bool MovingUp>
FORCEINLINE void ElemB0::Copy(const ElemB0& o)
{
    f00 = o.f00;
    f04 = o.f04;
    f08 = o.f08;
    f0a = o.f0a;
    f0c = o.f0c;
    f0e = o.f0e;
    f10 = o.f10;
    _mm_storeu_ps(f20.a, _mm_loadu_ps(o.f20.a));
    _mm_storeu_ps(f20.b, _mm_loadu_ps(o.f20.b));
    _mm_storeu_ps(f20.c, _mm_loadu_ps(o.f20.c));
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
    f98 = o.f98;
    fa0 = o.fa0;
    m_bits0 = o.m_bits0;
    if (MovingUp)
    {
        u32 previous = static_cast<const volatile u32&>(flags);
        u32 incoming = static_cast<const volatile u32&>(o.flags);
        flags = previous ^ ((incoming ^ previous) & 0x1000000u);
    }
    else
        flags ^= (flags ^ o.flags) & 0x1000000u;
    m_bits2 = o.m_bits2;
}

DECOMP_NOINLINE ElemB0& ElemB0::operator=(const ElemB0& other)
{
    Copy(other);
    return *this;
}

using Compare = bool (*)(const ElemB0&, const ElemB0&);

// @decomp va=0x1407b7790 symbol=PopEffectHeap_1407B7790 status=cleaned name=PopEffectHeap subsys=client_entities
extern "C" DECOMP_NOINLINE void PopEffectHeap_1407B7790(ElemB0* first, s64 hole, s64 count, ElemB0&& value, Compare less)
{
    const s64 top = hole;
    s64 child = hole;
    const s64 last = (count - 1) >> 1;
    while (child < last)
    {
        child = child * 2 + 2;
        if (less(first[child], first[child - 1]))
            --child;
        first[hole].Copy(first[child]);
        hole = child;
    }
    if (child == last && count % 2 == 0)
    {
        first[hole] = first[count - 1];
        hole = count - 1;
    }
    for (s64 parent = (hole - 1) >> 1; top < hole && less(first[parent], value); parent = (hole - 1) >> 1)
    {
        first[hole].Copy<true>(first[parent]);
        hole = parent;
    }
    first[hole] = value;
}
}
