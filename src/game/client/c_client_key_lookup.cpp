#include "tier1/utl_tree_ops.h"
#include <intrin.h>

namespace
{
struct TreeValue
{
    void* methods;
    u8 data[16];
    u64 reserved;
    u32 count;
};

struct SearchKey
{
    u64 id;
    u64 reserved;
    TreeValue value;
};
using Tree = UtlTree::CUtlRBTree<u16, 64>;
using Node = UtlTree::RBNode<u16, 64>;
extern "C" Node* GetLinks_140911CB0(Tree*, u16);
extern "C" void ReleaseValue_140911480(TreeValue*);
extern "C" void* g_Methods_14147A830;
}

// @decomp va=0x1409113b0 symbol=FindClientKey_1409113B0 status=cleaned name=FindClientKey subsys=client_entities
extern "C" DECOMP_NOINLINE u16 FindClientKey_1409113B0(Tree* tree, const u64* key)
{
    SearchKey search;
    search.reserved = 0;
    _mm_storeu_si128(reinterpret_cast<__m128i*>(search.value.data), _mm_setzero_si128());
    search.value.reserved = 0;
    search.value.count = 0;
    search.value.methods = &g_Methods_14147A830;
    search.id = *key;
    u16 index = tree->m_Root;
    while (index != 0xffff)
    {
        if (tree->m_LessFunc(&search, tree->m_pElements[index].m_pad))
            index = GetLinks_140911CB0(tree, index)->m_Left;
        else if (tree->m_LessFunc(tree->m_pElements[index].m_pad, &search))
            index = GetLinks_140911CB0(tree, index)->m_Right;
        else
            break;
    }
    ReleaseValue_140911480(&search.value);
    return index;
}
