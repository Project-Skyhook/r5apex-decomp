#include "tier0/pointer_bits.h"
// @decomp-ltcg
// @decomp-remove-flags /GT
// @decomp-flags /GA
#include "tier0/memalloc.h"
#include <intrin.h>
#include <string.h>

namespace
{
using IdxT = int;
struct Cursor
{
    const char* name;
    void* handle;
};
struct Links
{
    int m_Left, m_Right, m_Parent, m_Tag;
};
struct NodeT : Links
{
    Cursor cursor;
};
static_assert(sizeof(NodeT) == 32, "Cursor tree node size");
struct TreeState { int root; unsigned count; };
extern "C" NodeT* g_Nodes_141F0B0D8;
extern "C" TreeState g_State_141F0B0F0;

struct Context {};

struct Nil : Links
{
    Nil()
    {
        _ReadWriteBarrier();
        m_Left = m_Right = m_Parent = -1;
        m_Tag = 1;
    }
};

static DECOMP_NOINLINE Links* Links_14053C220(Context, IdxT index)
{
    static Nil invalid;
    if (index == IdxT(-1))
        return &invalid;
    return &g_Nodes_141F0B0D8[index];
}

static DECOMP_NOINLINE void RotateLeft_14053C490(Context, IdxT x)
{
    Context self;
    IdxT y = Links_14053C220(self, x)->m_Right;
    auto& nodes = g_Nodes_141F0B0D8;
    nodes[x].m_Right = Links_14053C220(self, y)->m_Left;
    if (Links_14053C220(self, y)->m_Left != IdxT(-1))
        nodes[Links_14053C220(self, y)->m_Left].m_Parent = x;
    if (y != IdxT(-1))
        nodes[y].m_Parent = Links_14053C220(self, x)->m_Parent;
    if (g_State_141F0B0F0.root == x)
        g_State_141F0B0F0.root = y;
    else if (Links_14053C220(self, Links_14053C220(self, x)->m_Parent)->m_Left == x)
        nodes[Links_14053C220(self, x)->m_Parent].m_Left = y;
    else
        nodes[Links_14053C220(self, x)->m_Parent].m_Right = y;
    nodes[y].m_Left = x;
    if (x != IdxT(-1))
        nodes[x].m_Parent = y;
}

static DECOMP_NOINLINE void RotateRight_14053C5B0(Context, IdxT x)
{
    Context self;
    IdxT y = Links_14053C220(self, x)->m_Left;
    auto& nodes = g_Nodes_141F0B0D8;
    nodes[x].m_Left = Links_14053C220(self, y)->m_Right;
    if (Links_14053C220(self, y)->m_Right != IdxT(-1))
        nodes[Links_14053C220(self, y)->m_Right].m_Parent = x;
    if (y != IdxT(-1))
        nodes[y].m_Parent = Links_14053C220(self, x)->m_Parent;
    if (g_State_141F0B0F0.root == x)
        g_State_141F0B0F0.root = y;
    else if (Links_14053C220(self, Links_14053C220(self, x)->m_Parent)->m_Right == x)
        nodes[Links_14053C220(self, x)->m_Parent].m_Right = y;
    else
        nodes[Links_14053C220(self, x)->m_Parent].m_Left = y;
    nodes[y].m_Right = x;
    if (x != IdxT(-1))
        nodes[x].m_Parent = y;
}
}

static DECOMP_NOINLINE void BalanceTree_14053C2A0(Context, IdxT elem)
{
    Context self;
    while (elem != g_State_141F0B0F0.root && Links_14053C220(self, Links_14053C220(self, elem)->m_Parent)->m_Tag == 0)
    {
        IdxT parent = Links_14053C220(self, elem)->m_Parent;
        IdxT grandparent = Links_14053C220(self, parent)->m_Parent;
        IdxT gpLeft = Links_14053C220(self, Links_14053C220(self, parent)->m_Parent)->m_Left;
        if (gpLeft == parent)
        {
            IdxT uncle = Links_14053C220(self, grandparent)->m_Right;
            if (Links_14053C220(self, uncle)->m_Tag == 0)
            {
                g_Nodes_141F0B0D8[parent].m_Tag = 1;
                g_Nodes_141F0B0D8[uncle].m_Tag = 1;
                g_Nodes_141F0B0D8[grandparent].m_Tag = 0;
                elem = grandparent;
            }
            else
            {
                if (Links_14053C220(self, Links_14053C220(self, elem)->m_Parent)->m_Right == elem)
                {
                    elem = parent;
                    RotateLeft_14053C490(self, elem);
                    parent = Links_14053C220(self, elem)->m_Parent;
                    grandparent = Links_14053C220(self, parent)->m_Parent;
                }
                g_Nodes_141F0B0D8[parent].m_Tag = 1;
                g_Nodes_141F0B0D8[grandparent].m_Tag = 0;
                RotateRight_14053C5B0(self, grandparent);
            }
        }
        else
        {
            IdxT uncle = Links_14053C220(self, grandparent)->m_Left;
            if (Links_14053C220(self, uncle)->m_Tag == 0)
            {
                g_Nodes_141F0B0D8[parent].m_Tag = 1;
                g_Nodes_141F0B0D8[uncle].m_Tag = 1;
                g_Nodes_141F0B0D8[grandparent].m_Tag = 0;
                elem = grandparent;
            }
            else
            {
                if (Links_14053C220(self, Links_14053C220(self, elem)->m_Parent)->m_Left == elem)
                {
                    elem = parent;
                    RotateRight_14053C5B0(self, elem);
                    parent = Links_14053C220(self, elem)->m_Parent;
                    grandparent = Links_14053C220(self, parent)->m_Parent;
                }
                g_Nodes_141F0B0D8[parent].m_Tag = 1;
                g_Nodes_141F0B0D8[grandparent].m_Tag = 0;
                RotateLeft_14053C490(self, grandparent);
            }
        }
    }
    g_Nodes_141F0B0D8[g_State_141F0B0F0.root].m_Tag = 1;
}

namespace
{
struct ContextSystem
{
    struct Table
    {
        void* pad[34];
        void* (*Create)(ContextSystem*, const char*, const char*);
    }* methods;
};
extern "C" ContextSystem* context_14D40B380;
extern "C" bool (*Less_141F0B0D0)(const char* const*, const char* const*);
extern "C" int AllocTreeNode_14053C050();
extern "C" char* Copy_1411BD6D0(char*, const char*, size_t);
extern "C" void NormalizeCase_1411C1878(char*);
static FORCEINLINE Cursor* At(int i)
{
    return &g_Nodes_141F0B0D8[i].cursor;
}
}

// @decomp va=0x14053bb20 symbol=Surface_Cursor_14053BB20 status=cleaned name=vgui::Surface::CreateCursorFromFile subsys=vgui_and_input
extern "C" DECOMP_NOINLINE unsigned Surface_Cursor_14053BB20(void*, const char* name, const char* pathID)
{
    char path[512];
    Copy_1411BD6D0(path, name, sizeof(path));
    path[511] = 0;
    NormalizeCase_1411C1878(path);
    for (auto c = path; *c; ++c)
    {
        if (*c == '/' || *c == '\\')
            *c = '\\';
    }
    Context tree;
    // Cursor ordering uses only the path. Create the handle on a cache miss.
    Cursor key;
    key.name = path;
    int index = g_State_141F0B0F0.root;
    while (index != -1)
    {
        if (Less_141F0B0D0(&key.name, &At(index)->name))
            index = Links_14053C220(tree, index)->m_Left;
        else if (Less_141F0B0D0(&At(index)->name, &key.name))
            index = Links_14053C220(tree, index)->m_Right;
        else
            break;
    }
    if (index == -1)
    {
        auto cursor = context_14D40B380->methods->Create(context_14D40B380, path, pathID);
        size_t length = strlen(path);
        auto copy = static_cast<char*>(MemAlloc_Get()->AllocImpl(length + 1));
        if (copy)
            strcpy(copy, path);
        key.name = copy;
        key.handle = cursor;
        int parent = -1;
        bool left = false;
        index = g_State_141F0B0F0.root;
        while (index != -1)
        {
            parent = index;
            if (Less_141F0B0D0(&key.name, &At(index)->name))
            {
                left = true;
                index = Links_14053C220(tree, index)->m_Left;
            }
            else
            {
                left = false;
                index = Links_14053C220(tree, index)->m_Right;
            }
        }
        index = AllocTreeNode_14053C050();
        NodeT* nodes = PointerOps::ThroughCarry(g_Nodes_141F0B0D8);
        auto& node = PointerOps::ThroughCarry(nodes)[index];
        node.m_Parent = _mm_cvtsi128_si32(_mm_cvtsi32_si128(parent));
        node.m_Left = node.m_Right = -1;
        node.m_Tag = 0;
        if (parent != -1)
        {
            if (left)
                g_Nodes_141F0B0D8[parent].m_Left = index;
            else
                g_Nodes_141F0B0D8[parent].m_Right = index;
        }
        else
        {
            g_State_141F0B0F0.root = index;
        }
        BalanceTree_14053C2A0(tree, index);
        ++g_State_141F0B0F0.count;
        auto dest = At(index);
        dest->name = key.name;
        dest->handle = key.handle;
    }
    return unsigned(index) | 0x80000000u;
}
