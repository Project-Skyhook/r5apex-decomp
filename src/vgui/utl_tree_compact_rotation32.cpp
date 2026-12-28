// @decomp-flags /d2ssa-cfg-hoist- /d2ssaopt-local-copy-prop-
#include "tier1/utl_tree_rotation32.h"

using namespace UtlTree;

extern "C" RBNode<int, 24>* TreeLinks_1404966D0(CUtlRBTree<int, 24>*, int);
extern "C" RBNode<int, 24>* TreeLinks_14052E620(CUtlRBTree<int, 24>*, int);

// @decomp va=0x1404969a0 symbol=RotateLeft_1404969A0 status=cleaned name=sub_1404969a0 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RotateLeft_1404969A0(CUtlRBTree<int, 24>* tree, int elem)
{
    RotateLeft32<CUtlRBTree<int, 24>, RBNode<int, 24>, TreeLinks_1404966D0>(tree, elem);
}

// @decomp va=0x140496ac0 symbol=RotateRight_140496AC0 status=cleaned name=sub_140496ac0 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RotateRight_140496AC0(CUtlRBTree<int, 24>* tree, int elem)
{
    RotateRight32<CUtlRBTree<int, 24>, RBNode<int, 24>, TreeLinks_1404966D0>(tree, elem);
}

// @decomp va=0x14052f9a0 symbol=RotateLeft_14052F9A0 status=cleaned name=sub_14052f9a0 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RotateLeft_14052F9A0(CUtlRBTree<int, 24>* tree, int elem)
{
    RotateLeft32<CUtlRBTree<int, 24>, RBNode<int, 24>, TreeLinks_14052E620>(tree, elem);
}

// @decomp va=0x14052fac0 symbol=RotateRight_14052FAC0 status=cleaned name=sub_14052fac0 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RotateRight_14052FAC0(CUtlRBTree<int, 24>* tree, int elem)
{
    RotateRight32<CUtlRBTree<int, 24>, RBNode<int, 24>, TreeLinks_14052E620>(tree, elem);
}
