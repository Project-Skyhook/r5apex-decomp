// Source Engine filesystem: red-black tree insert rebalancing specializations for uint16-indexed maps.
#include "tier1/utl_tree_short.h"

using namespace UtlTree;

extern "C" RBNode<u16, 24>* TreeLinks_140397BC0(CUtlRBTree<u16, 24>*, u16);
extern "C" RBNode<u16, 24>* TreeLinks_1403B2D20(CUtlRBTree<u16, 24>*, u16);
extern "C" void RotateLeft_140397EC0(CUtlRBTree<u16, 24>*, u16);
extern "C" void RotateLeft_1403B3220(CUtlRBTree<u16, 24>*, u16);
extern "C" void RotateRight_140398010(CUtlRBTree<u16, 24>*, u16);
extern "C" void RotateRight_1403B3370(CUtlRBTree<u16, 24>*, u16);

// @decomp va=0x140397c70 symbol=Tree_InsertRebalanceShort_140397C70 status=cleaned name=Tree_InsertRebalanceShort subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void Tree_InsertRebalanceShort_140397C70(CUtlRBTree<u16, 24>* tree, u16 index)
{
    InsertRebalanceShort<CUtlRBTree<u16, 24>, RBNode<u16, 24>, u16,
        TreeLinks_140397BC0, RotateLeft_140397EC0, RotateRight_140398010>(tree, index);
}

// @decomp va=0x1403b34c0 symbol=Tree_InsertRebalanceShort_1403B34C0 status=cleaned name=Tree_InsertRebalanceShort subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void Tree_InsertRebalanceShort_1403B34C0(CUtlRBTree<u16, 24>* tree, u16 index)
{
    InsertRebalanceShort<CUtlRBTree<u16, 24>, RBNode<u16, 24>, u16,
        TreeLinks_1403B2D20, RotateLeft_1403B3220, RotateRight_1403B3370>(tree, index);
}
