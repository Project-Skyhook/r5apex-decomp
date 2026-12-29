// CUtlRBTree node value destruction helpers for VGUI containers
#include "tier1/utl_tree_free_values.h"

using namespace TreeValueCleanup;
using Index = int;
using TreeType = UtlTree::CUtlRBTree<Index, 32>;
using Node = UtlTree::RBNode<Index, 32>;

extern "C" Node* TreeLinks_14048AA40(TreeType*, Index);
extern "C" void TreeClear_14048A9B0(TreeType*);

// @decomp va=0x14048a7a0 symbol=TreeFreeValues_14048A7A0 status=cleaned name=TreeFreeValues_14048A7A0 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void TreeFreeValues_14048A7A0(TreeType* tree)
{
    FreeValues<int, 32, TreeLinks_14048AA40, TreeClear_14048A9B0>(tree);
}

extern "C" Node* TreeLinks_1404D5400(TreeType*, Index);
extern "C" void TreeClear_1404D4DE0(TreeType*);

// @decomp va=0x1404d4b80 symbol=TreeFreeValues_1404D4B80 status=cleaned name=TreeFreeValues_1404D4B80 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void TreeFreeValues_1404D4B80(TreeType* tree)
{
    FreeValues<int, 32, TreeLinks_1404D5400, TreeClear_1404D4DE0>(tree);
}


using Tree_u16_24 = UtlTree::CUtlRBTree<u16, 24>;
using Node_u16_24 = UtlTree::RBNode<u16, 24>;

extern "C" Node_u16_24* TreeLinks_14052F460(Tree_u16_24*, u16);
extern "C" void TreeClear_14052DB10(Tree_u16_24*);

// @decomp va=0x14052cf00 symbol=TreeFreeValues_14052CF00 status=cleaned name=TreeFreeValues_14052CF00 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void TreeFreeValues_14052CF00(Tree_u16_24* tree)
{
    FreeValues<u16, 24, TreeLinks_14052F460, TreeClear_14052DB10>(tree);
}
