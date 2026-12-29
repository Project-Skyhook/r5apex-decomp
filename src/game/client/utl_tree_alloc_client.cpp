#include "tier1/utl_tree_alloc.h"

// ---------------------------------------------------------------------------
// Source Engine client RB-tree helpers: node unlink routines.
// ---------------------------------------------------------------------------

using namespace UtlTree;

extern "C" RBNode<u16, 24>* TreeLinks_14070EDA0(CUtlRBTree<u16, 24>*, u16);
extern "C" RBNode<u16, 24>* TreeLinks_1407B7180(CUtlRBTree<u16, 24>*, u16);
extern "C" RBNode<u16, 72>* TreeLinks_1406BAB90(CUtlRBTree<u16, 72>*, u16);
extern "C" void Tree_RemoveRebalance_1406BAC40(CUtlRBTree<u16, 72>*, u16);
extern "C" void Tree_RemoveRebalance_14070EE50(CUtlRBTree<u16, 24>*, u16);
extern "C" void Tree_RemoveRebalance_1407B7230(CUtlRBTree<u16, 24>*, u16);

// @decomp va=0x1406b7190 symbol=Tree_Unlink_1406B7190 status=cleaned name=Tree_Unlink_1406B7190 subsys=client_entities
extern "C" DECOMP_NOINLINE void Tree_Unlink_1406B7190(CUtlRBTree<u16, 72>* tree, u16 index)
{
    UnlinkNode<CUtlRBTree<u16, 72>, RBNode<u16, 72>, u16,
        TreeLinks_1406BAB90, Tree_RemoveRebalance_1406BAC40>(tree, index);
}

// @decomp va=0x14070d200 symbol=Tree_Unlink_14070D200 status=cleaned name=Tree_Unlink_14070D200 subsys=client_entities
extern "C" DECOMP_NOINLINE void Tree_Unlink_14070D200(CUtlRBTree<u16, 24>* tree, u16 index)
{
    UnlinkNode<CUtlRBTree<u16, 24>, RBNode<u16, 24>, u16,
        TreeLinks_14070EDA0, Tree_RemoveRebalance_14070EE50>(tree, index);
}

// @decomp va=0x1407b4a50 symbol=Tree_Unlink_1407B4A50 status=cleaned name=Tree_Unlink_1407B4A50 subsys=client_entities
extern "C" DECOMP_NOINLINE void Tree_Unlink_1407B4A50(CUtlRBTree<u16, 24>* tree, u16 index)
{
    UnlinkNode<CUtlRBTree<u16, 24>, RBNode<u16, 24>, u16,
        TreeLinks_1407B7180, Tree_RemoveRebalance_1407B7230>(tree, index);
}
