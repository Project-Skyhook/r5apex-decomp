#include "tier1/utl_tree_clear.h"

using namespace UtlTree;

extern "C" RBNode<u16, 24>* TreeLinks_1401EA0E0(CUtlRBTree<u16, 24>*, u16);
extern "C" RBNode<u16, 24>* TreeLinks_14026B9C0(CUtlRBTree<u16, 24>*, u16);

// @decomp va=0x1401e9d70 symbol=TreeRemoveAll_1401E9D70 status=cleaned name=sub_1401e9d70 subsys=engine_core
extern "C" DECOMP_NOINLINE void TreeRemoveAll_1401E9D70(CUtlRBTree<u16, 24>* tree)
{
    RemoveAll<u16, u16, 24, TreeLinks_1401EA0E0>(tree);
}

// @decomp va=0x140269d60 symbol=TreeRemoveAll_140269D60 status=cleaned name=sub_140269d60 subsys=engine_core
extern "C" DECOMP_NOINLINE void TreeRemoveAll_140269D60(CUtlRBTree<u16, 24>* tree)
{
    RemoveAll<u16, u16, 24, TreeLinks_14026B9C0>(tree);
}
