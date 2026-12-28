// @decomp-flags /d2ssa-sdsu-trees-
#include "tier1/utl_tree_free_values.h"

using namespace TreeValueCleanup;
using Index = int;
using TreeType = UtlTree::CUtlRBTree<Index, 32>;
using Node = UtlTree::RBNode<Index, 32>;

extern "C" Node* TreeLinks_140A6D860(TreeType*, Index);
extern "C" void TreeClear_140A6D760(TreeType*);

// @decomp va=0x140a6d5c0 symbol=TreeFreeValues_140A6D5C0 status=matched name=sub_140a6d5c0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void TreeFreeValues_140A6D5C0(u64 receiver)
{
    auto* tree = reinterpret_cast<TreeType*>(receiver);
    // Keep the receiver's home slot separate from the saved registers.
    _addcarry_u64(0, receiver, 0, &receiver);
    FreeValues<int, 32, TreeLinks_140A6D860, TreeClear_140A6D760>(tree);
}
