// Material system CUtlRBTree insertion and rebalance helper
#include "tier1/utl_tree_ops.h"

using namespace UtlTree;

extern "C" RBNode<int, 20>* TreeLinks_1403B3190(CUtlRBTree<int, 20>*, int);
extern "C" void RotateLeft_1403CBFD0(CUtlRBTree<int, 20>*, int);
extern "C" void RotateRight_1403CC0F0(CUtlRBTree<int, 20>*, int);

// @decomp va=0x1403cbd90 symbol=UtlTree_InsertRebalance_1403CBD90 status=cleaned name=UtlTree_InsertRebalance subsys=rendering
extern "C" DECOMP_NOINLINE void UtlTree_InsertRebalance_1403CBD90(CUtlRBTree<int, 20>* tree, int index)
{
    InsertRebalance<CUtlRBTree<int, 20>, RBNode<int, 20>, int,
        TreeLinks_1403B3190, RotateLeft_1403CBFD0, RotateRight_1403CC0F0>(tree, index);
}
