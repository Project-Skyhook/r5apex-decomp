// CUtlRBTree insert-rebalance and in-order traversal helpers for VGUI containers
#include "tier1/utl_tree_ops.h"

using namespace UtlTree;

extern "C" RBNode<int, 24>* TreeLinks_1404966D0(CUtlRBTree<int, 24>*, int);
extern "C" RBNode<int, 24>* TreeLinks_14052E620(CUtlRBTree<int, 24>*, int);
extern "C" RBNode<int, 32>* TreeLinks_14048AA40(CUtlRBTree<int, 32>*, int);
extern "C" RBNode<int, 32>* TreeLinks_1404B6910(CUtlRBTree<int, 32>*, int);
extern "C" RBNode<int, 32>* TreeLinks_1404D52E0(CUtlRBTree<int, 32>*, int);
extern "C" RBNode<int, 32>* TreeLinks_1404D5370(CUtlRBTree<int, 32>*, int);
extern "C" RBNode<int, 32>* TreeLinks_1404D5400(CUtlRBTree<int, 32>*, int);
extern "C" void RotateLeft_14048B160(CUtlRBTree<int, 32>*, int);
extern "C" void RotateLeft_1404969A0(CUtlRBTree<int, 24>*, int);
extern "C" void RotateLeft_1404B7230(CUtlRBTree<int, 32>*, int);
extern "C" void RotateLeft_1404D5AF0(CUtlRBTree<int, 32>*, int);
extern "C" void RotateLeft_1404D5D30(CUtlRBTree<int, 32>*, int);
extern "C" void RotateLeft_1404D5F70(CUtlRBTree<int, 32>*, int);
extern "C" void RotateLeft_14052F9A0(CUtlRBTree<int, 24>*, int);
extern "C" void RotateRight_14048B280(CUtlRBTree<int, 32>*, int);
extern "C" void RotateRight_140496AC0(CUtlRBTree<int, 24>*, int);
extern "C" void RotateRight_1404B7350(CUtlRBTree<int, 32>*, int);
extern "C" void RotateRight_1404D5C10(CUtlRBTree<int, 32>*, int);
extern "C" void RotateRight_1404D5E50(CUtlRBTree<int, 32>*, int);
extern "C" void RotateRight_1404D6090(CUtlRBTree<int, 32>*, int);
extern "C" void RotateRight_14052FAC0(CUtlRBTree<int, 24>*, int);

// @decomp va=0x14048ad00 symbol=UtlTree_InsertRebalance_14048AD00 status=cleaned name=UtlTree_InsertRebalance_14048AD00 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void UtlTree_InsertRebalance_14048AD00(CUtlRBTree<int, 32>* tree, int index)
{
    InsertRebalance<CUtlRBTree<int, 32>, RBNode<int, 32>, int,
        TreeLinks_14048AA40, RotateLeft_14048B160, RotateRight_14048B280>(tree, index);
}

// @decomp va=0x1404965a0 symbol=UtlTree_NextInorder_1404965A0 status=cleaned name=UtlTree_NextInorder_1404965A0 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE int UtlTree_NextInorder_1404965A0(CUtlRBTree<int, 24>* tree, int index)
{
    return NextInorder<CUtlRBTree<int, 24>, RBNode<int, 24>, TreeLinks_1404966D0>(tree, index);
}

// @decomp va=0x140496760 symbol=UtlTree_InsertRebalance_140496760 status=cleaned name=UtlTree_InsertRebalance_140496760 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void UtlTree_InsertRebalance_140496760(CUtlRBTree<int, 24>* tree, int index)
{
    InsertRebalance<CUtlRBTree<int, 24>, RBNode<int, 24>, int,
        TreeLinks_1404966D0, RotateLeft_1404969A0, RotateRight_140496AC0>(tree, index);
}

// @decomp va=0x1404b6440 symbol=UtlTree_NextInorder_1404B6440 status=cleaned name=UtlTree_NextInorder_1404B6440 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE int UtlTree_NextInorder_1404B6440(CUtlRBTree<int, 32>* tree, int index)
{
    return NextInorder<CUtlRBTree<int, 32>, RBNode<int, 32>, TreeLinks_1404B6910>(tree, index);
}

// @decomp va=0x1404b7470 symbol=UtlTree_InsertRebalance_1404B7470 status=cleaned name=UtlTree_InsertRebalance_1404B7470 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void UtlTree_InsertRebalance_1404B7470(CUtlRBTree<int, 32>* tree, int index)
{
    InsertRebalance<CUtlRBTree<int, 32>, RBNode<int, 32>, int,
        TreeLinks_1404B6910, RotateLeft_1404B7230, RotateRight_1404B7350>(tree, index);
}

// @decomp va=0x1404d5490 symbol=UtlTree_InsertRebalance_1404D5490 status=cleaned name=UtlTree_InsertRebalance_1404D5490 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void UtlTree_InsertRebalance_1404D5490(CUtlRBTree<int, 32>* tree, int index)
{
    InsertRebalance<CUtlRBTree<int, 32>, RBNode<int, 32>, int,
        TreeLinks_1404D52E0, RotateLeft_1404D5AF0, RotateRight_1404D5C10>(tree, index);
}

// @decomp va=0x1404d56b0 symbol=UtlTree_InsertRebalance_1404D56B0 status=cleaned name=UtlTree_InsertRebalance_1404D56B0 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void UtlTree_InsertRebalance_1404D56B0(CUtlRBTree<int, 32>* tree, int index)
{
    InsertRebalance<CUtlRBTree<int, 32>, RBNode<int, 32>, int,
        TreeLinks_1404D5370, RotateLeft_1404D5D30, RotateRight_1404D5E50>(tree, index);
}

// @decomp va=0x1404d58d0 symbol=UtlTree_InsertRebalance_1404D58D0 status=cleaned name=UtlTree_InsertRebalance_1404D58D0 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void UtlTree_InsertRebalance_1404D58D0(CUtlRBTree<int, 32>* tree, int index)
{
    InsertRebalance<CUtlRBTree<int, 32>, RBNode<int, 32>, int,
        TreeLinks_1404D5400, RotateLeft_1404D5F70, RotateRight_1404D6090>(tree, index);
}

// @decomp va=0x14052fbe0 symbol=UtlTree_InsertRebalance_14052FBE0 status=cleaned name=UtlTree_InsertRebalance_14052FBE0 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void UtlTree_InsertRebalance_14052FBE0(CUtlRBTree<int, 24>* tree, int index)
{
    InsertRebalance<CUtlRBTree<int, 24>, RBNode<int, 24>, int,
        TreeLinks_14052E620, RotateLeft_14052F9A0, RotateRight_14052FAC0>(tree, index);
}

extern "C" RBNode<int, 88>* TreeLinks_14052E050(CUtlRBTree<int, 88>*, int);
extern "C" void RotateLeft_1405302C0(CUtlRBTree<int, 88>*, int);
extern "C" void RotateRight_1405303D0(CUtlRBTree<int, 88>*, int);

// @decomp va=0x14052f510 symbol=UtlTree_InsertRebalance_14052F510 status=cleaned name=UtlTree_InsertRebalance_14052F510 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void UtlTree_InsertRebalance_14052F510(CUtlRBTree<int, 88>* tree, int index)
{
    InsertRebalance<CUtlRBTree<int, 88>, RBNode<int, 88>, int,
        TreeLinks_14052E050, RotateLeft_1405302C0, RotateRight_1405303D0>(tree, index);
}
