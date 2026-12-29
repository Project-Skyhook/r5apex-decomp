// Server walk factories if present and walk factories.
#include "tier0/platform.h"

namespace EntityDictionary
{
struct Entry { const char* name; void* factory; };
struct Node { u16 left, right, parent, color; Entry entry; };
struct Tree
{
    bool (*less)(const Entry&, const Entry&);
    Node* nodes;
    s64 capacity, growth;
    u16 root;
};
struct Dictionary { void* methods; Tree tree; };
extern Dictionary* GetDictionary_140E36520();
extern Node* NodeAt_140E7FE60(Tree*, u16);

constexpr u16 invalid = 0xffff;

static FORCEINLINE u16 First(Tree* tree, u16 i)
{
    while (NodeAt_140E7FE60(tree, i)->left != invalid)
        i = NodeAt_140E7FE60(tree, i)->left;
    return i;
}

static FORCEINLINE u16 Next(Tree* tree, u16 i)
{
    if (NodeAt_140E7FE60(tree, i)->right != invalid)
        return First(tree, NodeAt_140E7FE60(tree, i)->right);
    u16 parent = NodeAt_140E7FE60(tree, i)->parent;
    while (NodeAt_140E7FE60(tree, NodeAt_140E7FE60(tree, i)->parent)->right == i)
    {
        i = parent;
        if (i == invalid)
            break;
        parent = NodeAt_140E7FE60(tree, i)->parent;
    }
    return parent;
}

static FORCEINLINE void Walk(Tree* tree)
{
    for (int i = First(tree, tree->root); i != invalid; i = Next(tree, i))
    {
    }
}
}
using namespace EntityDictionary;

// @decomp va=0x140e365f0 symbol=WalkFactoriesIfPresent_140E365F0 status=cleaned name=WalkFactoriesIfPresent subsys=server_and_world
extern "C" DECOMP_NOINLINE void WalkFactoriesIfPresent_140E365F0()
{
    Dictionary* dictionary = GetDictionary_140E36520();
    if (dictionary)
        Walk(&dictionary->tree);
}

// @decomp va=0x140e36730 symbol=WalkFactories_140E36730 status=cleaned name=WalkFactories subsys=server_and_world
extern "C" DECOMP_NOINLINE void WalkFactories_140E36730()
{
    Walk(&GetDictionary_140E36520()->tree);
}
