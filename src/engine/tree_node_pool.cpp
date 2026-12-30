#include "tier1/utl_tree_node_pool.h"
using NodePool = UtlTree::ShortNodePool<s16, u64, false>;

// @decomp va=0x1401eeaa0 symbol=NewTreeNode_1401EEAA0 status=cleaned name=NewTreeNode subsys=engine_core
extern "C" s16 NewTreeNode_1401EEAA0(NodePool::Tree* tree)
{
    return NodePool::Allocate(tree);
}
