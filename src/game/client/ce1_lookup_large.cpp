#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: CClassMap::Lookup.
// ---------------------------------------------------------------------------

namespace
{
struct ClassInfo
{
    void* factory;
    int size;
    char name[44];
};
struct Entry
{
    const char* key;
    ClassInfo value;
};
struct Links
{
    u16 left, right, parent, color;
};
struct Node
{
    Links links;
    Entry data;
};
struct Tree
{
    bool (*less)(const Entry&, const Entry&);
    Node* nodes;
    s64 capacity, grow;
    u16 root;
};
struct ClassMap
{
    void* vtable;
    Tree tree;
};
extern "C" Links* GetLinks_1406BAB90(Tree*, u16);
extern "C" ClassInfo g_Result_142865BD8;

static FORCEINLINE u16 Find(Tree& tree, const Entry& key)
{
    u16 i = tree.root;
    while (i != 0xffff)
    {
        if (tree.less(key, tree.nodes[i].data))
            i = GetLinks_1406BAB90(&tree, i)->left;
        else if (tree.less(tree.nodes[i].data, key))
            i = GetLinks_1406BAB90(&tree, i)->right;
        else
            break;
    }
    return i;
}
}

// @decomp va=0x1405c5200 symbol=Lookup_1405C5200 status=cleaned name=CClassMap::Lookup subsys=client_entities
extern "C" DECOMP_NOINLINE const char* Lookup_1405C5200(ClassMap* map, const char* name)
{
    if (name)
    {
        Entry key;
        key.value.name[0] = 0;
        key.value.factory = nullptr;
        key.value.size = -1;
        key.key = name;
        u16 i = Find(map->tree, key);
        if (i != 0xffff)
        {
            g_Result_142865BD8 = map->tree.nodes[i].data.value;
            return g_Result_142865BD8.name;
        }
    }
    return nullptr;
}
