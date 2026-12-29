// CUtlRBTree insert-rebalance instantiations for 16-bit indexed node pools.
#include "tier1/utl_tree_short.h"

using namespace UtlTree;

extern "C" RBNode<u16, 112>* TreeLinks_1409C54B0(CUtlRBTree<u16, 112>*, u16);
extern "C" RBNode<u16, 200>* TreeLinks_1409C51E0(CUtlRBTree<u16, 200>*, u16);
extern "C" RBNode<u16, 48>* TreeLinks_140A25410(CUtlRBTree<u16, 48>*, u16);
extern "C" void RotateLeft_1409C63B0(CUtlRBTree<u16, 200>*, u16);
extern "C" void RotateLeft_1409C6650(CUtlRBTree<u16, 112>*, u16);
extern "C" void RotateLeft_140A258B0(CUtlRBTree<u16, 48>*, u16);
extern "C" void RotateRight_1409C6500(CUtlRBTree<u16, 200>*, u16);
extern "C" void RotateRight_1409C6790(CUtlRBTree<u16, 112>*, u16);
extern "C" void RotateRight_140A25A00(CUtlRBTree<u16, 48>*, u16);

// @decomp va=0x1409c5d90 symbol=Tree_InsertRebalanceShort_1409C5D90 status=cleaned name=Tree_InsertRebalanceShort_1409C5D90 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Tree_InsertRebalanceShort_1409C5D90(CUtlRBTree<u16, 200>* tree, u16 index)
{
    InsertRebalanceShort<CUtlRBTree<u16, 200>, RBNode<u16, 200>, u16,
        TreeLinks_1409C51E0, RotateLeft_1409C63B0, RotateRight_1409C6500>(tree, index);
}

// @decomp va=0x1409c5ff0 symbol=Tree_InsertRebalanceShort_1409C5FF0 status=cleaned name=Tree_InsertRebalanceShort_1409C5FF0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Tree_InsertRebalanceShort_1409C5FF0(CUtlRBTree<u16, 112>* tree, u16 index)
{
    InsertRebalanceShort<CUtlRBTree<u16, 112>, RBNode<u16, 112>, u16,
        TreeLinks_1409C54B0, RotateLeft_1409C6650, RotateRight_1409C6790>(tree, index);
}

// @decomp va=0x140a25b50 symbol=Tree_InsertRebalanceShort_140A25B50 status=cleaned name=Tree_InsertRebalanceShort_140A25B50 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Tree_InsertRebalanceShort_140A25B50(CUtlRBTree<u16, 48>* tree, u16 index)
{
    InsertRebalanceShort<CUtlRBTree<u16, 48>, RBNode<u16, 48>, u16,
        TreeLinks_140A25410, RotateLeft_140A258B0, RotateRight_140A25A00>(tree, index);
}
