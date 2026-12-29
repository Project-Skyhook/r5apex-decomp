// CUtlRBTree link sentinel accessors.
// @decomp-flags /GA

#include "tier0/platform.h"
#include <intrin.h>

// CUtlRBTree Links sentinel accessors


template <size_t NodeSize>
struct RBNodeShort_W11Pt
{
    u16 m_Left;
    u16 m_Right;
    u16 m_Parent;
    u16 m_Tag;
    u8  m_pad[NodeSize - 8];

    RBNodeShort_W11Pt()
    {
        _ReadWriteBarrier();
        m_Left = 0xFFFF;
        m_Right = 0xFFFF;
        m_Parent = 0xFFFF;
        m_Tag = 1;
    }
};

template <size_t NodeSize>
struct CUtlRBTreeShort_W11Pt
{
    void*                        m_LessFunc;
    RBNodeShort_W11Pt<NodeSize>* m_pElements;
};

template <size_t NodeSize, u64 Id>
static FORCEINLINE RBNodeShort_W11Pt<NodeSize>* TreeLinksShort_W11Pt(CUtlRBTreeShort_W11Pt<NodeSize>* pTree, u16 idx)
{
    static RBNodeShort_W11Pt<NodeSize> s_InvalidNode;
    if (idx != 0xFFFF)
        return &pTree->m_pElements[idx];
    return &s_InvalidNode;
}

extern "C" RBNodeShort_W11Pt<24>* g_Nodes_142384BA8;
extern "C" RBNodeShort_W11Pt<48>* g_Nodes_14238F198_W11;
extern "C" RBNodeShort_W11Pt<56>* g_Nodes_14234C0B8;

// @decomp va=0x140f40760 symbol=TreeLinks_140f40760 status=cleaned name=sub_140f40760 subsys=particles
extern "C" DECOMP_NOINLINE RBNodeShort_W11Pt<12>* TreeLinks_140f40760(CUtlRBTreeShort_W11Pt<12>* pTree, u16 idx)
{
    return TreeLinksShort_W11Pt<12, 0x140f40760>(pTree, idx);
}

// @decomp va=0x140bca810 symbol=TreeLinks_140bca810 status=cleaned name=sub_140bca810 subsys=particles
extern "C" DECOMP_NOINLINE RBNodeShort_W11Pt<24>* TreeLinks_140bca810(CUtlRBTreeShort_W11Pt<24>*, u16 idx)
{
    static RBNodeShort_W11Pt<24> s_InvalidNode;
    if (idx != 0xFFFF)
        return &g_Nodes_142384BA8[idx];
    return &s_InvalidNode;
}

// @decomp va=0x140f40580 symbol=TreeLinks_140f40580 status=cleaned name=sub_140f40580 subsys=particles
extern "C" DECOMP_NOINLINE RBNodeShort_W11Pt<48>* TreeLinks_140f40580(CUtlRBTreeShort_W11Pt<48>*, u16 idx)
{
    static RBNodeShort_W11Pt<48> s_InvalidNode;
    if (idx != 0xFFFF)
        return &g_Nodes_14238F198_W11[idx];
    return &s_InvalidNode;
}

// @decomp va=0x140bcaae0 symbol=TreeLinks_140bcaae0 status=cleaned name=sub_140bcaae0 subsys=particles
extern "C" DECOMP_NOINLINE RBNodeShort_W11Pt<56>* TreeLinks_140bcaae0(CUtlRBTreeShort_W11Pt<56>*, u16 idx)
{
    static RBNodeShort_W11Pt<56> s_InvalidNode;
    if (idx != 0xFFFF)
        return &g_Nodes_14234C0B8[idx];
    return &s_InvalidNode;
}
