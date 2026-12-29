// Server CEntityFactoryDictionary helper: install factory.
#include "tier0/platform.h"

namespace FactoryLookup
{
struct Entry { const char* name; void* factory; };
struct Node { u16 left, right, parent, color; Entry entry; };
struct Tree
{
    bool (*less)(const Entry&, const Entry&);
    Node* nodes;
    s64 capacity, growth;
    u16 root, count;
    byte pad[12];
};
struct Dictionary
{
    void* methods;
    Tree tree;
    int count;
    Entry registrations[];
};
extern char* Duplicate_1401B3310(const char*);
extern u16 NewNode_1401B5280(Tree*);
extern void Rebalance_140E80650(Tree*, u16);
extern Node* NodeAt_140E7FE60(Tree*, u16);

constexpr u16 invalid = 0xffff;

static FORCEINLINE u16 Find(Tree* tree, const char* name)
{
    if (!name)
        return invalid;
    Entry key;
    key.name = name;
    u16 i = tree->root;
    while (i != invalid)
    {
        if (tree->less(key, tree->nodes[i].entry))
            i = NodeAt_140E7FE60(tree, i)->left;
        else if (tree->less(tree->nodes[i].entry, key))
            i = NodeAt_140E7FE60(tree, i)->right;
        else
            break;
    }
    return i;
}
}
using namespace FactoryLookup;

// @decomp va=0x140e36950 symbol=InstallFactory_140E36950 status=cleaned name=CEntityFactoryDictionary::vfunc_0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void InstallFactory_140E36950(Dictionary* self, void* factory, const char* name, void* extra)
{
    Entry key = { Duplicate_1401B3310(name), factory };
    Tree& tree = self->tree;
    bool left = false;
    u16 parent = invalid;
    u16 i = tree.root;
    while (i != invalid)
    {
        parent = i;
        if (tree.less(key, tree.nodes[i].entry))
        {
            i = NodeAt_140E7FE60(&tree, i)->left;
            left = true;
        }
        else
        {
            i = NodeAt_140E7FE60(&tree, i)->right;
            left = false;
        }
    }

    i = NewNode_1401B5280(&tree);
    Node& node = tree.nodes[i];
    node.parent = parent;
    node.left = node.right = invalid;
    node.color = 0;
    if (parent != invalid)
    {
        if (left)
            tree.nodes[parent].left = i;
        else
            tree.nodes[parent].right = i;
    }
    else
        tree.root = i;
    Rebalance_140E80650(&tree, i);
    ++tree.count;
    Entry& entry = tree.nodes[i].entry;
    entry.name = key.name;
    entry.factory = key.factory;
    self->registrations[self->count].name = name;
    self->registrations[self->count].factory = extra;
    ++self->count;
}
