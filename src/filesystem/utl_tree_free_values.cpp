// @decomp-flags /d2ssa-sdsu-trees-
#include "tier1/utl_tree_free_values.h"

using namespace TreeValueCleanup;
using Index = int;
using TreeType = UtlTree::CUtlRBTree<Index, 32>;
using Node = UtlTree::RBNode<Index, 32>;

extern "C" Node* TreeLinks_140363290(TreeType*, Index);
extern "C" void TreeClear_140362F10(TreeType*);

// @decomp va=0x140362af0 symbol=TreeFreeValues_140362AF0 status=matched name=sub_140362af0 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void TreeFreeValues_140362AF0(u64 receiver)
{
    auto* tree = reinterpret_cast<TreeType*>(receiver);
    // Keep the receiver's home slot separate from the saved registers.
    _addcarry_u64(0, receiver, 0, &receiver);
    FreeValues<int, 32, TreeLinks_140363290, TreeClear_140362F10>(tree);
}

extern "C" Node* TreeLinks_140363320(TreeType*, Index);
extern "C" void TreeClear_140362FA0(TreeType*);

// @decomp va=0x140362d00 symbol=TreeFreeValues_140362D00 status=matched name=sub_140362d00 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void TreeFreeValues_140362D00(u64 receiver)
{
    auto* tree = reinterpret_cast<TreeType*>(receiver);
    // Keep the receiver's home slot separate from the saved registers.
    _addcarry_u64(0, receiver, 0, &receiver);
    FreeValues<int, 32, TreeLinks_140363320, TreeClear_140362FA0>(tree);
}
