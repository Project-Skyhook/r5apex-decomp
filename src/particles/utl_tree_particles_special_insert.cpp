// @decomp-flags /d2ssaopt-local-copy-prop-
#include "tier1/utl_tree_short.h"

using namespace UtlTree;
using TreeType = CUtlRBTree<u8, 24>;
using Node = RBNode<u8, 24>;

extern "C" Node* TreeLinks_140F3F8A0(TreeType*, u8);
extern "C" void RotateLeft_140F41610(TreeType*, u8);
extern "C" void RotateRight_140F41750(TreeType*, u8);

// @decomp va=0x140f41890 symbol=Tree_InsertRebalance_140F41890 status=cleaned name=sub_140f41890 subsys=particles
extern "C" DECOMP_NOINLINE void Tree_InsertRebalance_140F41890(TreeType* tree, u8 index)
{
    InsertRebalanceShort<TreeType, Node, u8,
        TreeLinks_140F3F8A0, RotateLeft_140F41610, RotateRight_140F41750>(tree, index);
}
