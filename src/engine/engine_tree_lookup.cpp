#include "tier0/platform.h"
#include "tier1/utl_tree_find_key.h"

namespace
{
using Tree = UtlTree::CUtlRBTree<u16, 76>;
extern "C" UtlTree::RBNode<u16, 76>* Links_1402A6900(Tree*, u16);
}

// @decomp va=0x1402a6480 symbol=EngineTree_FindKey status=cleaned subsys=engine_core
extern "C" DECOMP_NOINLINE u16 EngineTree_FindKey(Tree* tree, const u16& key)
{
    return UtlTree::FindByKey(tree, key, Links_1402A6900);
}
