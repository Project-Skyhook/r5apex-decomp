// STL algorithm sorting and median helpers for particles.
// @decomp-flags /fp:precise

#include "tier0/platform.h"

// MSVC STL <algorithm> particle sorting and median helpers.


struct PairF32S2
{
    f32 x;
    f32 y;
};

static FORCEINLINE void SwapU64S2(PairF32S2* a, PairF32S2* b)
{
    u64 ta = *reinterpret_cast<u64*>(a);
    u64 tb = *reinterpret_cast<u64*>(b);
    *reinterpret_cast<u64*>(b) = ta;
    *reinterpret_cast<u64*>(a) = tb;
}

static FORCEINLINE void SwapByteS2(u8* a, u8* b)
{
    u8 tmp = *a;
    *a = *b;
    *b = tmp;
}

template <typename T, typename Pred, typename Swapper>
static FORCEINLINE void Med3ImplS2(T* pFirst, T* pMid, T* pLast, Pred pred, Swapper sw)
{
    if (pred(*pMid, *pFirst))
        sw(pMid, pFirst);
    if (pred(*pLast, *pMid))
    {
        sw(pLast, pMid);
        if (pred(*pMid, *pFirst))
            sw(pMid, pFirst);
    }
}

template <typename T, typename Pred, typename Swapper>
static FORCEINLINE void GuessMedianImplS2(T* pFirst, T* pMid, T* pLast, Pred pred, Swapper sw)
{
    ptrdiff_t nCount = pLast - pFirst;
    if (40 < nCount)
    {
        ptrdiff_t nStep = (nCount + 1) >> 3;
        ptrdiff_t nTwoStep = nStep << 1;
        Med3ImplS2(pFirst, pFirst + nStep, pFirst + nTwoStep, pred, sw);
        Med3ImplS2(pMid - nStep, pMid, pMid + nStep, pred, sw);
        Med3ImplS2(pLast - nTwoStep, pLast - nStep, pLast, pred, sw);
        Med3ImplS2(pFirst + nStep, pMid, pLast - nStep, pred, sw);
    }
    else
    {
        Med3ImplS2(pFirst, pMid, pLast, pred, sw);
    }
}

struct SwapperPairS2 { FORCEINLINE void operator()(PairF32S2* a, PairF32S2* b) const { SwapU64S2(a, b); } };
struct SwapperByteS2 { FORCEINLINE void operator()(u8* a, u8* b) const { SwapByteS2(a, b); } };
struct CmpPairX_S2 { FORCEINLINE bool operator()(const PairF32S2& a, const PairF32S2& b) const { return a.x < b.x; } };
struct CmpPairY_S2 { FORCEINLINE bool operator()(const PairF32S2& a, const PairF32S2& b) const { return a.y < b.y; } };
struct CmpByte_S2 { FORCEINLINE bool operator()(u8 a, u8 b) const { return a < b; } };



// @decomp va=0x140f432c0 symbol=GuessMedianByte_S2 status=cleaned name=sub_140f432c0 subsys=particles
extern "C" DECOMP_NOINLINE void GuessMedianByte_S2(u8* pFirst, u8* pMid, u8* pLast)
{
    GuessMedianImplS2(pFirst, pMid, pLast, CmpByte_S2(), SwapperByteS2());
}

static FORCEINLINE void PushHeapByIntPtr(s32** pFirst, ptrdiff_t nHole, ptrdiff_t nTop, s32* pVal)
{
    while (nTop < nHole)
    {
        ptrdiff_t nIdx = (nHole - 1) >> 1;
        if (!(*pFirst[nIdx] < *pVal))
            break;
        pFirst[nHole] = pFirst[nIdx];
        nHole = nIdx;
    }
    pFirst[nHole] = pVal;
}

static FORCEINLINE void AdjustHeapByIntPtr(s32** pFirst, ptrdiff_t nHole, ptrdiff_t nBottom, s32* pVal)
{
    ptrdiff_t nTop = nHole;
    ptrdiff_t nIdx = nHole;
    ptrdiff_t nMaxSeqNonLeaf = (nBottom - 1) >> 1;
    while (nIdx < nMaxSeqNonLeaf)
    {
        nIdx = 2 * nIdx + 2;
        if (*pFirst[nIdx] < *pFirst[nIdx - 1])
            --nIdx;
        pFirst[nHole] = pFirst[nIdx];
        nHole = nIdx;
    }
    if (nIdx == nMaxSeqNonLeaf && (nBottom & 1) == 0)
    {
        pFirst[nHole] = pFirst[nBottom - 1];
        nHole = nBottom - 1;
    }
    PushHeapByIntPtr(pFirst, nHole, nTop, pVal);
}

// @decomp va=0x140b09250 symbol=MakeHeapIntPtr_S2 status=cleaned name=sub_140b09250 subsys=particles
extern "C" DECOMP_NOINLINE void MakeHeapIntPtr_S2(s32** pFirst, s32** pLast)
{
    ptrdiff_t nBottom = pLast - pFirst;
    ptrdiff_t nHole = nBottom >> 1;
    while (0 < nHole)
    {
        --nHole;
        s32* pVal = pFirst[nHole];
        AdjustHeapByIntPtr(pFirst, nHole, nBottom, pVal);
    }
}

// @decomp va=0x140b09330 symbol=SortHeapIntPtr_S2 status=cleaned name=sub_140b09330 subsys=particles
extern "C" DECOMP_NOINLINE void SortHeapIntPtr_S2(s32** pFirst, s32** pLast)
{
    if (pLast - pFirst < 2)
        return;
    for (; 2 <= pLast - pFirst; --pLast)
    {
        if (pLast - pFirst >= 2)
        {
            s32** pBack = pLast - 1;
            s32* pVal = *pBack;
            *pBack = *pFirst;
            AdjustHeapByIntPtr(pFirst, 0, pBack - pFirst, pVal);
        }
    }
}
