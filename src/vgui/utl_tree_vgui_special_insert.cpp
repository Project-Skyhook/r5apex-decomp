// @decomp-flags /d2ssaopt-local-copy-prop-
#include "tier1/utl_tree_ops.h"

using namespace UtlTree;
using TreeType = CUtlRBTree<u32, 24>;
using Node = RBNode<u32, 24>;

extern "C" Node* TreeLinks_14048AC60(TreeType*, u32);
extern "C" void RotateLeft_14048B3A0(TreeType*, u32);
extern "C" void RotateRight_14048B4C0(TreeType*, u32);

// @decomp va=0x14048af20 symbol=Tree_InsertRebalance_14048AF20 status=cleaned name=sub_14048af20 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Tree_InsertRebalance_14048AF20(TreeType* tree, u32 index)
{
    InsertRebalance<TreeType, Node, u32,
        TreeLinks_14048AC60, RotateLeft_14048B3A0, RotateRight_14048B4C0>(tree, index);
}
