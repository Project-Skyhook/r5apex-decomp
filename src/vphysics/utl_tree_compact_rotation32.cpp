// @decomp-flags /d2ssa-cfg-hoist- /d2ssaopt-local-copy-prop-
#include "tier1/utl_tree_rotation32.h"

using namespace UtlTree;

extern "C" RBNode<int, 24>* TreeLinks_14059AE70(CUtlRBTree<int, 24>*, int);

// @decomp va=0x14059b140 symbol=RotateLeft_14059B140 status=cleaned name=sub_14059b140 subsys=physics
extern "C" DECOMP_NOINLINE void RotateLeft_14059B140(CUtlRBTree<int, 24>* tree, int elem)
{
    RotateLeft32<CUtlRBTree<int, 24>, RBNode<int, 24>, TreeLinks_14059AE70>(tree, elem);
}

// @decomp va=0x14059b260 symbol=RotateRight_14059B260 status=cleaned name=sub_14059b260 subsys=physics
extern "C" DECOMP_NOINLINE void RotateRight_14059B260(CUtlRBTree<int, 24>* tree, int elem)
{
    RotateRight32<CUtlRBTree<int, 24>, RBNode<int, 24>, TreeLinks_14059AE70>(tree, elem);
}
