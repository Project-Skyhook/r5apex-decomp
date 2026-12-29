#include "tier1/utl_tree_short.h"

// ---------------------------------------------------------------------------
// Source Engine client RB-tree helpers: short-index insert and rebalance routines.
// ---------------------------------------------------------------------------

using namespace UtlTree;

extern "C" RBNode<u16, 16>* TreeLinks_1406B6CA0(CUtlRBTree<u16, 16>*, u16);
extern "C" RBNode<u16, 24>* TreeLinks_1407B4060(CUtlRBTree<u16, 24>*, u16);
extern "C" RBNode<u16, 24>* TreeLinks_1407B6720(CUtlRBTree<u16, 24>*, u16);
extern "C" RBNode<u16, 24>* TreeLinks_1407B6AE0(CUtlRBTree<u16, 24>*, u16);
extern "C" RBNode<u16, 24>* TreeLinks_1407B7180(CUtlRBTree<u16, 24>*, u16);
extern "C" RBNode<u16, 32>* TreeLinks_1407B6C50(CUtlRBTree<u16, 32>*, u16);
extern "C" RBNode<u16, 64>* TreeLinks_140911CB0(CUtlRBTree<u16, 64>*, u16);
extern "C" RBNode<u16, 72>* TreeLinks_1406BAB90(CUtlRBTree<u16, 72>*, u16);
extern "C" void RotateLeft_1406BC0B0(CUtlRBTree<u16, 16>*, u16);
extern "C" void RotateLeft_1406BC570(CUtlRBTree<u16, 72>*, u16);
extern "C" void RotateLeft_1407B82E0(CUtlRBTree<u16, 24>*, u16);
extern "C" void RotateLeft_1407B87D0(CUtlRBTree<u16, 32>*, u16);
extern "C" void RotateLeft_1407B8CA0(CUtlRBTree<u16, 24>*, u16);
extern "C" void RotateLeft_1407B96E0(CUtlRBTree<u16, 24>*, u16);
extern "C" void RotateLeft_1407B9980(CUtlRBTree<u16, 24>*, u16);
extern "C" void RotateLeft_140911FB0(CUtlRBTree<u16, 64>*, u16);
extern "C" void RotateRight_1406BC1F0(CUtlRBTree<u16, 16>*, u16);
extern "C" void RotateRight_1406BC6C0(CUtlRBTree<u16, 72>*, u16);
extern "C" void RotateRight_1407B8430(CUtlRBTree<u16, 24>*, u16);
extern "C" void RotateRight_1407B8910(CUtlRBTree<u16, 32>*, u16);
extern "C" void RotateRight_1407B8DF0(CUtlRBTree<u16, 24>*, u16);
extern "C" void RotateRight_1407B9830(CUtlRBTree<u16, 24>*, u16);
extern "C" void RotateRight_1407B9AD0(CUtlRBTree<u16, 24>*, u16);
extern "C" void RotateRight_1409120F0(CUtlRBTree<u16, 64>*, u16);

// @decomp va=0x1406ba300 symbol=Tree_InsertRebalanceShort_1406BA300 status=cleaned name=Tree_InsertRebalanceShort_1406BA300 subsys=client_entities
extern "C" DECOMP_NOINLINE void Tree_InsertRebalanceShort_1406BA300(CUtlRBTree<u16, 16>* tree, u16 index)
{
    InsertRebalanceShort<CUtlRBTree<u16, 16>, RBNode<u16, 16>, u16,
        TreeLinks_1406B6CA0, RotateLeft_1406BC0B0, RotateRight_1406BC1F0>(tree, index);
}

// @decomp va=0x1406bc810 symbol=Tree_InsertRebalanceShort_1406BC810 status=cleaned name=Tree_InsertRebalanceShort_1406BC810 subsys=client_entities
extern "C" DECOMP_NOINLINE void Tree_InsertRebalanceShort_1406BC810(CUtlRBTree<u16, 72>* tree, u16 index)
{
    InsertRebalanceShort<CUtlRBTree<u16, 72>, RBNode<u16, 72>, u16,
        TreeLinks_1406BAB90, RotateLeft_1406BC570, RotateRight_1406BC6C0>(tree, index);
}

// @decomp va=0x1407b67d0 symbol=Tree_InsertRebalanceShort_1407B67D0 status=cleaned name=Tree_InsertRebalanceShort_1407B67D0 subsys=client_entities
extern "C" DECOMP_NOINLINE void Tree_InsertRebalanceShort_1407B67D0(CUtlRBTree<u16, 24>* tree, u16 index)
{
    InsertRebalanceShort<CUtlRBTree<u16, 24>, RBNode<u16, 24>, u16,
        TreeLinks_1407B4060, RotateLeft_1407B82E0, RotateRight_1407B8430>(tree, index);
}

// @decomp va=0x1407b8090 symbol=Tree_InsertRebalanceShort_1407B8090 status=cleaned name=Tree_InsertRebalanceShort_1407B8090 subsys=client_entities
extern "C" DECOMP_NOINLINE void Tree_InsertRebalanceShort_1407B8090(CUtlRBTree<u16, 24>* tree, u16 index)
{
    InsertRebalanceShort<CUtlRBTree<u16, 24>, RBNode<u16, 24>, u16,
        TreeLinks_1407B6720, RotateLeft_1407B96E0, RotateRight_1407B9830>(tree, index);
}

// @decomp va=0x1407b8580 symbol=Tree_InsertRebalanceShort_1407B8580 status=cleaned name=Tree_InsertRebalanceShort_1407B8580 subsys=client_entities
extern "C" DECOMP_NOINLINE void Tree_InsertRebalanceShort_1407B8580(CUtlRBTree<u16, 24>* tree, u16 index)
{
    InsertRebalanceShort<CUtlRBTree<u16, 24>, RBNode<u16, 24>, u16,
        TreeLinks_1407B6AE0, RotateLeft_1407B9980, RotateRight_1407B9AD0>(tree, index);
}

// @decomp va=0x1407b8a50 symbol=Tree_InsertRebalanceShort_1407B8A50 status=cleaned name=Tree_InsertRebalanceShort_1407B8A50 subsys=client_entities
extern "C" DECOMP_NOINLINE void Tree_InsertRebalanceShort_1407B8A50(CUtlRBTree<u16, 32>* tree, u16 index)
{
    InsertRebalanceShort<CUtlRBTree<u16, 32>, RBNode<u16, 32>, u16,
        TreeLinks_1407B6C50, RotateLeft_1407B87D0, RotateRight_1407B8910>(tree, index);
}

// @decomp va=0x1407b8f40 symbol=Tree_InsertRebalanceShort_1407B8F40 status=cleaned name=Tree_InsertRebalanceShort_1407B8F40 subsys=client_entities
extern "C" DECOMP_NOINLINE void Tree_InsertRebalanceShort_1407B8F40(CUtlRBTree<u16, 24>* tree, u16 index)
{
    InsertRebalanceShort<CUtlRBTree<u16, 24>, RBNode<u16, 24>, u16,
        TreeLinks_1407B7180, RotateLeft_1407B8CA0, RotateRight_1407B8DF0>(tree, index);
}

// @decomp va=0x140911d60 symbol=Tree_InsertRebalanceShort_140911D60 status=cleaned name=Tree_InsertRebalanceShort_140911D60 subsys=client_entities
extern "C" DECOMP_NOINLINE void Tree_InsertRebalanceShort_140911D60(CUtlRBTree<u16, 64>* tree, u16 index)
{
    InsertRebalanceShort<CUtlRBTree<u16, 64>, RBNode<u16, 64>, u16,
        TreeLinks_140911CB0, RotateLeft_140911FB0, RotateRight_1409120F0>(tree, index);
}
