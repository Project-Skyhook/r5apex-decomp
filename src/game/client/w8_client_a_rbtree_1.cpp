// @decomp-flags /GA
#include "tier0/platform.h"
#include <intrin.h>

// ---------------------------------------------------------------------------
// Source Engine CUtlRBTree sentinel Links accessors
// ---------------------------------------------------------------------------

struct RBNode32_W8
{
    s32 m_Left;
    s32 m_Right;
    s32 m_Parent;
    s32 m_Tag;

    RBNode32_W8()
    {
        _mm_storeu_si128(reinterpret_cast<__m128i*>(this), _mm_setr_epi32(-1, -1, -1, 1));
    }
};

struct CUtlRBTree32_W8
{
    void* m_LessFunc;  // +0x00
    u8*   m_pElements; // +0x08
};

template <u64 Id>
static __forceinline RBNode32_W8* TreeSentinel32_W8()
{
    static RBNode32_W8 s_InvalidNode;
    return &s_InvalidNode;
}

template <size_t NodeSize>
struct RBNodeShort_W8
{
    u16 m_Left;
    u16 m_Right;
    u16 m_Parent;
    u16 m_Tag;
    u8  m_pad[NodeSize - 8];

    RBNodeShort_W8()
    {
        _ReadWriteBarrier();
        m_Left = 0xFFFF;
        m_Right = 0xFFFF;
        m_Parent = 0xFFFF;
        m_Tag = 1;
    }
};

template <size_t NodeSize>
struct CUtlRBTreeShort_W8
{
    void*                     m_LessFunc;  // +0x00
    RBNodeShort_W8<NodeSize>* m_pElements; // +0x08
};

template <size_t NodeSize, u64 Id>
static __forceinline RBNodeShort_W8<NodeSize>* TreeLinksShort_W8(CUtlRBTreeShort_W8<NodeSize>* pTree, u16 idx)
{
    static RBNodeShort_W8<NodeSize> s_InvalidNode;
    RBNodeShort_W8<NodeSize>* nil = &s_InvalidNode;
    if (idx != 0xFFFF)
        return &pTree->m_pElements[idx];
    return nil;
}

extern "C"
{
    extern CUtlRBTree32_W8 g_Tree_1422D3B30;
    extern CUtlRBTree32_W8 g_Tree_1422C8CF0;
}

extern "C" {

// @decomp va=0x1406ba860 symbol=TreeLinks_1406BA860_W8 status=cleaned name=sub_1406ba860 subsys=client_entities
RBNode32_W8* TreeLinks_1406BA860_W8(CUtlRBTree32_W8* pTree, s32 idx)
{
    RBNode32_W8* nil = TreeSentinel32_W8<0x1406ba860>();
    if (idx != -1)
        return reinterpret_cast<RBNode32_W8*>(pTree->m_pElements + (ptrdiff_t)idx * 56);
    return nil;
}

// @decomp va=0x1406b6ca0 symbol=TreeLinks_1406B6CA0_W8 status=cleaned name=sub_1406b6ca0 subsys=client_entities
RBNodeShort_W8<16>* TreeLinks_1406B6CA0_W8(CUtlRBTreeShort_W8<16>* pTree, u16 idx)
{
    return TreeLinksShort_W8<16, 0x1406b6ca0>(pTree, idx);
}

// @decomp va=0x1406bab90 symbol=TreeLinks_1406BAB90_W8 status=cleaned name=sub_1406bab90 subsys=client_entities
RBNodeShort_W8<72>* TreeLinks_1406BAB90_W8(CUtlRBTreeShort_W8<72>* pTree, u16 idx)
{
    return TreeLinksShort_W8<72, 0x1406bab90>(pTree, idx);
}

// @decomp va=0x14070eda0 symbol=TreeLinks_14070EDA0_W8 status=cleaned name=sub_14070eda0 subsys=client_entities
RBNodeShort_W8<24>* TreeLinks_14070EDA0_W8(CUtlRBTreeShort_W8<24>* pTree, u16 idx)
{
    return TreeLinksShort_W8<24, 0x14070eda0>(pTree, idx);
}

// @decomp va=0x14070fd20 symbol=TreeLinks_14070FD20_W8 status=cleaned name=sub_14070fd20 subsys=client_entities
RBNode32_W8* TreeLinks_14070FD20_W8(CUtlRBTree32_W8* pTree, s32 idx)
{
    RBNode32_W8* nil = TreeSentinel32_W8<0x14070fd20>();
    if (idx != -1)
        return reinterpret_cast<RBNode32_W8*>(pTree->m_pElements + (ptrdiff_t)idx * 32);
    return nil;
}

// @decomp va=0x140711bf0 symbol=TreeLinks_140711BF0_W8 status=cleaned name=sub_140711bf0 subsys=client_entities
RBNode32_W8* TreeLinks_140711BF0_W8(CUtlRBTree32_W8* pTree, s32 idx)
{
    RBNode32_W8* nil = TreeSentinel32_W8<0x140711bf0>();
    if (idx != -1)
        return reinterpret_cast<RBNode32_W8*>(pTree->m_pElements + (ptrdiff_t)idx * 32);
    return nil;
}

// @decomp va=0x140711ec0 symbol=TreeLinks_140711EC0_W8 status=cleaned name=sub_140711ec0 subsys=client_entities
RBNode32_W8* TreeLinks_140711EC0_W8(CUtlRBTree32_W8* pTree, s32 idx)
{
    RBNode32_W8* nil = TreeSentinel32_W8<0x140711ec0>();
    if (idx != -1)
        return reinterpret_cast<RBNode32_W8*>(pTree->m_pElements + (ptrdiff_t)idx * 32);
    return nil;
}

// @decomp va=0x140711f50 symbol=TreeLinks_140711F50_W8 status=cleaned name=sub_140711f50 subsys=client_entities
RBNode32_W8* TreeLinks_140711F50_W8(CUtlRBTree32_W8* pTree, s32 idx)
{
    RBNode32_W8* nil = TreeSentinel32_W8<0x140711f50>();
    if (idx != -1)
        return reinterpret_cast<RBNode32_W8*>(pTree->m_pElements + (ptrdiff_t)idx * 32);
    return nil;
}

// @decomp va=0x1407122b0 symbol=TreeLinks_1407122B0_W8 status=cleaned name=sub_1407122b0 subsys=client_entities
RBNode32_W8* TreeLinks_1407122B0_W8(CUtlRBTree32_W8* pTree, s32 idx)
{
    RBNode32_W8* nil = TreeSentinel32_W8<0x1407122b0>();
    if (idx != -1)
        return reinterpret_cast<RBNode32_W8*>(pTree->m_pElements + (ptrdiff_t)idx * 32);
    return nil;
}

// @decomp va=0x1407127a0 symbol=TreeLinks_1407127A0_W8 status=cleaned name=sub_1407127a0 subsys=client_entities
RBNode32_W8* TreeLinks_1407127A0_W8(CUtlRBTree32_W8* pTree, s32 idx)
{
    RBNode32_W8* nil = TreeSentinel32_W8<0x1407127a0>();
    if (idx != -1)
        return reinterpret_cast<RBNode32_W8*>(pTree->m_pElements + (ptrdiff_t)idx * 32);
    return nil;
}

} // extern "C"
