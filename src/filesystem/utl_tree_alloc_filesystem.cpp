// @decomp-flags /d2ssaopt-local-copy-prop-
#include "tier1/utl_tree_alloc.h"

using namespace UtlTree;

extern "C" RBNode<u16, 24>* TreeLinks_1403B2D20(CUtlRBTree<u16, 24>*, u16);
extern "C" void Tree_RemoveRebalance_1403B2DD0(CUtlRBTree<u16, 24>*, u16);

// @decomp va=0x1403b28a0 symbol=Tree_Unlink_1403B28A0 status=matched name=sub_1403b28a0 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void Tree_Unlink_1403B28A0(CUtlRBTree<u16, 24>* tree, u16 index)
{
    UnlinkNode<CUtlRBTree<u16, 24>, RBNode<u16, 24>, u16,
        TreeLinks_1403B2D20, Tree_RemoveRebalance_1403B2DD0>(tree, index);
}
