// Source Engine networksystem: unlinks and frees nodes in allocator-backed red-black trees.
#include "tier1/utl_tree_alloc.h"

using namespace UtlTree;

extern "C" RBNode<u16, 72>* TreeLinks_1402CE560(CUtlRBTree<u16, 72>*, u16);
extern "C" void Tree_RemoveRebalance_1402CE610(CUtlRBTree<u16, 72>*, u16);

// @decomp va=0x1402cdd90 symbol=Tree_Unlink_1402CDD90 status=cleaned name=Tree_Unlink subsys=network
extern "C" DECOMP_NOINLINE void Tree_Unlink_1402CDD90(CUtlRBTree<u16, 72>* tree, u16 index)
{
    UnlinkNode<CUtlRBTree<u16, 72>, RBNode<u16, 72>, u16,
        TreeLinks_1402CE560, Tree_RemoveRebalance_1402CE610>(tree, index);
}
