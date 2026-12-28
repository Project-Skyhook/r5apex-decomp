#include "tier1/utl_tree_short.h"

using namespace UtlTree;

extern "C" RBNode<u16, 24>* TreeLinks_1403E7710(CUtlRBTree<u16, 24>*, u16);
extern "C" RBNode<u16, 24>* TreeLinks_1403E7B80(CUtlRBTree<u16, 24>*, u16);
extern "C" void RotateLeft_1403E7FF0(CUtlRBTree<u16, 24>*, u16);
extern "C" void RotateLeft_1403E84E0(CUtlRBTree<u16, 24>*, u16);
extern "C" void RotateRight_1403E8140(CUtlRBTree<u16, 24>*, u16);
extern "C" void RotateRight_1403E8630(CUtlRBTree<u16, 24>*, u16);

// @decomp va=0x1403e8290 symbol=Tree_InsertRebalanceShort_1403E8290 status=matched name=sub_1403e8290 subsys=rendering
extern "C" DECOMP_NOINLINE void Tree_InsertRebalanceShort_1403E8290(CUtlRBTree<u16, 24>* tree, u16 index)
{
    InsertRebalanceShort<CUtlRBTree<u16, 24>, RBNode<u16, 24>, u16,
        TreeLinks_1403E7710, RotateLeft_1403E7FF0, RotateRight_1403E8140>(tree, index);
}

// @decomp va=0x1403e8780 symbol=Tree_InsertRebalanceShort_1403E8780 status=matched name=sub_1403e8780 subsys=rendering
extern "C" DECOMP_NOINLINE void Tree_InsertRebalanceShort_1403E8780(CUtlRBTree<u16, 24>* tree, u16 index)
{
    InsertRebalanceShort<CUtlRBTree<u16, 24>, RBNode<u16, 24>, u16,
        TreeLinks_1403E7B80, RotateLeft_1403E84E0, RotateRight_1403E8630>(tree, index);
}
