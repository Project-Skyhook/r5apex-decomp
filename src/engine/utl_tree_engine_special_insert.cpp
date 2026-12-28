// @decomp-flags /d2ssaopt-local-copy-prop-
#include "tier1/utl_tree_ops.h"

using namespace UtlTree;
using TreeType = CUtlRBTree<int, 48>;
using Node = RBNode<int, 48>;

extern "C" Node* TreeLinks_14026B570(TreeType*, int);
extern "C" void RotateLeft_14026F300(TreeType*, int);
extern "C" void RotateRight_14026F430(TreeType*, int);

// @decomp va=0x14026e3a0 symbol=Tree_InsertRebalance_14026E3A0 status=cleaned name=sub_14026e3a0 subsys=engine_core
extern "C" DECOMP_NOINLINE void Tree_InsertRebalance_14026E3A0(TreeType* tree, int index)
{
    InsertRebalance<TreeType, Node, int,
        TreeLinks_14026B570, RotateLeft_14026F300, RotateRight_14026F430>(tree, index);
}
