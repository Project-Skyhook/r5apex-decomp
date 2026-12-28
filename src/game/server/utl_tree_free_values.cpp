// @decomp-flags /d2ssa-sdsu-trees-
#include "tier1/utl_tree_free_values.h"

using namespace TreeValueCleanup;

using Tree_u16_24 = UtlTree::CUtlRBTree<u16, 24>;
using Node_u16_24 = UtlTree::RBNode<u16, 24>;

extern "C" Node_u16_24* TreeLinks_140E7FE60(Tree_u16_24*, u16);
extern "C" void TreeClear_140E7FDA0(Tree_u16_24*);

// @decomp va=0x140e7e960 symbol=TreeFreeValues_140E7E960 status=matched name=sub_140e7e960 subsys=server_and_world
extern "C" DECOMP_NOINLINE void TreeFreeValues_140E7E960(u64 receiver)
{
    auto* tree = reinterpret_cast<Tree_u16_24*>(receiver);
    // Keep the receiver's home slot separate from the saved registers.
    _addcarry_u64(0, receiver, 0, &receiver);
    FreeValues<u16, 24, TreeLinks_140E7FE60, TreeClear_140E7FDA0>(tree);
}
