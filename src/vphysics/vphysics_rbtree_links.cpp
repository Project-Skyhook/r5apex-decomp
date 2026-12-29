// @decomp-flags /GA
// CUtlRBTree node link sentinel accessors for vphysics tree instantiations.

#include "tier0/platform.h"
#include <intrin.h>

// Side A vphysics: CUtlRBTree Links sentinel accessors


template <size_t NodeSize>
struct RBNodeShort_W11Ph
{
    u16 m_Left;
    u16 m_Right;
    u16 m_Parent;
    u16 m_Tag;
    u8  m_pad[NodeSize - 8];

    RBNodeShort_W11Ph()
    {
        _ReadWriteBarrier();
        m_Left = 0xFFFF;
        m_Right = 0xFFFF;
        m_Parent = 0xFFFF;
        m_Tag = 1;
    }
};

template <size_t NodeSize>
struct CUtlRBTreeShort_W11Ph
{
    void*                        m_LessFunc;
    RBNodeShort_W11Ph<NodeSize>* m_pElements;
};

struct RBNode32_W11Ph
{
    s32 m_Left;
    s32 m_Right;
    s32 m_Parent;
    s32 m_Tag;

    RBNode32_W11Ph()
    {
        _mm_storeu_si128((__m128i*)this, _mm_setr_epi32(-1, -1, -1, 1));
    }
};

struct CUtlRBTree32_W11Ph
{
    void* m_LessFunc;
    u8*   m_pElements;
};

template <size_t NodeSize, u64 Id>
static FORCEINLINE RBNodeShort_W11Ph<NodeSize>* TreeLinksShort_W11Ph(CUtlRBTreeShort_W11Ph<NodeSize>* pTree, u16 idx)
{
    static RBNodeShort_W11Ph<NodeSize> s_InvalidNode;
    if (idx != 0xFFFF)
        return &pTree->m_pElements[idx];
    return &s_InvalidNode;
}

// @decomp va=0x14054c540 symbol=TreeLinks_14054c540 status=cleaned name=sub_14054c540 subsys=physics
extern "C" DECOMP_NOINLINE RBNodeShort_W11Ph<20>* TreeLinks_14054c540(CUtlRBTreeShort_W11Ph<20>* pTree, u16 idx)
{
    return TreeLinksShort_W11Ph<20, 0x14054c540>(pTree, idx);
}

// @decomp va=0x14059dff0 symbol=TreeLinks_14059dff0 status=cleaned name=sub_14059dff0 subsys=physics
extern "C" DECOMP_NOINLINE RBNodeShort_W11Ph<16>* TreeLinks_14059dff0(CUtlRBTreeShort_W11Ph<16>* pTree, u16 idx)
{
    return TreeLinksShort_W11Ph<16, 0x14059dff0>(pTree, idx);
}

// @decomp va=0x14059ae70 symbol=TreeLinks_14059ae70 status=cleaned name=sub_14059ae70 subsys=physics
extern "C" DECOMP_NOINLINE RBNode32_W11Ph* TreeLinks_14059ae70(CUtlRBTree32_W11Ph* pTree, s32 idx)
{
    static RBNode32_W11Ph s_InvalidNode;
    if (idx != -1)
        return reinterpret_cast<RBNode32_W11Ph*>(pTree->m_pElements + (s64)idx * 24);
    return &s_InvalidNode;
}
