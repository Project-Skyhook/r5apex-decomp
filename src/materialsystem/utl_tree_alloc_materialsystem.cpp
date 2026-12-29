// Material system CUtlRBTree node unlink helpers
#include "tier1/utl_tree_alloc.h"

using namespace UtlTree;

extern "C" RBNode<u16, 24>* TreeLinks_1403E7710(CUtlRBTree<u16, 24>*, u16);
extern "C" RBNode<u16, 24>* TreeLinks_1403E7B80(CUtlRBTree<u16, 24>*, u16);
extern "C" void Tree_RemoveRebalance_1403E77C0(CUtlRBTree<u16, 24>*, u16);
extern "C" void Tree_RemoveRebalance_1403E7C30(CUtlRBTree<u16, 24>*, u16);

// @decomp va=0x1403e7140 symbol=Tree_Unlink_1403E7140 status=cleaned name=Tree_Unlink subsys=rendering
extern "C" DECOMP_NOINLINE void Tree_Unlink_1403E7140(CUtlRBTree<u16, 24>* tree, u16 index)
{
    UnlinkNode<CUtlRBTree<u16, 24>, RBNode<u16, 24>, u16,
        TreeLinks_1403E7710, Tree_RemoveRebalance_1403E77C0>(tree, index);
}

// @decomp va=0x1403e7460 symbol=Tree_Unlink_1403E7460 status=cleaned name=Tree_Unlink_2 subsys=rendering
extern "C" DECOMP_NOINLINE void Tree_Unlink_1403E7460(CUtlRBTree<u16, 24>* tree, u16 index)
{
    UnlinkNode<CUtlRBTree<u16, 24>, RBNode<u16, 24>, u16,
        TreeLinks_1403E7B80, Tree_RemoveRebalance_1403E7C30>(tree, index);
}
