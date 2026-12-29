// Source Engine vgui: FindIndexNode implementation.
#include "tier0/platform.h"

namespace VGuiIndexTree {
struct Key { u8 data[8]; };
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
extern "C" Node* RBTree_Links32_14052e620(Tree*, int);
}
using namespace VGuiIndexTree;

// @decomp va=0x14052d2c0 symbol=FindIndexNode_14052D2C0 status=cleaned name=FindIndexNode subsys=vgui_and_input
extern "C" DECOMP_NOINLINE int FindIndexNode_14052D2C0(Tree* tree, const Key* key)
{
    int index = tree->root;
    while (index != -1)
    {
        if (tree->less(key, &tree->nodes[index].key))
            index = RBTree_Links32_14052e620(tree, index)->left;
        else if (tree->less(&tree->nodes[index].key, key))
            index = RBTree_Links32_14052e620(tree, index)->right;
        else
            break;
    }
    return index;
}
