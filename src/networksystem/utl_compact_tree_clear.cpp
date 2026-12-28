#include "tier1/utl_tree_clear.h"

using namespace UtlTree;

extern "C" RBNode<u16, 160>* TreeLinks_14033FDE0(CUtlRBTree<u16, 160>*, u16);

// @decomp va=0x14033f760 symbol=TreeRemoveAll_14033F760 status=cleaned name=sub_14033f760 subsys=network
extern "C" DECOMP_NOINLINE void TreeRemoveAll_14033F760(CUtlRBTree<u16, 160>* tree)
{
    RemoveAll<u16, u16, 160, TreeLinks_14033FDE0>(tree);
}
