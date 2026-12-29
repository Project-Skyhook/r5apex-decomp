// Client entities: clears all active ModelFX tree nodes and groups.
// @decomp-ltcg
// @decomp-remove-flag /GT
// @decomp-flags /GA
#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct Node
{
    int left, right, parent, tag;
    const char* name;
    byte* data;
};
struct Tree
{
    void* less;
    Node* nodes;
    size_t capacity, grow;
    int root;
};
extern "C" Node* g_Nodes_1422C8CF8;
extern "C" int g_Root_1422C8D10;
extern "C" Node* Links_140711F50(Tree*, int);
struct Context {};

struct Nil
{
    int left, right, parent, tag;
    Nil() { _ReadWriteBarrier(); left = right = parent = int(-1); tag = 1; }
};

static DECOMP_NOINLINE Node* Links_1407121A0(Context, int index)
{
    static Nil invalid;
    if (index == int(-1))
        return reinterpret_cast<Node*>(&invalid);
    return &g_Nodes_1422C8CF8[index];
}


extern "C" void ClearGroup_14070A3F0(byte*);
extern "C" void ClearGroups_14070A5B0(Tree*);
extern "C" void ClearModels_14070A870();
extern "C" void* g_ModelSystem_14D415058;
extern "C" void* g_ModelCache_14D415130;
extern "C" bool g_Loaded_14D415088;

static FORCEINLINE int First(Tree* tree)
{
    int cur = tree->root;
    while (Links_140711F50(tree, cur)->left != -1)
        cur = Links_140711F50(tree, cur)->left;
    return cur;
}

static FORCEINLINE int Next(Tree* tree, int index)
{
    if (Links_140711F50(tree, index)->right != -1)
    {
        int cur = Links_140711F50(tree, index)->right;
        while (Links_140711F50(tree, cur)->left != -1)
            cur = Links_140711F50(tree, cur)->left;
        return cur;
    }
    int parent = Links_140711F50(tree, index)->parent;
    while (Links_140711F50(tree, Links_140711F50(tree, index)->parent)->right == index)
    {
        index = parent;
        if (parent == -1)
            break;
        parent = Links_140711F50(tree, parent)->parent;
    }
    return parent;
}

static FORCEINLINE int FirstModel()
{
    int cur = g_Root_1422C8D10;
    while (Links_1407121A0({}, cur)->left != -1)
        cur = Links_1407121A0({}, cur)->left;
    return cur;
}

static FORCEINLINE int NextModel(int index)
{
    if (Links_1407121A0({}, index)->right != -1)
    {
        int cur = Links_1407121A0({}, index)->right;
        while (Links_1407121A0({}, cur)->left != -1)
            cur = Links_1407121A0({}, cur)->left;
        return cur;
    }
    int parent = Links_1407121A0({}, index)->parent;
    while (Links_1407121A0({}, Links_1407121A0({}, index)->parent)->right == index)
    {
        index = parent;
        if (parent == -1)
            break;
        parent = Links_1407121A0({}, parent)->parent;
    }
    return parent;
}
}

// @decomp va=0x1406eab70 symbol=ModelFX_Clear_1406EAB70 status=cleaned name=ModelFX_Clear subsys=client_entities
extern "C" DECOMP_NOINLINE void ModelFX_Clear_1406EAB70()
{
    for (int i = FirstModel(); i != -1; i = NextModel(i))
    {
        Tree* groups = reinterpret_cast<Tree*>(g_Nodes_1422C8CF8[i].data + 8);
        for (int j = First(groups); j != -1; j = Next(groups, j))
            ClearGroup_14070A3F0(groups->nodes[j].data + 8);
        ClearGroups_14070A5B0(groups);
    }
    ClearModels_14070A870();
    g_ModelSystem_14D415058 = nullptr;
    g_ModelCache_14D415130 = nullptr;
    g_Loaded_14D415088 = false;
}
