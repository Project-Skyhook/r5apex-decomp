// @decomp-ltcg
// @decomp-flags /GA
// @decomp-remove-flags /GT
#include "entity_tree_clear.h"
#include <intrin.h>

namespace
{
using TreeType = UtlTree::CUtlRBTree<u16, 32>;
using Node = UtlTree::RBNode<u16, 32>;
extern "C" TreeType g_Tree_1423A3740;

static DECOMP_NOINLINE Node* TreeLinks_140D28390(TreeType*, u16 index)
{
    static ServerTree::InvalidLinks nil;
    if (index != 0xffff)
        return &g_Tree_1423A3740.m_pElements[index];
    return reinterpret_cast<Node*>(&nil);
}

}

// @decomp va=0x140d116a0 size=193 symbol=TreeClear_140D116A0 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void TreeClear_140D116A0()
{
    ServerTree::Clear<32, g_Tree_1423A3740>(
        [](TreeType* tree, u16 i) { return TreeLinks_140D28390(tree, i); },
        [](TreeType*, u16) {});
}
