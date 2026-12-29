// VPhysics short-index CUtlRBTree insertion and rebalance helpers
#include "tier1/utl_tree_short.h"

using namespace UtlTree;

extern "C" RBNode<u16, 16>* TreeLinks_14059DFF0(CUtlRBTree<u16, 16>*, u16);
extern "C" RBNode<u16, 20>* TreeLinks_14054C540(CUtlRBTree<u16, 20>*, u16);
extern "C" void RotateLeft_14054C840(CUtlRBTree<u16, 20>*, u16);
extern "C" void RotateLeft_14059E2E0(CUtlRBTree<u16, 16>*, u16);
extern "C" void RotateRight_14054C990(CUtlRBTree<u16, 20>*, u16);
extern "C" void RotateRight_14059E420(CUtlRBTree<u16, 16>*, u16);

// @decomp va=0x14054c5f0 symbol=Tree_InsertRebalanceShort_14054C5F0 status=cleaned name=Tree_InsertRebalanceShort subsys=physics
extern "C" DECOMP_NOINLINE void Tree_InsertRebalanceShort_14054C5F0(CUtlRBTree<u16, 20>* tree, u16 index)
{
    InsertRebalanceShort<CUtlRBTree<u16, 20>, RBNode<u16, 20>, u16,
        TreeLinks_14054C540, RotateLeft_14054C840, RotateRight_14054C990>(tree, index);
}

// @decomp va=0x14059e0a0 symbol=Tree_InsertRebalanceShort_14059E0A0 status=cleaned name=Tree_InsertRebalanceShort_2 subsys=physics
extern "C" DECOMP_NOINLINE void Tree_InsertRebalanceShort_14059E0A0(CUtlRBTree<u16, 16>* tree, u16 index)
{
    InsertRebalanceShort<CUtlRBTree<u16, 16>, RBNode<u16, 16>, u16,
        TreeLinks_14059DFF0, RotateLeft_14059E2E0, RotateRight_14059E420>(tree, index);
}
