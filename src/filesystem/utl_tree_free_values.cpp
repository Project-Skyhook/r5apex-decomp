// Source Engine filesystem: releases value payloads stored in red-black tree nodes.
#include "tier1/utl_tree_free_values.h"

using namespace TreeValueCleanup;
using Index = int;
using TreeType = UtlTree::CUtlRBTree<Index, 32>;
using Node = UtlTree::RBNode<Index, 32>;

extern "C" Node* TreeLinks_140363290(TreeType*, Index);
extern "C" void TreeClear_140362F10(TreeType*);

// @decomp va=0x140362af0 symbol=TreeFreeValues_140362AF0 status=cleaned name=TreeFreeValues subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void TreeFreeValues_140362AF0(TreeType* tree)
{
    FreeValues<int, 32, TreeLinks_140363290, TreeClear_140362F10>(tree);
}

extern "C" Node* TreeLinks_140363320(TreeType*, Index);
extern "C" void TreeClear_140362FA0(TreeType*);

// @decomp va=0x140362d00 symbol=TreeFreeValues_140362D00 status=cleaned name=TreeFreeValues subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void TreeFreeValues_140362D00(TreeType* tree)
{
    FreeValues<int, 32, TreeLinks_140363320, TreeClear_140362FA0>(tree);
}
