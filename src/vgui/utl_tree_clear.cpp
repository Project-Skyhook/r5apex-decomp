#include "tier1/utl_tree_clear.h"

using namespace UtlTree;

extern "C" RBNode<int, 32>* TreeLinks_14048AA40(CUtlRBTree<int, 32>*, int);
extern "C" RBNode<int, 32>* TreeLinks_1404B6910(CUtlRBTree<int, 32>*, int);
extern "C" RBNode<int, 32>* TreeLinks_1404D5400(CUtlRBTree<int, 32>*, int);
extern "C" RBNode<int, 24>* TreeLinks_14052E620(CUtlRBTree<int, 24>*, int);

// @decomp va=0x14048a9b0 symbol=TreeRemoveAll_14048A9B0 status=cleaned name=sub_14048a9b0 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void TreeRemoveAll_14048A9B0(CUtlRBTree<int, 32>* tree)
{
    RemoveAll<int, u32, 32, TreeLinks_14048AA40>(tree);
}

// @decomp va=0x1404b6360 symbol=TreeRemoveAll_1404B6360 status=cleaned name=sub_1404b6360 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void TreeRemoveAll_1404B6360(CUtlRBTree<int, 32>* tree)
{
    RemoveAll<int, u32, 32, TreeLinks_1404B6910>(tree);
}

// @decomp va=0x1404d4de0 symbol=TreeRemoveAll_1404D4DE0 status=cleaned name=sub_1404d4de0 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void TreeRemoveAll_1404D4DE0(CUtlRBTree<int, 32>* tree)
{
    RemoveAll<int, u32, 32, TreeLinks_1404D5400>(tree);
}

// @decomp va=0x14052d370 symbol=TreeRemoveAll_14052D370 status=cleaned name=sub_14052d370 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void TreeRemoveAll_14052D370(CUtlRBTree<int, 24>* tree)
{
    RemoveAll<int, u32, 24, TreeLinks_14052E620>(tree);
}
