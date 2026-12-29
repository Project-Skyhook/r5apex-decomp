#include "tier1/utl_tree_clear.h"

using namespace UtlTree;

extern "C" RBNode<u16, 16>* TreeLinks_1406B6CA0(CUtlRBTree<u16, 16>*, u16);

// @decomp va=0x140698a20 symbol=TreeRemoveAll_140698A20 status=cleaned name=sub_140698a20 subsys=client_entities
extern "C" DECOMP_NOINLINE void TreeRemoveAll_140698A20(CUtlRBTree<u16, 16>* tree)
{
    RemoveAll<u16, u16, 16, TreeLinks_1406B6CA0>(tree);
}
