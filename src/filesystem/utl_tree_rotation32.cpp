// @decomp-flags /d2ssa-cfg-hoist-
#include "tier1/utl_tree_rotation32.h"

using namespace UtlTree;

extern "C" RBNode<int, 32>* TreeLinks_140363290(CUtlRBTree<int, 32>*, int);
extern "C" RBNode<int, 32>* TreeLinks_140363320(CUtlRBTree<int, 32>*, int);
extern "C" RBNode<int, 64>* TreeLinks_140392C90(CUtlRBTree<int, 64>*, int);
extern "C" RBNode<int, 32>* TreeLinks_1403A6F60(CUtlRBTree<int, 32>*, int);

// @decomp va=0x140363cd0 symbol=RotateLeft_140363CD0 status=cleaned name=sub_140363cd0 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void RotateLeft_140363CD0(CUtlRBTree<int, 32>* tree, int elem)
{
    RotateLeft32<CUtlRBTree<int, 32>, RBNode<int, 32>, TreeLinks_140363290>(tree, elem);
}

// @decomp va=0x140363df0 symbol=RotateRight_140363DF0 status=cleaned name=sub_140363df0 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void RotateRight_140363DF0(CUtlRBTree<int, 32>* tree, int elem)
{
    RotateRight32<CUtlRBTree<int, 32>, RBNode<int, 32>, TreeLinks_140363290>(tree, elem);
}

// @decomp va=0x140363f10 symbol=RotateLeft_140363F10 status=cleaned name=sub_140363f10 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void RotateLeft_140363F10(CUtlRBTree<int, 32>* tree, int elem)
{
    RotateLeft32<CUtlRBTree<int, 32>, RBNode<int, 32>, TreeLinks_140363320>(tree, elem);
}

// @decomp va=0x140364030 symbol=RotateRight_140364030 status=cleaned name=sub_140364030 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void RotateRight_140364030(CUtlRBTree<int, 32>* tree, int elem)
{
    RotateRight32<CUtlRBTree<int, 32>, RBNode<int, 32>, TreeLinks_140363320>(tree, elem);
}

// @decomp va=0x140393840 symbol=RotateLeft_140393840 status=cleaned name=sub_140393840 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void RotateLeft_140393840(CUtlRBTree<int, 64>* tree, int elem)
{
    RotateLeft32<CUtlRBTree<int, 64>, RBNode<int, 64>, TreeLinks_140392C90>(tree, elem);
}

// @decomp va=0x140393960 symbol=RotateRight_140393960 status=cleaned name=sub_140393960 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void RotateRight_140393960(CUtlRBTree<int, 64>* tree, int elem)
{
    RotateRight32<CUtlRBTree<int, 64>, RBNode<int, 64>, TreeLinks_140392C90>(tree, elem);
}

// @decomp va=0x1403a7660 symbol=RotateLeft_1403A7660 status=cleaned name=sub_1403a7660 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void RotateLeft_1403A7660(CUtlRBTree<int, 32>* tree, int elem)
{
    RotateLeft32<CUtlRBTree<int, 32>, RBNode<int, 32>, TreeLinks_1403A6F60>(tree, elem);
}

// @decomp va=0x1403a7780 symbol=RotateRight_1403A7780 status=cleaned name=sub_1403a7780 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void RotateRight_1403A7780(CUtlRBTree<int, 32>* tree, int elem)
{
    RotateRight32<CUtlRBTree<int, 32>, RBNode<int, 32>, TreeLinks_1403A6F60>(tree, elem);
}
