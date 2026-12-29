// CUtlRBTree<u16, ...> short-indexed insert rebalance wrappers for VGUI containers
#include "tier1/utl_tree_short.h"

using namespace UtlTree;

extern "C" RBNode<u16, 12>* TreeLinks_140481FC0(CUtlRBTree<u16, 12>*, u16);
extern "C" RBNode<u16, 16>* TreeLinks_140481D30(CUtlRBTree<u16, 16>*, u16);
extern "C" RBNode<u16, 20>* TreeLinks_14049D570(CUtlRBTree<u16, 20>*, u16);
extern "C" RBNode<u16, 20>* TreeLinks_14052E2C0(CUtlRBTree<u16, 20>*, u16);
extern "C" RBNode<u16, 24>* TreeLinks_14052F460(CUtlRBTree<u16, 24>*, u16);
extern "C" RBNode<u16, 24>* TreeLinks_140535740(CUtlRBTree<u16, 24>*, u16);
extern "C" RBNode<u16, 32>* TreeLinks_140538300(CUtlRBTree<u16, 32>*, u16);
extern "C" RBNode<u16, 36>* TreeLinks_140538090(CUtlRBTree<u16, 36>*, u16);
extern "C" RBNode<u16, 72>* TreeLinks_14052EC30(CUtlRBTree<u16, 72>*, u16);
extern "C" void RotateLeft_1404827A0(CUtlRBTree<u16, 16>*, u16);
extern "C" void RotateLeft_140482A20(CUtlRBTree<u16, 12>*, u16);
extern "C" void RotateLeft_14049D870(CUtlRBTree<u16, 20>*, u16);
extern "C" void RotateLeft_1405304F0(CUtlRBTree<u16, 20>*, u16);
extern "C" void RotateLeft_140530790(CUtlRBTree<u16, 72>*, u16);
extern "C" void RotateLeft_140530A30(CUtlRBTree<u16, 24>*, u16);
extern "C" void RotateLeft_140535A40(CUtlRBTree<u16, 24>*, u16);
extern "C" void RotateLeft_140538850(CUtlRBTree<u16, 36>*, u16);
extern "C" void RotateLeft_140538AF0(CUtlRBTree<u16, 32>*, u16);
extern "C" void RotateRight_1404828E0(CUtlRBTree<u16, 16>*, u16);
extern "C" void RotateRight_140482B70(CUtlRBTree<u16, 12>*, u16);
extern "C" void RotateRight_14049D9C0(CUtlRBTree<u16, 20>*, u16);
extern "C" void RotateRight_140530640(CUtlRBTree<u16, 20>*, u16);
extern "C" void RotateRight_1405308E0(CUtlRBTree<u16, 72>*, u16);
extern "C" void RotateRight_140530B80(CUtlRBTree<u16, 24>*, u16);
extern "C" void RotateRight_140535B90(CUtlRBTree<u16, 24>*, u16);
extern "C" void RotateRight_1405389A0(CUtlRBTree<u16, 36>*, u16);
extern "C" void RotateRight_140538C30(CUtlRBTree<u16, 32>*, u16);

// @decomp va=0x140482310 symbol=Tree_InsertRebalanceShort_140482310 status=cleaned name=Tree_InsertRebalanceShort_140482310 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Tree_InsertRebalanceShort_140482310(CUtlRBTree<u16, 16>* tree, u16 index)
{
    InsertRebalanceShort<CUtlRBTree<u16, 16>, RBNode<u16, 16>, u16,
        TreeLinks_140481D30, RotateLeft_1404827A0, RotateRight_1404828E0>(tree, index);
}

// @decomp va=0x140482550 symbol=Tree_InsertRebalanceShort_140482550 status=cleaned name=Tree_InsertRebalanceShort_140482550 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Tree_InsertRebalanceShort_140482550(CUtlRBTree<u16, 12>* tree, u16 index)
{
    InsertRebalanceShort<CUtlRBTree<u16, 12>, RBNode<u16, 12>, u16,
        TreeLinks_140481FC0, RotateLeft_140482A20, RotateRight_140482B70>(tree, index);
}

// @decomp va=0x14049d620 symbol=Tree_InsertRebalanceShort_14049D620 status=cleaned name=Tree_InsertRebalanceShort_14049D620 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Tree_InsertRebalanceShort_14049D620(CUtlRBTree<u16, 20>* tree, u16 index)
{
    InsertRebalanceShort<CUtlRBTree<u16, 20>, RBNode<u16, 20>, u16,
        TreeLinks_14049D570, RotateLeft_14049D870, RotateRight_14049D9C0>(tree, index);
}

// @decomp va=0x14052f750 symbol=Tree_InsertRebalanceShort_14052F750 status=cleaned name=Tree_InsertRebalanceShort_14052F750 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Tree_InsertRebalanceShort_14052F750(CUtlRBTree<u16, 20>* tree, u16 index)
{
    InsertRebalanceShort<CUtlRBTree<u16, 20>, RBNode<u16, 20>, u16,
        TreeLinks_14052E2C0, RotateLeft_1405304F0, RotateRight_140530640>(tree, index);
}

// @decomp va=0x14052fe20 symbol=Tree_InsertRebalanceShort_14052FE20 status=cleaned name=Tree_InsertRebalanceShort_14052FE20 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Tree_InsertRebalanceShort_14052FE20(CUtlRBTree<u16, 72>* tree, u16 index)
{
    InsertRebalanceShort<CUtlRBTree<u16, 72>, RBNode<u16, 72>, u16,
        TreeLinks_14052EC30, RotateLeft_140530790, RotateRight_1405308E0>(tree, index);
}

// @decomp va=0x140530070 symbol=Tree_InsertRebalanceShort_140530070 status=cleaned name=Tree_InsertRebalanceShort_140530070 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Tree_InsertRebalanceShort_140530070(CUtlRBTree<u16, 24>* tree, u16 index)
{
    InsertRebalanceShort<CUtlRBTree<u16, 24>, RBNode<u16, 24>, u16,
        TreeLinks_14052F460, RotateLeft_140530A30, RotateRight_140530B80>(tree, index);
}

// @decomp va=0x1405357f0 symbol=Tree_InsertRebalanceShort_1405357F0 status=cleaned name=Tree_InsertRebalanceShort_1405357F0 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Tree_InsertRebalanceShort_1405357F0(CUtlRBTree<u16, 24>* tree, u16 index)
{
    InsertRebalanceShort<CUtlRBTree<u16, 24>, RBNode<u16, 24>, u16,
        TreeLinks_140535740, RotateLeft_140535A40, RotateRight_140535B90>(tree, index);
}

// @decomp va=0x1405383b0 symbol=Tree_InsertRebalanceShort_1405383B0 status=cleaned name=Tree_InsertRebalanceShort_1405383B0 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Tree_InsertRebalanceShort_1405383B0(CUtlRBTree<u16, 36>* tree, u16 index)
{
    InsertRebalanceShort<CUtlRBTree<u16, 36>, RBNode<u16, 36>, u16,
        TreeLinks_140538090, RotateLeft_140538850, RotateRight_1405389A0>(tree, index);
}

// @decomp va=0x140538600 symbol=Tree_InsertRebalanceShort_140538600 status=cleaned name=Tree_InsertRebalanceShort_140538600 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Tree_InsertRebalanceShort_140538600(CUtlRBTree<u16, 32>* tree, u16 index)
{
    InsertRebalanceShort<CUtlRBTree<u16, 32>, RBNode<u16, 32>, u16,
        TreeLinks_140538300, RotateLeft_140538AF0, RotateRight_140538C30>(tree, index);
}
