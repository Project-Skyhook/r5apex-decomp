// Source Engine: CUtlRBTree<u16, 24>::Unlink node unlinking helper with rebalance dispatch.

#include "tier1/utl_tree_alloc.h"

using namespace UtlTree;

extern "C" RBNode<u16, 24>* TreeLinks_1401EA0E0(CUtlRBTree<u16, 24>*, u16);
extern "C" void Tree_RemoveRebalance_1401EA190(CUtlRBTree<u16, 24>*, u16);

// @decomp va=0x1401e9e30 symbol=Tree_Unlink_1401E9E30 status=cleaned name=Tree_Unlink_1401E9E30 subsys=engine_core
extern "C" DECOMP_NOINLINE void Tree_Unlink_1401E9E30(CUtlRBTree<u16, 24>* tree, u16 index)
{
    UnlinkNode<CUtlRBTree<u16, 24>, RBNode<u16, 24>, u16,
        TreeLinks_1401EA0E0, Tree_RemoveRebalance_1401EA190>(tree, index);
}
