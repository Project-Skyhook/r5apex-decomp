#include "tier0/platform.h"
#include <intrin.h>

namespace W8LeafC
{

// --- 0x1404192a0 & 0x140418fc0: Paged doubly-linked list unlink ---
template<size_t Stride, size_t PrevOff>
struct PagedList
{
    u8** pages;             // +0x00
    int pageCount;          // +0x08
    int pageBitsAndMask;    // +0x0C (top 5 bits = shift, low 27 bits = mask)
    u16 head;               // +0x10
    u16 tail;               // +0x12
    u16 pad14;
    u16 freeCount;          // +0x16
    u16 pad18;
    u16 maxIdx;             // +0x1A

    static FORCEINLINE u16& Prev(u8* elem)
    {
        return *reinterpret_cast<u16*>(elem + PrevOff);
    }

    static FORCEINLINE u16& Next(u8* elem)
    {
        return *reinterpret_cast<u16*>(elem + PrevOff + 2);
    }

    FORCEINLINE u8* At(u16 idx)
    {
        int packed = pageBitsAndMask;
        int shift = packed >> 27;
        s64 mask = static_cast<s64>(packed << 5) >> 5;
        return pages[static_cast<u32>(idx) >> shift] + (static_cast<u64>(idx) & mask) * Stride;
    }

    FORCEINLINE void Unlink(u16 idx)
    {
        int shift = pageBitsAndMask >> 27;
        if (static_cast<int>(static_cast<u32>(idx) >> shift) >= pageCount)
            return;
        if (idx > maxIdx)
            return;

        s64 mask = static_cast<s64>(pageBitsAndMask << 5) >> 5;
        u8* elem = pages[static_cast<u32>(idx) >> shift] + (static_cast<u64>(idx) & mask) * Stride;
        u16 prev = Prev(elem);
        if (prev == idx)
            return;

        if (prev != 0xFFFF)
        {
            u8* prevElem = pages[static_cast<u32>(prev) >> shift] + (static_cast<u64>(prev) & mask) * Stride;
            Next(prevElem) = Next(elem);
        }
        else
        {
            head = Next(elem);
        }

        u16 next = Next(elem);
        if (next != 0xFFFF)
        {
            u8* nextElem = At(next);
            Prev(nextElem) = Prev(elem);
        }
        else
        {
            tail = Prev(elem);
        }

        Next(elem) = idx;
        Prev(elem) = idx;
        freeCount -= 1;
    }
};

// --- 0x1403ed840 ---
struct TexFormatInfo
{
    u8 bpp;
    u8 blockSize;
};

extern "C" TexFormatInfo g_FmtTable_14130a860[];

struct TexMeta
{
    u8 pad00[0x10];
    u16 width10;            // +0x10
    u16 height12;           // +0x12
    u16 pad14;
    u16 fmt16;              // +0x16
    u8 pad18[0x05];
    u8 mipBias1D;           // +0x1D
    u8 sampleCount1E;       // +0x1E
    u8 pad1F[0x02];
    u8 mipExtra21;          // +0x21
    u8 mipTotal22;          // +0x22
    u8 pad23[0x14D];
    u8 mipSkip170;          // +0x170
};

// --- 0x1404436d0 & 0x140443400 ---
struct SortItem
{
    u8 pad00[0x10];
    int key10;              // +0x10
    u32 tie14;              // +0x14
};

struct SortCtx
{
    u8 pad00[0x0C];
    int base0C;             // +0x0C
    u8 pad10[0x85E];
    u16 wrap86E;            // +0x86E
};

static FORCEINLINE bool SortLess(const SortItem* a, const SortItem* b, const SortCtx* ctx)
{
    int ka = a->key10;
    int kb = b->key10;
    if (ka != kb)
    {
        int da = ka - ctx->base0C;
        if (da < 0)
            da += ctx->wrap86E;
        int db = kb - ctx->base0C;
        if (db < 0)
            db += ctx->wrap86E;
        return static_cast<u32>(da) < static_cast<u32>(db);
    }
    return a->tie14 < b->tie14;
}

} // namespace W8LeafC
using namespace W8LeafC;

// Median-of-three ordering helper for wrap-around SortItem pointer arrays.
// @decomp va=0x1404436d0 symbol=SortMed3_1404436d0 status=cleaned name=SortMedianOfThree subsys=rendering
extern "C" DECOMP_NOINLINE void SortMed3_1404436d0(SortItem** first, SortItem** mid, SortItem** last, const SortCtx* ctx)
{
    if (SortLess(*mid, *first, ctx))
    {
        SortItem* t = *mid;
        *mid = *first;
        *first = t;
    }
    if (SortLess(*last, *mid, ctx))
    {
        SortItem* t = *last;
        *last = *mid;
        *mid = t;
        if (SortLess(*mid, *first, ctx))
        {
            SortItem* t2 = *mid;
            *mid = *first;
            *first = t2;
        }
    }
}

