#include "tier1/utl_tree_clear.h"

using namespace UtlTree;

extern "C" RBNode<int, 32>* TreeLinks_140226540(CUtlRBTree<int, 32>*, int);
extern "C" RBNode<int, 40>* TreeLinks_1402A0E70(CUtlRBTree<int, 40>*, int);

// @decomp va=0x1402264b0 symbol=TreeRemoveAll_1402264B0 status=cleaned name=sub_1402264b0 subsys=engine_core
extern "C" DECOMP_NOINLINE void TreeRemoveAll_1402264B0(CUtlRBTree<int, 32>* tree)
{
    RemoveAll<int, u32, 32, TreeLinks_140226540>(tree);
}

// @decomp va=0x14029a970 symbol=TreeRemoveAll_14029A970 status=cleaned name=sub_14029a970 subsys=engine_core
extern "C" DECOMP_NOINLINE void TreeRemoveAll_14029A970(CUtlRBTree<int, 40>* tree)
{
    RemoveAll<int, u32, 40, TreeLinks_1402A0E70>(tree);
}
