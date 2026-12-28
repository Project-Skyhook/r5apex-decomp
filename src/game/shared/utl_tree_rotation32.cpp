// @decomp-flags /d2ssa-cfg-hoist-
#include "tier1/utl_tree_rotation32.h"

using namespace UtlTree;

extern "C" RBNode<int, 32>* TreeLinks_140A6D860(CUtlRBTree<int, 32>*, int);

// @decomp va=0x140a6db10 symbol=RotateLeft_140A6DB10 status=cleaned name=sub_140a6db10 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void RotateLeft_140A6DB10(CUtlRBTree<int, 32>* tree, int elem)
{
    RotateLeft32<CUtlRBTree<int, 32>, RBNode<int, 32>, TreeLinks_140A6D860>(tree, elem);
}

// @decomp va=0x140a6dc30 symbol=RotateRight_140A6DC30 status=cleaned name=sub_140a6dc30 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void RotateRight_140A6DC30(CUtlRBTree<int, 32>* tree, int elem)
{
    RotateRight32<CUtlRBTree<int, 32>, RBNode<int, 32>, TreeLinks_140A6D860>(tree, elem);
}
