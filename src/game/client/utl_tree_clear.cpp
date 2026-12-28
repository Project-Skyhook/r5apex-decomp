#include "tier1/utl_tree_clear.h"

using namespace UtlTree;

extern "C" RBNode<int, 32>* TreeLinks_14070FD20(CUtlRBTree<int, 32>*, int);
extern "C" RBNode<int, 32>* TreeLinks_140711BF0(CUtlRBTree<int, 32>*, int);
extern "C" RBNode<int, 32>* TreeLinks_140711EC0(CUtlRBTree<int, 32>*, int);
extern "C" RBNode<int, 32>* TreeLinks_140711F50(CUtlRBTree<int, 32>*, int);
extern "C" RBNode<int, 32>* TreeLinks_1407122B0(CUtlRBTree<int, 32>*, int);
extern "C" RBNode<int, 32>* TreeLinks_1407127A0(CUtlRBTree<int, 32>*, int);

// @decomp va=0x14070ad40 symbol=TreeRemoveAll_14070AD40 status=cleaned name=sub_14070ad40 subsys=client_entities
extern "C" DECOMP_NOINLINE void TreeRemoveAll_14070AD40(CUtlRBTree<int, 32>* tree)
{
    RemoveAll<int, u32, 32, TreeLinks_14070FD20>(tree);
}

// @decomp va=0x14070d4b0 symbol=TreeRemoveAll_14070D4B0 status=cleaned name=sub_14070d4b0 subsys=client_entities
extern "C" DECOMP_NOINLINE void TreeRemoveAll_14070D4B0(CUtlRBTree<int, 32>* tree)
{
    RemoveAll<int, u32, 32, TreeLinks_140711BF0>(tree);
}

// @decomp va=0x14070f460 symbol=TreeRemoveAll_14070F460 status=cleaned name=sub_14070f460 subsys=client_entities
extern "C" DECOMP_NOINLINE void TreeRemoveAll_14070F460(CUtlRBTree<int, 32>* tree)
{
    RemoveAll<int, u32, 32, TreeLinks_140711EC0>(tree);
}

// @decomp va=0x14070f690 symbol=TreeRemoveAll_14070F690 status=cleaned name=sub_14070f690 subsys=client_entities
extern "C" DECOMP_NOINLINE void TreeRemoveAll_14070F690(CUtlRBTree<int, 32>* tree)
{
    RemoveAll<int, u32, 32, TreeLinks_140711F50>(tree);
}

// @decomp va=0x140712220 symbol=TreeRemoveAll_140712220 status=cleaned name=sub_140712220 subsys=client_entities
extern "C" DECOMP_NOINLINE void TreeRemoveAll_140712220(CUtlRBTree<int, 32>* tree)
{
    RemoveAll<int, u32, 32, TreeLinks_1407122B0>(tree);
}

// @decomp va=0x140712710 symbol=TreeRemoveAll_140712710 status=cleaned name=sub_140712710 subsys=client_entities
extern "C" DECOMP_NOINLINE void TreeRemoveAll_140712710(CUtlRBTree<int, 32>* tree)
{
    RemoveAll<int, u32, 32, TreeLinks_1407127A0>(tree);
}
