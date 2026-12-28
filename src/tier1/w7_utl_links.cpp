// @decomp-flags /GA
// Source Tier1: CUtlRBTree Links sentinel accessors

#include "tier0/platform.h"
#include <intrin.h>

template <size_t NodeSize>
struct RBNodeShort_W7
{
    u16 m_Left;
    u16 m_Right;
    u16 m_Parent;
    u16 m_Tag;
    u8  m_pad[NodeSize - 8];

    RBNodeShort_W7()
    {
        _ReadWriteBarrier();
        m_Left = 0xFFFF;
        m_Right = 0xFFFF;
        m_Parent = 0xFFFF;
        m_Tag = 1;
    }
};

template <size_t NodeSize>
struct CUtlRBTreeShort_W7
{
    void*                     m_LessFunc;  // +0x00
    RBNodeShort_W7<NodeSize>* m_pElements; // +0x08
};

template <size_t NodeSize, u64 Id>
static __forceinline RBNodeShort_W7<NodeSize>* TreeLinksShort_W7(CUtlRBTreeShort_W7<NodeSize>* pTree, u16 idx)
{
    static RBNodeShort_W7<NodeSize> s_InvalidNode;
    RBNodeShort_W7<NodeSize>* nil = &s_InvalidNode;
    if (idx != 0xFFFF)
        return &pTree->m_pElements[idx];
    return nil;
}

struct RBNode32_W7
{
    s32 m_Left;
    s32 m_Right;
    s32 m_Parent;
    s32 m_Tag;

    RBNode32_W7()
    {
        _mm_storeu_si128((__m128i*)this, _mm_setr_epi32(-1, -1, -1, 1));
    }
};

struct CUtlRBTree32_W7
{
    void* m_LessFunc; // +0x00
    u8*   m_pElements;// +0x08
};

template <u64 Id>
static __forceinline RBNode32_W7* TreeSentinel32_W7()
{
    static RBNode32_W7 s_InvalidNode;
    return &s_InvalidNode;
}

extern "C" {

// @decomp va=0x1401ea0e0 symbol=TreeLinks_1401ea0e0 status=matched name=sub_1401ea0e0 subsys=engine_core
RBNodeShort_W7<24>* TreeLinks_1401ea0e0(CUtlRBTreeShort_W7<24>* pTree, u16 idx)
{
    return TreeLinksShort_W7<24, 0x1401ea0e0>(pTree, idx);
}

// @decomp va=0x14026b9c0 symbol=TreeLinks_14026b9c0 status=matched name=sub_14026b9c0 subsys=engine_core
RBNodeShort_W7<24>* TreeLinks_14026b9c0(CUtlRBTreeShort_W7<24>* pTree, u16 idx)
{
    return TreeLinksShort_W7<24, 0x14026b9c0>(pTree, idx);
}

// @decomp va=0x14026bf70 symbol=TreeLinks_14026bf70 status=matched name=sub_14026bf70 subsys=engine_core
RBNodeShort_W7<72>* TreeLinks_14026bf70(CUtlRBTreeShort_W7<72>* pTree, u16 idx)
{
    return TreeLinksShort_W7<72, 0x14026bf70>(pTree, idx);
}

// @decomp va=0x1402a76a0 symbol=TreeLinks_1402a76a0 status=matched name=sub_1402a76a0 subsys=engine_core
RBNodeShort_W7<24>* TreeLinks_1402a76a0(CUtlRBTreeShort_W7<24>* pTree, u16 idx)
{
    return TreeLinksShort_W7<24, 0x1402a76a0>(pTree, idx);
}

// @decomp va=0x1402ce040 symbol=TreeLinks_1402ce040 status=matched name=sub_1402ce040 subsys=network
RBNodeShort_W7<24>* TreeLinks_1402ce040(CUtlRBTreeShort_W7<24>* pTree, u16 idx)
{
    return TreeLinksShort_W7<24, 0x1402ce040>(pTree, idx);
}

// @decomp va=0x1402ce560 symbol=TreeLinks_1402ce560 status=matched name=sub_1402ce560 subsys=network
RBNodeShort_W7<72>* TreeLinks_1402ce560(CUtlRBTreeShort_W7<72>* pTree, u16 idx)
{
    return TreeLinksShort_W7<72, 0x1402ce560>(pTree, idx);
}

// @decomp va=0x14033fde0 symbol=TreeLinks_14033fde0 status=matched name=sub_14033fde0 subsys=network
RBNodeShort_W7<160>* TreeLinks_14033fde0(CUtlRBTreeShort_W7<160>* pTree, u16 idx)
{
    return TreeLinksShort_W7<160, 0x14033fde0>(pTree, idx);
}

// @decomp va=0x1402244b0 symbol=TreeLinks_1402244b0 status=matched name=sub_1402244b0 subsys=engine_core
RBNodeShort_W7<16>* TreeLinks_1402244b0(CUtlRBTreeShort_W7<16>* pTree, u16 idx)
{
    return TreeLinksShort_W7<16, 0x1402244b0>(pTree, idx);
}

// @decomp va=0x140224800 symbol=TreeLinks_140224800 status=matched name=sub_140224800 subsys=engine_core
RBNodeShort_W7<16>* TreeLinks_140224800(CUtlRBTreeShort_W7<16>* pTree, u16 idx)
{
    return TreeLinksShort_W7<16, 0x140224800>(pTree, idx);
}

// @decomp va=0x140225610 symbol=TreeLinks_140225610 status=matched name=sub_140225610 subsys=engine_core
RBNodeShort_W7<32>* TreeLinks_140225610(CUtlRBTreeShort_W7<32>* pTree, u16 idx)
{
    return TreeLinksShort_W7<32, 0x140225610>(pTree, idx);
}

// @decomp va=0x1402a6900 symbol=TreeLinks_1402a6900 status=matched name=sub_1402a6900 subsys=engine_core
RBNodeShort_W7<76>* TreeLinks_1402a6900(CUtlRBTreeShort_W7<76>* pTree, u16 idx)
{
    return TreeLinksShort_W7<76, 0x1402a6900>(pTree, idx);
}

// @decomp va=0x1402ce2b0 symbol=TreeLinks_1402ce2b0 status=matched name=sub_1402ce2b0 subsys=network
RBNodeShort_W7<32>* TreeLinks_1402ce2b0(CUtlRBTreeShort_W7<32>* pTree, u16 idx)
{
    return TreeLinksShort_W7<32, 0x1402ce2b0>(pTree, idx);
}

// @decomp va=0x1401f8a50 symbol=TreeLinks32_1401f8a50 status=matched name=sub_1401f8a50 subsys=engine_core
RBNode32_W7* TreeLinks32_1401f8a50(CUtlRBTree32_W7* pTree, s32 idx)
{
    RBNode32_W7* nil = TreeSentinel32_W7<0x1401f8a50>();
    if (idx != -1)
        return (RBNode32_W7*)(pTree->m_pElements + (ptrdiff_t)idx * 24);
    return nil;
}

// @decomp va=0x140224770 symbol=TreeLinks32_140224770 status=matched name=sub_140224770 subsys=engine_core
RBNode32_W7* TreeLinks32_140224770(CUtlRBTree32_W7* pTree, s32 idx)
{
    RBNode32_W7* nil = TreeSentinel32_W7<0x140224770>();
    if (idx != -1)
        return (RBNode32_W7*)(pTree->m_pElements + (ptrdiff_t)idx * 24);
    return nil;
}

// @decomp va=0x14026b570 symbol=TreeLinks32_14026b570 status=matched name=sub_14026b570 subsys=engine_core
RBNode32_W7* TreeLinks32_14026b570(CUtlRBTree32_W7* pTree, s32 idx)
{
    RBNode32_W7* nil = TreeSentinel32_W7<0x14026b570>();
    if (idx != -1)
        return (RBNode32_W7*)(pTree->m_pElements + (ptrdiff_t)idx * 48);
    return nil;
}

// @decomp va=0x1402a0e70 symbol=TreeLinks32_1402a0e70 status=matched name=sub_1402a0e70 subsys=engine_core
RBNode32_W7* TreeLinks32_1402a0e70(CUtlRBTree32_W7* pTree, s32 idx)
{
    RBNode32_W7* nil = TreeSentinel32_W7<0x1402a0e70>();
    if (idx != -1)
        return (RBNode32_W7*)(pTree->m_pElements + (ptrdiff_t)idx * 40);
    return nil;
}

} // extern "C"
