// Source Engine: CUtlRBTree value-cleanup and tree-clear instantiations for int/u16/s16 node layouts.

#include "tier1/utl_tree_free_values.h"

using namespace TreeValueCleanup;
using Index = int;
using TreeType = UtlTree::CUtlRBTree<Index, 32>;
using Node = UtlTree::RBNode<Index, 32>;

extern "C" Node* TreeLinks_140226540(TreeType*, Index);
extern "C" void TreeClear_1402264B0(TreeType*);

// @decomp va=0x140224560 symbol=TreeFreeValues_140224560 status=cleaned name=TreeFreeValues_140224560 subsys=engine_core
extern "C" DECOMP_NOINLINE void TreeFreeValues_140224560(TreeType* tree)
{
    FreeValues<int, 32, TreeLinks_140226540, TreeClear_1402264B0>(tree);
}


using Tree_u16_24 = UtlTree::CUtlRBTree<u16, 24>;
using Node_u16_24 = UtlTree::RBNode<u16, 24>;

extern "C" Node_u16_24* TreeLinks_1401EA0E0(Tree_u16_24*, u16);
extern "C" void TreeClear_1401E9D70(Tree_u16_24*);

// @decomp va=0x1401e99f0 symbol=TreeFreeValues_1401E99F0 status=cleaned name=TreeFreeValues_1401E99F0 subsys=engine_core
extern "C" DECOMP_NOINLINE void TreeFreeValues_1401E99F0(Tree_u16_24* tree)
{
    FreeValues<u16, 24, TreeLinks_1401EA0E0, TreeClear_1401E9D70>(tree);
}

using Tree_s16_24 = UtlTree::CUtlRBTree<s16, 24>;
using Node_s16_24 = UtlTree::RBNode<s16, 24>;

extern "C" Node_s16_24* TreeLinks_1401EEC70(Tree_s16_24*, s16);
extern "C" void TreeClear_1401EF120(Tree_s16_24*);

// @decomp va=0x1401eed10 symbol=TreeFreeValues_1401EED10 status=cleaned name=TreeFreeValues_1401EED10 subsys=engine_core
extern "C" DECOMP_NOINLINE void TreeFreeValues_1401EED10(Tree_s16_24* tree)
{
    FreeValues<s16, 24, TreeLinks_1401EEC70, TreeClear_1401EF120>(tree);
}
