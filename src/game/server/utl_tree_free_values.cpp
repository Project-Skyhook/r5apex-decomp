// Server balanced tree value deallocation helper.
#include "tier1/utl_tree_free_values.h"

using namespace TreeValueCleanup;

using Tree_u16_24 = UtlTree::CUtlRBTree<u16, 24>;
using Node_u16_24 = UtlTree::RBNode<u16, 24>;

extern "C" Node_u16_24* TreeLinks_140E7FE60(Tree_u16_24*, u16);
extern "C" void TreeClear_140E7FDA0(Tree_u16_24*);

// @decomp va=0x140e7e960 symbol=TreeFreeValues_140E7E960 status=cleaned name=TreeFreeValues subsys=server_and_world
extern "C" DECOMP_NOINLINE void TreeFreeValues_140E7E960(Tree_u16_24* tree)
{
    FreeValues<u16, 24, TreeLinks_140E7FE60, TreeClear_140E7FDA0>(tree);
}
