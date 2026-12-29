// Source Engine: Unlinks a node from a shared red-black tree by index.
#include "tier1/utl_tree_unlink_offset.h"

using namespace UtlTree;
using TreeType = CUtlRBTree<u16, 48>;
using Node = RBNode<u16, 48>;

extern "C" Node* TreeLinks_140A25410(TreeType*, u16);
extern "C" void Tree_RemoveRebalance_140A254C0(TreeType*, u16);

// @decomp va=0x140a24f60 symbol=Tree_Unlink_140A24F60 status=cleaned name=Tree_Unlink subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Tree_Unlink_140A24F60(TreeType* tree, u16 index)
{
    UnlinkByOffset<TreeType, Node, u16, TreeLinks_140A25410, Tree_RemoveRebalance_140A254C0>(tree, index);
}
