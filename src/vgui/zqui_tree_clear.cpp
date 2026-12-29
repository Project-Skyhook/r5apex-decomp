#include "tier1/utl_tree_clear.h"

using namespace UtlTree;

extern "C" RBNode<u16, 16>* RBTree_Links_140481d30(CUtlRBTree<u16, 16>*, u16);
// @decomp va=0x1404810a0 symbol=TreeRemoveAll_1404810A0 status=cleaned name=sub_1404810a0 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void TreeRemoveAll_1404810A0(CUtlRBTree<u16, 16>* tree)
{
    RemoveAll<u16, u16, 16, RBTree_Links_140481d30>(tree);
}
