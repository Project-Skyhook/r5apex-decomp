// @decomp-flags /d2ssa-cfg-hoist-
#include "tier1/utl_tree_rotation32.h"

using namespace UtlTree;

extern "C" RBNode<int, 32>* TreeLinks_140226540(CUtlRBTree<int, 32>*, int);
extern "C" RBNode<int, 48>* TreeLinks_14026B570(CUtlRBTree<int, 48>*, int);

// @decomp va=0x140228c40 symbol=RotateLeft_140228C40 status=cleaned name=sub_140228c40 subsys=engine_core
extern "C" DECOMP_NOINLINE void RotateLeft_140228C40(CUtlRBTree<int, 32>* tree, int elem)
{
    RotateLeft32<CUtlRBTree<int, 32>, RBNode<int, 32>, TreeLinks_140226540>(tree, elem);
}

// @decomp va=0x140228d60 symbol=RotateRight_140228D60 status=cleaned name=sub_140228d60 subsys=engine_core
extern "C" DECOMP_NOINLINE void RotateRight_140228D60(CUtlRBTree<int, 32>* tree, int elem)
{
    RotateRight32<CUtlRBTree<int, 32>, RBNode<int, 32>, TreeLinks_140226540>(tree, elem);
}

// @decomp va=0x14026f300 symbol=RotateLeft_14026F300 status=cleaned name=sub_14026f300 subsys=engine_core
extern "C" DECOMP_NOINLINE void RotateLeft_14026F300(CUtlRBTree<int, 48>* tree, int elem)
{
    RotateLeft32<CUtlRBTree<int, 48>, RBNode<int, 48>, TreeLinks_14026B570>(tree, elem);
}

// @decomp va=0x14026f430 symbol=RotateRight_14026F430 status=cleaned name=sub_14026f430 subsys=engine_core
extern "C" DECOMP_NOINLINE void RotateRight_14026F430(CUtlRBTree<int, 48>* tree, int elem)
{
    RotateRight32<CUtlRBTree<int, 48>, RBNode<int, 48>, TreeLinks_14026B570>(tree, elem);
}
