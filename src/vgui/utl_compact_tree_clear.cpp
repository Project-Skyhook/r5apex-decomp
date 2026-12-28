#include "tier1/utl_tree_clear.h"

using namespace UtlTree;

extern "C" RBNode<u16, 24>* TreeLinks_14052F460(CUtlRBTree<u16, 24>*, u16);
extern "C" RBNode<u16, 36>* TreeLinks_140538090(CUtlRBTree<u16, 36>*, u16);
extern "C" RBNode<u16, 32>* TreeLinks_140538300(CUtlRBTree<u16, 32>*, u16);

// @decomp va=0x14052db10 symbol=TreeRemoveAll_14052DB10 status=cleaned name=sub_14052db10 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void TreeRemoveAll_14052DB10(CUtlRBTree<u16, 24>* tree)
{
    RemoveAll<u16, u16, 24, TreeLinks_14052F460>(tree);
}

// @decomp va=0x140537d30 symbol=TreeRemoveAll_140537D30 status=cleaned name=sub_140537d30 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void TreeRemoveAll_140537D30(CUtlRBTree<u16, 36>* tree)
{
    RemoveAll<u16, u16, 36, TreeLinks_140538090>(tree);
}

// @decomp va=0x140537df0 symbol=TreeRemoveAll_140537DF0 status=cleaned name=sub_140537df0 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void TreeRemoveAll_140537DF0(CUtlRBTree<u16, 32>* tree)
{
    RemoveAll<u16, u16, 32, TreeLinks_140538300>(tree);
}
