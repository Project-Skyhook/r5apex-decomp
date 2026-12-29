// Source Engine filesystem: ZipTree_Find implementation.
#include "tier0/platform.h"

namespace ZipTree {
struct Key { u8 data[48]; };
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
extern "C" Node* Links_140392C90(Tree*, int);
}
using namespace ZipTree;

// @decomp va=0x140392850 symbol=ZipTree_Find_392850 status=cleaned name=ZipTree_Find subsys=files_and_rpak
extern "C" DECOMP_NOINLINE int ZipTree_Find_392850(Tree* tree, const Key* key)
{
    int index = tree->root;
    while (index != -1)
    {
        if (tree->less(key, &tree->nodes[index].key))
            index = Links_140392C90(tree, index)->left;
        else if (tree->less(&tree->nodes[index].key, key))
            index = Links_140392C90(tree, index)->right;
        else
            break;
    }
    return index;
}
