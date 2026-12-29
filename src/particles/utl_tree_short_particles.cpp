// CUtlRBTree<u16, ...> short-indexed insert rebalance wrapper for particle containers
#include "tier1/utl_tree_short.h"

using namespace UtlTree;

extern "C" RBNode<u16, 12>* TreeLinks_140F40760(CUtlRBTree<u16, 12>*, u16);
extern "C" void RotateLeft_140F42DC0(CUtlRBTree<u16, 12>*, u16);
extern "C" void RotateRight_140F42F10(CUtlRBTree<u16, 12>*, u16);

// @decomp va=0x140f42170 symbol=Tree_InsertRebalanceShort_140F42170 status=cleaned name=Tree_InsertRebalanceShort_140F42170 subsys=particles
extern "C" DECOMP_NOINLINE void Tree_InsertRebalanceShort_140F42170(CUtlRBTree<u16, 12>* tree, u16 index)
{
    InsertRebalanceShort<CUtlRBTree<u16, 12>, RBNode<u16, 12>, u16,
        TreeLinks_140F40760, RotateLeft_140F42DC0, RotateRight_140F42F10>(tree, index);
}
