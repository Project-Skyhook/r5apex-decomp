// Material system CUtlRBTree value cleanup and deallocation helpers
#include "tier1/utl_tree_free_values.h"

using namespace TreeValueCleanup;

using Tree_u16_24 = UtlTree::CUtlRBTree<u16, 24>;
using Node_u16_24 = UtlTree::RBNode<u16, 24>;

extern "C" Node_u16_24* TreeLinks_1403E7710(Tree_u16_24*, u16);
extern "C" void TreeClear_1403E6EE0(Tree_u16_24*);

// @decomp va=0x1403e6b60 symbol=TreeFreeValues_1403E6B60 status=cleaned name=TreeFreeValues subsys=rendering
extern "C" DECOMP_NOINLINE void TreeFreeValues_1403E6B60(Tree_u16_24* tree)
{
    FreeValues<u16, 24, TreeLinks_1403E7710, TreeClear_1403E6EE0>(tree);
}

extern "C" Node_u16_24* TreeLinks_1403E7B80(Tree_u16_24*, u16);
extern "C" void TreeClear_1403E6FA0(Tree_u16_24*);

// @decomp va=0x1403e6d20 symbol=TreeFreeValues_1403E6D20 status=cleaned name=TreeFreeValues_2 subsys=rendering
extern "C" DECOMP_NOINLINE void TreeFreeValues_1403E6D20(Tree_u16_24* tree)
{
    FreeValues<u16, 24, TreeLinks_1403E7B80, TreeClear_1403E6FA0>(tree);
}
