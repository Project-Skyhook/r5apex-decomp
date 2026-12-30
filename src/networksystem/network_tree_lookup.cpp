#include "tier0/platform.h"
#include "tier1/utl_tree_find_key.h"

namespace
{
using Tree = UtlTree::CUtlRBTree<u16, 160>;
extern "C" UtlTree::RBNode<u16, 160>* Links_14033FDE0(Tree*, u16);
}

// @decomp va=0x14033f5e0 symbol=NetworkTree_FindKey status=cleaned subsys=network
extern "C" DECOMP_NOINLINE u16 NetworkTree_FindKey(Tree* tree, const u64& key)
{
    return UtlTree::FindByKey(tree, key, Links_14033FDE0);
}
