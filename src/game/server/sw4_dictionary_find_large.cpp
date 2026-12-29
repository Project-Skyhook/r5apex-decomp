// Server CEntityFactoryDictionary helpers: find factory and get canonical factory name.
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

// @decomp va=0x140e36870 symbol=FindFactory_140E36870 status=cleaned name=CEntityFactoryDictionary::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* FindFactory_140E36870(Dictionary* self, const char* name)
{
    u16 i = Find(&self->tree, name);
    return i == invalid ? nullptr : self->tree.nodes[i].entry.factory;
}

// @decomp va=0x140e36ae0 symbol=GetCanonicalFactoryName_140E36AE0 status=cleaned name=CEntityFactoryDictionary::vfunc_4 subsys=server_and_world
extern "C" DECOMP_NOINLINE const char* GetCanonicalFactoryName_140E36AE0(Dictionary* self, const char* name)
{
    u16 i;
    if (name)
        i = Find(&self->tree, name);
    else
        i = invalid;
    return self->tree.nodes[i].entry.name;
}
