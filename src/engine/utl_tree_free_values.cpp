// @decomp-flags /d2ssa-sdsu-trees-
#include "tier1/utl_tree_free_values.h"

using namespace TreeValueCleanup;
using Index = int;
using TreeType = UtlTree::CUtlRBTree<Index, 32>;
using Node = UtlTree::RBNode<Index, 32>;

extern "C" Node* TreeLinks_140226540(TreeType*, Index);
extern "C" void TreeClear_1402264B0(TreeType*);

// @decomp va=0x140224560 symbol=TreeFreeValues_140224560 status=matched name=sub_140224560 subsys=engine_core
extern "C" DECOMP_NOINLINE void TreeFreeValues_140224560(u64 receiver)
{
    auto* tree = reinterpret_cast<TreeType*>(receiver);
    // Keep the receiver's home slot separate from the saved registers.
    _addcarry_u64(0, receiver, 0, &receiver);
    FreeValues<int, 32, TreeLinks_140226540, TreeClear_1402264B0>(tree);
}


using Tree_u16_24 = UtlTree::CUtlRBTree<u16, 24>;
using Node_u16_24 = UtlTree::RBNode<u16, 24>;

extern "C" Node_u16_24* TreeLinks_1401EA0E0(Tree_u16_24*, u16);
extern "C" void TreeClear_1401E9D70(Tree_u16_24*);

// @decomp va=0x1401e99f0 symbol=TreeFreeValues_1401E99F0 status=matched name=sub_1401e99f0 subsys=engine_core
extern "C" DECOMP_NOINLINE void TreeFreeValues_1401E99F0(u64 receiver)
{
    auto* tree = reinterpret_cast<Tree_u16_24*>(receiver);
    // Keep the receiver's home slot separate from the saved registers.
    _addcarry_u64(0, receiver, 0, &receiver);
    FreeValues<u16, 24, TreeLinks_1401EA0E0, TreeClear_1401E9D70>(tree);
}

using Tree_s16_24 = UtlTree::CUtlRBTree<s16, 24>;
using Node_s16_24 = UtlTree::RBNode<s16, 24>;

extern "C" Node_s16_24* TreeLinks_1401EEC70(Tree_s16_24*, s16);
extern "C" void TreeClear_1401EF120(Tree_s16_24*);

// @decomp va=0x1401eed10 symbol=TreeFreeValues_1401EED10 status=matched name=sub_1401eed10 subsys=engine_core
extern "C" DECOMP_NOINLINE void TreeFreeValues_1401EED10(u64 receiver)
{
    auto* tree = reinterpret_cast<Tree_s16_24*>(receiver);
    // Keep the receiver's home slot separate from the saved registers.
    _addcarry_u64(0, receiver, 0, &receiver);
    FreeValues<s16, 24, TreeLinks_1401EEC70, TreeClear_1401EF120>(tree);
}
