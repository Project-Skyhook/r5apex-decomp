#include "tier1/utl_tree_clear.h"

using namespace UtlTree;

extern "C" RBNode<u16, 24>* TreeLinks_1403E7710(CUtlRBTree<u16, 24>*, u16);
extern "C" RBNode<u16, 24>* TreeLinks_1403E7B80(CUtlRBTree<u16, 24>*, u16);

// @decomp va=0x1403e6ee0 symbol=TreeRemoveAll_1403E6EE0 status=cleaned name=sub_1403e6ee0 subsys=rendering
extern "C" DECOMP_NOINLINE void TreeRemoveAll_1403E6EE0(CUtlRBTree<u16, 24>* tree)
{
    RemoveAll<u16, u16, 24, TreeLinks_1403E7710>(tree);
}

// @decomp va=0x1403e6fa0 symbol=TreeRemoveAll_1403E6FA0 status=cleaned name=sub_1403e6fa0 subsys=rendering
extern "C" DECOMP_NOINLINE void TreeRemoveAll_1403E6FA0(CUtlRBTree<u16, 24>* tree)
{
    RemoveAll<u16, u16, 24, TreeLinks_1403E7B80>(tree);
}
