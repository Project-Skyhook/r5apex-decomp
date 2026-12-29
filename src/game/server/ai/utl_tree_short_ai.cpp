// Server AI short-key balanced tree insert and rebalance helper.
#include "tier1/utl_tree_short.h"

using namespace UtlTree;

extern "C" RBNode<u16, 24>* TreeLinks_140E7FE60(CUtlRBTree<u16, 24>*, u16);
extern "C" void RotateLeft_140E80BA0(CUtlRBTree<u16, 24>*, u16);
extern "C" void RotateRight_140E80CF0(CUtlRBTree<u16, 24>*, u16);

// @decomp va=0x140e80650 symbol=Tree_InsertRebalanceShort_140E80650 status=cleaned name=Tree_InsertRebalanceShort subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void Tree_InsertRebalanceShort_140E80650(CUtlRBTree<u16, 24>* tree, u16 index)
{
    InsertRebalanceShort<CUtlRBTree<u16, 24>, RBNode<u16, 24>, u16,
        TreeLinks_140E7FE60, RotateLeft_140E80BA0, RotateRight_140E80CF0>(tree, index);
}
