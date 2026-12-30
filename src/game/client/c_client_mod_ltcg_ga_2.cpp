// @decomp-flags /GA
// @decomp-ltcg
// @decomp-remove-flags /GT
// Consolidated Source Engine decompilation unit.
#include "tier1/utl_tree_ops.h"
#include "tier1/utl_tree_clear.h"
#include <intrin.h>
#include "tier0/platform.h"
#include "tier1/utl_tree_free_values.h"

// --- Merged from zqce_balance_tree_902ab0.cpp ---
namespace src_m0 {
// Client entities: red-black tree rebalance helper after node insertion.

namespace
{
using IdxT = u16;
using NodeT = UtlTree::RBNode<IdxT, 24>;
extern "C" NodeT* g_Nodes_142327DE8;
extern "C" u64 g_Root_142327E00;

struct Context {};

struct Nil
{
    IdxT left, right, parent, tag;
    Nil() { _ReadWriteBarrier(); left = right = parent = IdxT(-1); tag = 1; }
};

static DECOMP_NOINLINE NodeT* Links_1409015C0(Context, IdxT index)
{
    static Nil invalid;
    if (index == IdxT(-1))
        return reinterpret_cast<NodeT*>(&invalid);
    return &g_Nodes_142327DE8[index];
}

static DECOMP_NOINLINE void RotateLeft_140903340(Context, IdxT x)
{
    Context self;
    IdxT y = Links_1409015C0(self, x)->m_Right;
    auto& nodes = g_Nodes_142327DE8;
    nodes[x].m_Right = Links_1409015C0(self, y)->m_Left;
    if (Links_1409015C0(self, y)->m_Left != IdxT(-1))
        nodes[Links_1409015C0(self, y)->m_Left].m_Parent = x;
    if (y != IdxT(-1))
        nodes[y].m_Parent = Links_1409015C0(self, x)->m_Parent;
    if (IdxT(g_Root_142327E00) == x)
        *reinterpret_cast<IdxT*>(&g_Root_142327E00) = y;
    else if (Links_1409015C0(self, Links_1409015C0(self, x)->m_Parent)->m_Left == x)
        nodes[Links_1409015C0(self, x)->m_Parent].m_Left = y;
    else
        nodes[Links_1409015C0(self, x)->m_Parent].m_Right = y;
    nodes[y].m_Left = x;
    if (x != IdxT(-1))
        nodes[x].m_Parent = y;
}

static DECOMP_NOINLINE void RotateRight_140903490(Context, IdxT x)
{
    Context self;
    IdxT y = Links_1409015C0(self, x)->m_Left;
    auto& nodes = g_Nodes_142327DE8;
    nodes[x].m_Left = Links_1409015C0(self, y)->m_Right;
    if (Links_1409015C0(self, y)->m_Right != IdxT(-1))
        nodes[Links_1409015C0(self, y)->m_Right].m_Parent = x;
    if (y != IdxT(-1))
        nodes[y].m_Parent = Links_1409015C0(self, x)->m_Parent;
    if (IdxT(g_Root_142327E00) == x)
        *reinterpret_cast<IdxT*>(&g_Root_142327E00) = y;
    else if (Links_1409015C0(self, Links_1409015C0(self, x)->m_Parent)->m_Right == x)
        nodes[Links_1409015C0(self, x)->m_Parent].m_Right = y;
    else
        nodes[Links_1409015C0(self, x)->m_Parent].m_Left = y;
    nodes[y].m_Right = x;
    if (x != IdxT(-1))
        nodes[x].m_Parent = y;
}
}

// @decomp va=0x140902ab0 symbol=BalanceTree_140902AB0 status=cleaned name=BalanceTree subsys=client_entities
extern "C" DECOMP_NOINLINE void BalanceTree_140902AB0(void*, IdxT elem)
{
    Context self;
    while (elem != IdxT(g_Root_142327E00) && Links_1409015C0(self, Links_1409015C0(self, elem)->m_Parent)->m_Tag == 0)
    {
        IdxT parent = Links_1409015C0(self, elem)->m_Parent;
        IdxT grandparent = Links_1409015C0(self, parent)->m_Parent;
        IdxT gpLeft = Links_1409015C0(self, Links_1409015C0(self, parent)->m_Parent)->m_Left;
        if (gpLeft == parent)
        {
            IdxT uncle = Links_1409015C0(self, grandparent)->m_Right;
            if (Links_1409015C0(self, uncle)->m_Tag == 0)
            {
                g_Nodes_142327DE8[parent].m_Tag = 1;
                g_Nodes_142327DE8[uncle].m_Tag = 1;
                g_Nodes_142327DE8[grandparent].m_Tag = 0;
                elem = grandparent;
            }
            else
            {
                if (Links_1409015C0(self, Links_1409015C0(self, elem)->m_Parent)->m_Right == elem)
                {
                    elem = parent;
                    RotateLeft_140903340(self, elem);
                    parent = Links_1409015C0(self, elem)->m_Parent;
                    grandparent = Links_1409015C0(self, parent)->m_Parent;
                }
                g_Nodes_142327DE8[parent].m_Tag = 1;
                g_Nodes_142327DE8[grandparent].m_Tag = 0;
                RotateRight_140903490(self, grandparent);
            }
        }
        else
        {
            IdxT uncle = Links_1409015C0(self, grandparent)->m_Left;
            if (Links_1409015C0(self, uncle)->m_Tag == 0)
            {
                g_Nodes_142327DE8[parent].m_Tag = 1;
                g_Nodes_142327DE8[uncle].m_Tag = 1;
                g_Nodes_142327DE8[grandparent].m_Tag = 0;
                elem = grandparent;
            }
            else
            {
                if (Links_1409015C0(self, Links_1409015C0(self, elem)->m_Parent)->m_Left == elem)
                {
                    elem = parent;
                    RotateRight_140903490(self, elem);
                    parent = Links_1409015C0(self, elem)->m_Parent;
                    grandparent = Links_1409015C0(self, parent)->m_Parent;
                }
                g_Nodes_142327DE8[parent].m_Tag = 1;
                g_Nodes_142327DE8[grandparent].m_Tag = 0;
                RotateLeft_140903340(self, grandparent);
            }
        }
    }
    g_Nodes_142327DE8[IdxT(g_Root_142327E00)].m_Tag = 1;
}
} // namespace src_m0

// --- Merged from zqce_model_clear.cpp ---
namespace src_m1 {
// Client entities: clears all active ModelFX tree nodes and groups.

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
} // namespace src_m1

// --- Merged from zqce_purge_tree_8fea10.cpp ---
namespace src_m2 {
// Client entities: purges all nodes from a client CUtlRBTree.

namespace
{
using namespace TreeValueCleanup;
using Index = u16;
using TreeType = UtlTree::CUtlRBTree<Index, 24>;
using Node = UtlTree::RBNode<Index, 24>;

static DECOMP_NOINLINE Node* TreeLinks_1409015C0(TreeType*, Index);
template<TreeType& tree, void (*Clear)()>
static FORCEINLINE void FreeGlobalValues()
{
    constexpr Index invalid = Index(-1);
    u64 rootAndCount = *reinterpret_cast<volatile u64*>(&tree.m_Root);
    Index i = u16(rootAndCount);
    while (TreeLinks_1409015C0(nullptr, i)->m_Left != invalid)
        i = TreeLinks_1409015C0(nullptr, i)->m_Left;

    while (i != invalid)
    {
        struct Cursor { Index index; } next;
        IMemAlloc* alloc = g_pMemAlloc;
        if (!alloc)
        {
            alloc = Bootstrap();
            g_pMemAlloc = alloc;
        }
        alloc->Free(*reinterpret_cast<void**>(tree.m_pElements[i].m_pad));
        if (TreeLinks_1409015C0(nullptr, i)->m_Right != invalid)
        {
            next.index = TreeLinks_1409015C0(nullptr, i)->m_Right;
            while (TreeLinks_1409015C0(nullptr, next.index)->m_Left != invalid)
                next.index = TreeLinks_1409015C0(nullptr, next.index)->m_Left;
        }
        else
        {
            Index parent = TreeLinks_1409015C0(nullptr, i)->m_Parent;
            while (TreeLinks_1409015C0(nullptr, TreeLinks_1409015C0(nullptr, i)->m_Parent)->m_Right == i)
            {
                i = parent;
                if (parent == invalid)
                    break;
                parent = TreeLinks_1409015C0(nullptr, i)->m_Parent;
            }
            next.index = parent;
        }
        i = next.index;
    }
    Clear();
}

extern "C" TreeType g_Tree_142327DE0;
extern "C" void TreeClear_140900000();

static DECOMP_NOINLINE Node* TreeLinks_1409015C0(TreeType*, Index index)
{
    struct Invalid
    {
        Index left, right, parent, tag;
        Invalid() { _ReadWriteBarrier(); left = right = parent = 0xffff; tag = 1; }
    };
    static Invalid nil;
    if (index != 0xffff)
        return &g_Tree_142327DE0.m_pElements[index];
    return reinterpret_cast<Node*>(&nil);
}

}

// @decomp va=0x1408fea10 symbol=PurgeTree_1408FEA10 status=cleaned name=PurgeTree subsys=client_entities
extern "C" DECOMP_NOINLINE void PurgeTree_1408FEA10()
{
    FreeGlobalValues<g_Tree_142327DE0, TreeClear_140900000>();
}

// @decomp va=0x1408e3b70 size=197 symbol=FindWeaponInfo_1408E3B70 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE void* FindWeaponInfo_1408E3B70(const char* name)
{
    if (name != nullptr)
    {
        TreeType& tree = g_Tree_142327DE0;
        struct Key
        {
            const char* name;
            void* info;
        } key;
        key.name = name;

        u16 index = tree.m_Root;
        while (index != 0xffff)
        {
            if (tree.m_LessFunc(&key, tree.m_pElements[index].m_pad))
                index = TreeLinks_1409015C0(&tree, index)->m_Left;
            else if (tree.m_LessFunc(tree.m_pElements[index].m_pad, &key))
                index = TreeLinks_1409015C0(&tree, index)->m_Right;
            else
                break;
        }
        if (index != 0xffff)
            return *reinterpret_cast<void**>(tree.m_pElements[index].m_pad + 8);
    }
    return nullptr;
}

// @decomp va=0x140900000 size=201 symbol=TreeClear_140900000 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE void TreeClear_140900000()
{
    UtlTree::Clear<24, g_Tree_142327DE0>(
        [](TreeType* tree, u16 i) { return TreeLinks_1409015C0(tree, i); },
        [](TreeType*, u16) {});
}
} // namespace src_m2

// --- Merged from zqsclient_cached_keyvalues.cpp ---
namespace src_m3 {
namespace
{
struct KeyValues
{
    u32 index : 24;
    u32 symbolLow : 8;
    u32 padding;
    void* values[3];
    u64 extra;
    union { u32 type; struct { u16 flags, symbolHigh; }; };
    KeyValues* next;
    KeyValues* children;
    KeyValues* chain;
    void* reserved;
};
static_assert(sizeof(KeyValues) == 0x50, "KeyValues layout");

struct KeySystem
{
    struct Table
    {
        void* reserved0;
        KeyValues* (*Allocate)(KeySystem*, size_t);
        void* reserved1[8];
        int (*Intern)(KeySystem*, int*, const char*, bool);
    }* table;
};

struct Entry
{
    const char* name;
    KeyValues* values;
};
struct Node
{
    int left, right, parent, color;
    Entry data;
};

extern "C" KeySystem g_System_141F105C0;
extern "C" byte* g_FileSystem_14D4ECC48;
extern "C" bool LoadFile_140473670(KeyValues*, void*, const char*, const char*, void*);
extern "C" const char* CopyString_1401B3310(const char*);
extern "C" bool (*g_Less_1422D3B30)(const Entry*, const Entry*);
extern "C" Node* g_Nodes_1422D3B38;
extern "C" int g_Root_1422D3B50;
extern "C" int g_Count_1422D3B54;
extern "C" int NewTreeNode_140711C80();
extern "C" void BalanceRegistry(int);

static DECOMP_NOINLINE Node* TreeLinks_140711E40(void*, int index)
{
    struct Sentinel
    {
        int left, right, parent, color;
        Sentinel()
        {
            _mm_storeu_si128(reinterpret_cast<__m128i*>(this), _mm_setr_epi32(-1, -1, -1, 1));
        }
    };
    static Sentinel nil;
    return index == -1 ? reinterpret_cast<Node*>(&nil) : &g_Nodes_1422D3B38[index];
}

static DECOMP_NOINLINE void BalanceTree_140712EE0(void*, int index)
{
    BalanceRegistry(index);
}
}

extern "C" __declspec(dllexport) void BalanceKeyValuesRegistry(int index)
{
    BalanceTree_140712EE0(nullptr, index);
}

// @decomp va=0x1406e1330 symbol=LoadCachedKeyValues_1406E1330 status=cleaned name=sub_1406e1330 subsys=client_entities
extern "C" KeyValues* LoadCachedKeyValues_1406E1330(const char* filename)
{
    constexpr int invalid = -1;
    Entry key;
    if (filename)
    {
        auto index = g_Root_1422D3B50;
        key.name = filename;
        if (index != invalid)
        {
            do
            {
                if (g_Less_1422D3B30(&key, &g_Nodes_1422D3B38[index].data))
                {
                    index = TreeLinks_140711E40(nullptr, index)->left;
                    continue;
                }
                if (!g_Less_1422D3B30(&g_Nodes_1422D3B38[index].data, &key))
                    break;
                index = TreeLinks_140711E40(nullptr, index)->right;
            } while (index != invalid);

            if (index != invalid)
                return g_Nodes_1422D3B38[index].data.values;
        }
    }

    auto* values = g_System_141F105C0.table->Allocate(&g_System_141F105C0, sizeof(KeyValues));
    if (values)
    {
        values->index = 0;
        values->symbolLow = 0;
        values->type = 0;
        values->children = nullptr;
        values->next = nullptr;
        values->chain = nullptr;
        values->values[0] = nullptr;
        values->values[1] = nullptr;
        values->values[2] = nullptr;
        int index = invalid;
        const int symbol = g_System_141F105C0.table->Intern(&g_System_141F105C0, &index, filename, true);
        values->index = index;
        values->symbolLow = symbol;
        values->symbolHigh = symbol >> 8;
    }
    else
    {
        values = nullptr;
        _ReadWriteBarrier();
    }

    byte* fs = g_FileSystem_14D4ECC48;
    byte* fileInterface = reinterpret_cast<byte*>(reinterpret_cast<u64>(fs) + 8);
    if (!fs)
    {
        u64 result;
        _addcarry_u64(0, 0, 0, &result);
        fileInterface = reinterpret_cast<byte*>(result);
    }
    LoadFile_140473670(values, fileInterface, filename, nullptr, nullptr);
    key.name = CopyString_1401B3310(filename);
    key.values = values;

    int index = g_Root_1422D3B50;
    int parent = invalid;
    bool left = false;
    while (index != invalid)
    {
        parent = index;
        if (g_Less_1422D3B30(&key, &g_Nodes_1422D3B38[index].data))
        {
            left = true;
            index = TreeLinks_140711E40(nullptr, index)->left;
        }
        else
        {
            left = false;
            index = TreeLinks_140711E40(nullptr, index)->right;
        }
    }

    const int addedIndex = NewTreeNode_140711C80();
    Node* allocation = g_Nodes_1422D3B38;
    _ReadWriteBarrier();
    const s64 added = addedIndex;
    Node& node = allocation[added];
    node.color = 0;
    node.parent = parent;
    *reinterpret_cast<u64*>(&node.left) = ~0ull;
    if (parent != invalid)
    {
        Node& previous = static_cast<Node* volatile&>(g_Nodes_1422D3B38)[parent];
        if (left)
            previous.left = added;
        else
            previous.right = added;
    }
    else
        g_Root_1422D3B50 = added;
    BalanceTree_140712EE0(nullptr, added);
    u64 result;
    _addcarry_u64(0, reinterpret_cast<u64>(values), 0, &result);
    ++g_Count_1422D3B54;
    g_Nodes_1422D3B38[added].data.name = key.name;
    g_Nodes_1422D3B38[added].data.values = key.values;
    return reinterpret_cast<KeyValues*>(result);
}
} // namespace src_m3
