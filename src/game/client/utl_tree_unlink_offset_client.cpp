// @decomp-flags /d2ssaopt-local-copy-prop-
#include "tier1/utl_tree_unlink_offset.h"

using namespace UtlTree;
using TreeType = CUtlRBTree<u16, 16>;
using Node = RBNode<u16, 16>;

extern "C" Node* TreeLinks_140481D30(TreeType*, u16);
extern "C" void Tree_RemoveRebalance_14084A8D0(TreeType*, u16);

// @decomp va=0x14084a4a0 symbol=Tree_Unlink_14084A4A0 status=matched name=sub_14084a4a0 subsys=client_entities
extern "C" DECOMP_NOINLINE void Tree_Unlink_14084A4A0(TreeType* tree, u16 index)
{
    UnlinkByOffset<TreeType, Node, u16, TreeLinks_140481D30, Tree_RemoveRebalance_14084A8D0>(tree, index);
}
