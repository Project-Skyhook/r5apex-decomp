// Engine core: searches an indexed red-black tree for a matching node.
#include "tier0/platform.h"

namespace EngineIndexLookup {
struct Key { u8 data[32]; };
struct Node {
    int left, right, parent, color;
    Key key;
};
struct Tree {
    bool (*less)(const Key*, const Key*);
    Node* nodes;
    u8 reserved[16];
    int root;
};
extern "C" Node* RBTree_Links32_14026B570(Tree*, int);
}
using namespace EngineIndexLookup;

// @decomp va=0x140269990 symbol=FindIndexNode_140269990 status=cleaned name=FindIndexNode subsys=engine_core
extern "C" DECOMP_NOINLINE int FindIndexNode_140269990(Tree* tree, const Key* key)
{
    int index = tree->root;
    while (index != -1)
    {
        if (tree->less(key, &tree->nodes[index].key))
            index = RBTree_Links32_14026B570(tree, index)->left;
        else if (tree->less(&tree->nodes[index].key, key))
            index = RBTree_Links32_14026B570(tree, index)->right;
        else
            break;
    }
    return index;
}
