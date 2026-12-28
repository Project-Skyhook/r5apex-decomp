#include "tier1/utl_tree_clear.h"

using namespace UtlTree;

extern "C" RBNode<u16, 24>* TreeLinks_1403B2D20(CUtlRBTree<u16, 24>*, u16);

// @decomp va=0x1403b2740 symbol=TreeRemoveAll_1403B2740 status=cleaned name=sub_1403b2740 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void TreeRemoveAll_1403B2740(CUtlRBTree<u16, 24>* tree)
{
    RemoveAll<u16, u16, 24, TreeLinks_1403B2D20>(tree);
}
