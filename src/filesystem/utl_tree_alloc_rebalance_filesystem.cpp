// Source Engine filesystem: red-black tree removal rebalancing helper.
#include "tier1/utl_tree_alloc_rebalance.h"

using namespace UtlTree;

extern "C" RBNode<int, 64>* TreeLinks_140392C90(CUtlRBTree<int, 64>*, int);
extern "C" void RotateLeft_140393840(CUtlRBTree<int, 64>*, int);
extern "C" void RotateRight_140393960(CUtlRBTree<int, 64>*, int);

// @decomp va=0x140393400 symbol=Tree_RemoveRebalance_140393400 status=cleaned name=Tree_RemoveRebalance subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void Tree_RemoveRebalance_140393400(CUtlRBTree<int, 64>* tree, int index)
{
    RemoveRebalance<CUtlRBTree<int, 64>, RBNode<int, 64>, int,
        TreeLinks_140392C90, RotateLeft_140393840, RotateRight_140393960>(tree, index);
}
