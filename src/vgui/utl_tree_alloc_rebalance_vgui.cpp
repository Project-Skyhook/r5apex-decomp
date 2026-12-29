// CUtlRBTree remove-rebalance wrappers for VGUI containers
#include "tier1/utl_tree_alloc_rebalance.h"

using namespace UtlTree;

extern "C" RBNode<int, 24>* TreeLinks_14052E620(CUtlRBTree<int, 24>*, int);
extern "C" RBNode<int, 32>* TreeLinks_1404B6910(CUtlRBTree<int, 32>*, int);
extern "C" void RotateLeft_1404B7230(CUtlRBTree<int, 32>*, int);
extern "C" void RotateLeft_14052F9A0(CUtlRBTree<int, 24>*, int);
extern "C" void RotateRight_1404B7350(CUtlRBTree<int, 32>*, int);
extern "C" void RotateRight_14052FAC0(CUtlRBTree<int, 24>*, int);

// @decomp va=0x14052e6b0 symbol=Tree_RemoveRebalance_14052E6B0 status=cleaned name=Tree_RemoveRebalance_14052E6B0 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Tree_RemoveRebalance_14052E6B0(CUtlRBTree<int, 24>* tree, int index)
{
    RemoveRebalance<CUtlRBTree<int, 24>, RBNode<int, 24>, int,
        TreeLinks_14052E620, RotateLeft_14052F9A0, RotateRight_14052FAC0>(tree, index);
}

// @decomp va=0x1404b69a0 symbol=Tree_RemoveRebalance_1404B69A0 status=cleaned name=Tree_RemoveRebalance_1404B69A0 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Tree_RemoveRebalance_1404B69A0(CUtlRBTree<int, 32>* tree, int index)
{
    RemoveRebalance<CUtlRBTree<int, 32>, RBNode<int, 32>, int,
        TreeLinks_1404B6910, RotateLeft_1404B7230, RotateRight_1404B7350>(tree, index);
}
