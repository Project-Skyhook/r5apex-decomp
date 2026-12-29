// Source Engine: CUtlRBTree<T, int> insertion rebalance and in-order successor helpers.

#include "tier1/utl_tree_ops.h"

using namespace UtlTree;

extern "C" RBNode<int, 24>* TreeLinks_1401F8A50(CUtlRBTree<int, 24>*, int);
extern "C" RBNode<int, 24>* TreeLinks_140224770(CUtlRBTree<int, 24>*, int);
extern "C" RBNode<int, 32>* TreeLinks_140226540(CUtlRBTree<int, 32>*, int);
extern "C" RBNode<int, 48>* TreeLinks_14026B570(CUtlRBTree<int, 48>*, int);
extern "C" void RotateLeft_1401F8D20(CUtlRBTree<int, 24>*, int);
extern "C" void RotateLeft_1402280A0(CUtlRBTree<int, 24>*, int);
extern "C" void RotateLeft_140228C40(CUtlRBTree<int, 32>*, int);
extern "C" void RotateRight_1401F8E40(CUtlRBTree<int, 24>*, int);
extern "C" void RotateRight_1402281C0(CUtlRBTree<int, 24>*, int);
extern "C" void RotateRight_140228D60(CUtlRBTree<int, 32>*, int);

// @decomp va=0x1401f8ae0 symbol=UtlTree_InsertRebalance_1401F8AE0 status=cleaned name=UtlTree_InsertRebalance_1401F8AE0 subsys=engine_core
extern "C" DECOMP_NOINLINE void UtlTree_InsertRebalance_1401F8AE0(CUtlRBTree<int, 24>* tree, int index)
{
    InsertRebalance<CUtlRBTree<int, 24>, RBNode<int, 24>, int,
        TreeLinks_1401F8A50, RotateLeft_1401F8D20, RotateRight_1401F8E40>(tree, index);
}

// @decomp va=0x1402265d0 symbol=UtlTree_InsertRebalance_1402265D0 status=cleaned name=UtlTree_InsertRebalance_1402265D0 subsys=engine_core
extern "C" DECOMP_NOINLINE void UtlTree_InsertRebalance_1402265D0(CUtlRBTree<int, 24>* tree, int index)
{
    InsertRebalance<CUtlRBTree<int, 24>, RBNode<int, 24>, int,
        TreeLinks_140224770, RotateLeft_1402280A0, RotateRight_1402281C0>(tree, index);
}

// @decomp va=0x140227e80 symbol=UtlTree_InsertRebalance_140227E80 status=cleaned name=UtlTree_InsertRebalance_140227E80 subsys=engine_core
extern "C" DECOMP_NOINLINE void UtlTree_InsertRebalance_140227E80(CUtlRBTree<int, 32>* tree, int index)
{
    InsertRebalance<CUtlRBTree<int, 32>, RBNode<int, 32>, int,
        TreeLinks_140226540, RotateLeft_140228C40, RotateRight_140228D60>(tree, index);
}

// @decomp va=0x140269a30 symbol=UtlTree_NextInorder_140269A30 status=cleaned name=UtlTree_NextInorder_140269A30 subsys=engine_core
extern "C" DECOMP_NOINLINE int UtlTree_NextInorder_140269A30(CUtlRBTree<int, 48>* tree, int index)
{
    return NextInorder<CUtlRBTree<int, 48>, RBNode<int, 48>, TreeLinks_14026B570>(tree, index);
}

extern "C" RBNode<int, 40>* TreeLinks_1402A0E70(CUtlRBTree<int, 40>*, int);
extern "C" void RotateLeft_1402A14E0(CUtlRBTree<int, 40>*, int);
extern "C" void RotateRight_1402A1600(CUtlRBTree<int, 40>*, int);

// @decomp va=0x1402a12a0 symbol=UtlTree_InsertRebalance_1402A12A0 status=cleaned name=UtlTree_InsertRebalance_1402A12A0 subsys=engine_core
extern "C" DECOMP_NOINLINE void UtlTree_InsertRebalance_1402A12A0(CUtlRBTree<int, 40>* tree, int index)
{
    InsertRebalance<CUtlRBTree<int, 40>, RBNode<int, 40>, int,
        TreeLinks_1402A0E70, RotateLeft_1402A14E0, RotateRight_1402A1600>(tree, index);
}
