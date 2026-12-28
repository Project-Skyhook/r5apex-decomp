// @decomp-flags /d2ssa-cfg-hoist-
#include "tier1/utl_tree_rotation32.h"

using namespace UtlTree;

extern "C" RBNode<int, 32>* TreeLinks_14048AA40(CUtlRBTree<int, 32>*, int);
extern "C" RBNode<int, 32>* TreeLinks_1404B6910(CUtlRBTree<int, 32>*, int);
extern "C" RBNode<int, 32>* TreeLinks_1404D52E0(CUtlRBTree<int, 32>*, int);
extern "C" RBNode<int, 32>* TreeLinks_1404D5370(CUtlRBTree<int, 32>*, int);
extern "C" RBNode<int, 32>* TreeLinks_1404D5400(CUtlRBTree<int, 32>*, int);
extern "C" RBNode<int, 88>* TreeLinks_14052E050(CUtlRBTree<int, 88>*, int);

// @decomp va=0x14048b160 symbol=RotateLeft_14048B160 status=cleaned name=sub_14048b160 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RotateLeft_14048B160(CUtlRBTree<int, 32>* tree, int elem)
{
    RotateLeft32<CUtlRBTree<int, 32>, RBNode<int, 32>, TreeLinks_14048AA40>(tree, elem);
}

// @decomp va=0x14048b280 symbol=RotateRight_14048B280 status=cleaned name=sub_14048b280 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RotateRight_14048B280(CUtlRBTree<int, 32>* tree, int elem)
{
    RotateRight32<CUtlRBTree<int, 32>, RBNode<int, 32>, TreeLinks_14048AA40>(tree, elem);
}

// @decomp va=0x1404b7230 symbol=RotateLeft_1404B7230 status=cleaned name=sub_1404b7230 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RotateLeft_1404B7230(CUtlRBTree<int, 32>* tree, int elem)
{
    RotateLeft32<CUtlRBTree<int, 32>, RBNode<int, 32>, TreeLinks_1404B6910>(tree, elem);
}

// @decomp va=0x1404b7350 symbol=RotateRight_1404B7350 status=cleaned name=sub_1404b7350 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RotateRight_1404B7350(CUtlRBTree<int, 32>* tree, int elem)
{
    RotateRight32<CUtlRBTree<int, 32>, RBNode<int, 32>, TreeLinks_1404B6910>(tree, elem);
}

// @decomp va=0x1404d5af0 symbol=RotateLeft_1404D5AF0 status=cleaned name=sub_1404d5af0 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RotateLeft_1404D5AF0(CUtlRBTree<int, 32>* tree, int elem)
{
    RotateLeft32<CUtlRBTree<int, 32>, RBNode<int, 32>, TreeLinks_1404D52E0>(tree, elem);
}

// @decomp va=0x1404d5c10 symbol=RotateRight_1404D5C10 status=cleaned name=sub_1404d5c10 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RotateRight_1404D5C10(CUtlRBTree<int, 32>* tree, int elem)
{
    RotateRight32<CUtlRBTree<int, 32>, RBNode<int, 32>, TreeLinks_1404D52E0>(tree, elem);
}

// @decomp va=0x1404d5d30 symbol=RotateLeft_1404D5D30 status=cleaned name=sub_1404d5d30 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RotateLeft_1404D5D30(CUtlRBTree<int, 32>* tree, int elem)
{
    RotateLeft32<CUtlRBTree<int, 32>, RBNode<int, 32>, TreeLinks_1404D5370>(tree, elem);
}

// @decomp va=0x1404d5e50 symbol=RotateRight_1404D5E50 status=cleaned name=sub_1404d5e50 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RotateRight_1404D5E50(CUtlRBTree<int, 32>* tree, int elem)
{
    RotateRight32<CUtlRBTree<int, 32>, RBNode<int, 32>, TreeLinks_1404D5370>(tree, elem);
}

// @decomp va=0x1404d5f70 symbol=RotateLeft_1404D5F70 status=cleaned name=sub_1404d5f70 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RotateLeft_1404D5F70(CUtlRBTree<int, 32>* tree, int elem)
{
    RotateLeft32<CUtlRBTree<int, 32>, RBNode<int, 32>, TreeLinks_1404D5400>(tree, elem);
}

// @decomp va=0x1404d6090 symbol=RotateRight_1404D6090 status=cleaned name=sub_1404d6090 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RotateRight_1404D6090(CUtlRBTree<int, 32>* tree, int elem)
{
    RotateRight32<CUtlRBTree<int, 32>, RBNode<int, 32>, TreeLinks_1404D5400>(tree, elem);
}

// @decomp va=0x1405302c0 symbol=RotateLeft_1405302C0 status=cleaned name=sub_1405302c0 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RotateLeft_1405302C0(CUtlRBTree<int, 88>* tree, int elem)
{
    RotateLeft32<CUtlRBTree<int, 88>, RBNode<int, 88>, TreeLinks_14052E050>(tree, elem);
}

// @decomp va=0x1405303d0 symbol=RotateRight_1405303D0 status=cleaned name=sub_1405303d0 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RotateRight_1405303D0(CUtlRBTree<int, 88>* tree, int elem)
{
    RotateRight32<CUtlRBTree<int, 88>, RBNode<int, 88>, TreeLinks_14052E050>(tree, elem);
}
