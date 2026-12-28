// @decomp-flags /d2ssa-sdsu-trees-
#include "tier1/utl_tree_free_values.h"

using namespace TreeValueCleanup;

using Tree_u16_24 = UtlTree::CUtlRBTree<u16, 24>;
using Node_u16_24 = UtlTree::RBNode<u16, 24>;

extern "C" Node_u16_24* TreeLinks_1403E7710(Tree_u16_24*, u16);
extern "C" void TreeClear_1403E6EE0(Tree_u16_24*);

// @decomp va=0x1403e6b60 symbol=TreeFreeValues_1403E6B60 status=matched name=sub_1403e6b60 subsys=rendering
extern "C" DECOMP_NOINLINE void TreeFreeValues_1403E6B60(u64 receiver)
{
    auto* tree = reinterpret_cast<Tree_u16_24*>(receiver);
    // Keep the receiver's home slot separate from the saved registers.
    _addcarry_u64(0, receiver, 0, &receiver);
    FreeValues<u16, 24, TreeLinks_1403E7710, TreeClear_1403E6EE0>(tree);
}

extern "C" Node_u16_24* TreeLinks_1403E7B80(Tree_u16_24*, u16);
extern "C" void TreeClear_1403E6FA0(Tree_u16_24*);

// @decomp va=0x1403e6d20 symbol=TreeFreeValues_1403E6D20 status=matched name=sub_1403e6d20 subsys=rendering
extern "C" DECOMP_NOINLINE void TreeFreeValues_1403E6D20(u64 receiver)
{
    auto* tree = reinterpret_cast<Tree_u16_24*>(receiver);
    // Keep the receiver's home slot separate from the saved registers.
    _addcarry_u64(0, receiver, 0, &receiver);
    FreeValues<u16, 24, TreeLinks_1403E7B80, TreeClear_1403E6FA0>(tree);
}
