// Source Engine networksystem: red-black tree insert rebalancing specializations for uint16-indexed maps.
#include "tier1/utl_tree_short.h"

using namespace UtlTree;

extern "C" RBNode<u16, 160>* TreeLinks_14033FDE0(CUtlRBTree<u16, 160>*, u16);
extern "C" RBNode<u16, 24>* TreeLinks_1402CE040(CUtlRBTree<u16, 24>*, u16);
extern "C" RBNode<u16, 32>* TreeLinks_1402CE2B0(CUtlRBTree<u16, 32>*, u16);
extern "C" RBNode<u16, 72>* TreeLinks_1402CE560(CUtlRBTree<u16, 72>*, u16);
extern "C" void RotateLeft_1402CEFC0(CUtlRBTree<u16, 72>*, u16);
extern "C" void RotateLeft_1402CF4B0(CUtlRBTree<u16, 24>*, u16);
extern "C" void RotateLeft_1402CF750(CUtlRBTree<u16, 32>*, u16);
extern "C" void RotateLeft_140340290(CUtlRBTree<u16, 160>*, u16);
extern "C" void RotateRight_1402CF110(CUtlRBTree<u16, 72>*, u16);
extern "C" void RotateRight_1402CF600(CUtlRBTree<u16, 24>*, u16);
extern "C" void RotateRight_1402CF890(CUtlRBTree<u16, 32>*, u16);
extern "C" void RotateRight_1403403F0(CUtlRBTree<u16, 160>*, u16);

// @decomp va=0x1402ceb20 symbol=Tree_InsertRebalanceShort_1402CEB20 status=cleaned name=Tree_InsertRebalanceShort subsys=network
extern "C" DECOMP_NOINLINE void Tree_InsertRebalanceShort_1402CEB20(CUtlRBTree<u16, 24>* tree, u16 index)
{
    InsertRebalanceShort<CUtlRBTree<u16, 24>, RBNode<u16, 24>, u16,
        TreeLinks_1402CE040, RotateLeft_1402CF4B0, RotateRight_1402CF600>(tree, index);
}

// @decomp va=0x1402ced70 symbol=Tree_InsertRebalanceShort_1402CED70 status=cleaned name=Tree_InsertRebalanceShort subsys=network
extern "C" DECOMP_NOINLINE void Tree_InsertRebalanceShort_1402CED70(CUtlRBTree<u16, 32>* tree, u16 index)
{
    InsertRebalanceShort<CUtlRBTree<u16, 32>, RBNode<u16, 32>, u16,
        TreeLinks_1402CE2B0, RotateLeft_1402CF750, RotateRight_1402CF890>(tree, index);
}

// @decomp va=0x1402cf260 symbol=Tree_InsertRebalanceShort_1402CF260 status=cleaned name=Tree_InsertRebalanceShort subsys=network
extern "C" DECOMP_NOINLINE void Tree_InsertRebalanceShort_1402CF260(CUtlRBTree<u16, 72>* tree, u16 index)
{
    InsertRebalanceShort<CUtlRBTree<u16, 72>, RBNode<u16, 72>, u16,
        TreeLinks_1402CE560, RotateLeft_1402CEFC0, RotateRight_1402CF110>(tree, index);
}

// @decomp va=0x140340550 symbol=Tree_InsertRebalanceShort_140340550 status=cleaned name=Tree_InsertRebalanceShort subsys=network
extern "C" DECOMP_NOINLINE void Tree_InsertRebalanceShort_140340550(CUtlRBTree<u16, 160>* tree, u16 index)
{
    InsertRebalanceShort<CUtlRBTree<u16, 160>, RBNode<u16, 160>, u16,
        TreeLinks_14033FDE0, RotateLeft_140340290, RotateRight_1403403F0>(tree, index);
}
