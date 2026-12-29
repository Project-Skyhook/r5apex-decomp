// Engine core: unlinks a node from an engine tree.
#include "tier0/platform.h"

struct TreeNode
{
    byte data[20];
    u16 parent, firstChild, previous, next;
};

struct NodeTree
{
    TreeNode *nodes;
    byte pad[16];
    u16 root;
};

// @decomp va=0x1401c7c70 symbol=UnlinkNode_1401C7C70 status=cleaned name=UnlinkNode subsys=engine_core
extern "C" NOINLINE void UnlinkNode_1401C7C70(NodeTree *tree, u16 index)
{
    const u16 invalid = 0xffff;
    TreeNode &node = tree->nodes[index];
    if (node.previous != invalid)
        tree->nodes[node.previous].next = node.next;
    else if (node.parent != invalid)
        tree->nodes[node.parent].firstChild = node.next;
    else if (tree->root == index)
        tree->root = node.next;
    if (node.next != invalid)
        tree->nodes[node.next].previous = node.previous;
    node.previous = invalid;
    node.next = invalid;
    node.parent = invalid;
}
