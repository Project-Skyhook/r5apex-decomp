// @decomp-ltcg
// @decomp-remove-flags /GT
// CUtlRBTree link sentinel accessors.
// @decomp-flags /GA

#include "tier0/platform.h"
#include <intrin.h>
#include <cstring>
#include "tier1/utlmemory.h"

// CUtlRBTree Links sentinel accessors


template <size_t NodeSize>
struct RBNodeShort_W11Pt
{
    u16 m_Left;
    u16 m_Right;
    u16 m_Parent;
    u16 m_Tag;
    u8  m_Value[NodeSize - 8];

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
extern "C" RBNodeShort_W11Pt<48>* g_Nodes_1427BF0D8;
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
        return &g_Nodes_1427BF0D8[idx];
    return &s_InvalidNode;
}

// @decomp va=0x140bcaae0 linkage=internal caller=OtherMap_Find_140BC2110 symbol=TreeLinks_140bcaae0 status=cleaned name=sub_140bcaae0 subsys=particles
static DECOMP_NOINLINE RBNodeShort_W11Pt<56>* TreeLinks_140bcaae0(CUtlRBTreeShort_W11Pt<56>*, u16 idx)
{
    static RBNodeShort_W11Pt<56> s_InvalidNode;
    if (idx != 0xFFFF)
        return &g_Nodes_14234C0B8[idx];
    return &s_InvalidNode;
}

extern "C" void* g_Vtbl_1414d9df8[];

struct MapValueVector
{
    void** vtbl;
    CUtlMemory<u8> mem;
    s32 count;

    FORCEINLINE void ClearStorage()
    {
        vtbl = g_Vtbl_1414d9df8;
        count = 0;
        // Both the vector and its storage release owned memory during teardown.
        mem.Purge();
        mem.Purge();
    }
};

// @decomp va=0x140bc21e0 symbol=UtlVec_Dtor_140BC21E0 status=cleaned name=sub_140bc21e0 subsys=particles
extern "C" DECOMP_NOINLINE void UtlVec_Dtor_140BC21E0(MapValueVector* self)
{
    self->ClearStorage();
}

namespace
{
struct MapLookupKey
{
    u32 key;
    MapValueVector value;

    ~MapLookupKey() { UtlVec_Dtor_140BC21E0(&value); }
};
static_assert(sizeof(MapLookupKey) == 48, "Map value stride");
extern "C" u16 g_OtherRoot_14234c0d0;
extern "C" bool (*g_OtherLess_14234c0b0)(const void*, const void*);

}

// @decomp va=0x140bc2110 symbol=OtherMap_Find_140BC2110 status=cleaned name=OtherMap_Find subsys=particles
extern "C" DECOMP_NOINLINE u16 OtherMap_Find_140BC2110(CUtlRBTreeShort_W11Pt<56>* tree, const u32* keyPtr)
{
    u16 cur = g_OtherRoot_14234c0d0;
    const u16 invalid = 0xffff;
    MapLookupKey buf;
    buf.value.mem.m_nGrowSize = 0;
    buf.value.count = 0;
    buf.value.vtbl = g_Vtbl_1414d9df8;
    buf.key = *keyPtr;
    const __m128i zero = _mm_setzero_si128();
    std::memcpy(&buf.value.mem, &zero, sizeof(zero));
    if (cur != invalid)
    {
        do
        {
            const u8* current = g_Nodes_14234C0B8[cur].m_Value;
            if (g_OtherLess_14234c0b0(&buf, current))
                cur = TreeLinks_140bcaae0(tree, cur)->m_Left;
            else
            {
                current = g_Nodes_14234C0B8[cur].m_Value;
                if (!g_OtherLess_14234c0b0(current, &buf))
                    break;
                cur = TreeLinks_140bcaae0(tree, cur)->m_Right;
            }
        } while (cur != invalid);
    }
    return cur;
}
