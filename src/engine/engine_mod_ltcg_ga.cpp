// @decomp-flags /GA
// @decomp-ltcg
// @decomp-remove-flags /GT
// Consolidated Source Engine decompilation unit.
#include "tier1/utl_tree_ops.h"
#include <intrin.h>
#include "tier0/platform.h"
#include <cstring>

// --- Merged from zqec_balance.cpp ---
namespace src_m0 {
// Engine core: red-black tree rebalance helper after node insertion.

namespace
{
using IdxT = int;
using NodeT = UtlTree::RBNode<IdxT, 32>;
extern "C" NodeT* g_Nodes_14173CB98;
extern "C" u64 g_Root_14173CBB0;

struct Context {};

struct Nil
{
    IdxT left, right, parent, tag;
    Nil() { _ReadWriteBarrier(); left = right = parent = IdxT(-1); tag = 1; }
};

static DECOMP_NOINLINE NodeT* Links_14026E7C0(Context, IdxT index)
{
    static Nil invalid;
    if (index == IdxT(-1))
        return reinterpret_cast<NodeT*>(&invalid);
    return &g_Nodes_14173CB98[index];
}

static DECOMP_NOINLINE void RotateLeft_14026FE90(Context, IdxT x)
{
    Context self;
    IdxT y = Links_14026E7C0(self, x)->m_Right;
    auto& nodes = g_Nodes_14173CB98;
    nodes[x].m_Right = Links_14026E7C0(self, y)->m_Left;
    if (Links_14026E7C0(self, y)->m_Left != IdxT(-1))
        nodes[Links_14026E7C0(self, y)->m_Left].m_Parent = x;
    if (y != IdxT(-1))
        nodes[y].m_Parent = Links_14026E7C0(self, x)->m_Parent;
    if (IdxT(g_Root_14173CBB0) == x)
        *reinterpret_cast<IdxT*>(&g_Root_14173CBB0) = y;
    else if (Links_14026E7C0(self, Links_14026E7C0(self, x)->m_Parent)->m_Left == x)
        nodes[Links_14026E7C0(self, x)->m_Parent].m_Left = y;
    else
        nodes[Links_14026E7C0(self, x)->m_Parent].m_Right = y;
    nodes[y].m_Left = x;
    if (x != IdxT(-1))
        nodes[x].m_Parent = y;
}

static DECOMP_NOINLINE void RotateRight_14026FFB0(Context, IdxT x)
{
    Context self;
    IdxT y = Links_14026E7C0(self, x)->m_Left;
    auto& nodes = g_Nodes_14173CB98;
    nodes[x].m_Left = Links_14026E7C0(self, y)->m_Right;
    if (Links_14026E7C0(self, y)->m_Right != IdxT(-1))
        nodes[Links_14026E7C0(self, y)->m_Right].m_Parent = x;
    if (y != IdxT(-1))
        nodes[y].m_Parent = Links_14026E7C0(self, x)->m_Parent;
    if (IdxT(g_Root_14173CBB0) == x)
        *reinterpret_cast<IdxT*>(&g_Root_14173CBB0) = y;
    else if (Links_14026E7C0(self, Links_14026E7C0(self, x)->m_Parent)->m_Right == x)
        nodes[Links_14026E7C0(self, x)->m_Parent].m_Right = y;
    else
        nodes[Links_14026E7C0(self, x)->m_Parent].m_Left = y;
    nodes[y].m_Right = x;
    if (x != IdxT(-1))
        nodes[x].m_Parent = y;
}
}

// @decomp va=0x14026f560 symbol=BalanceTree_14026F560 status=cleaned name=BalanceEngineTree subsys=engine_core
extern "C" DECOMP_NOINLINE void BalanceTree_14026F560(void*, IdxT elem)
{
    Context self;
    while (elem != IdxT(g_Root_14173CBB0) && Links_14026E7C0(self, Links_14026E7C0(self, elem)->m_Parent)->m_Tag == 0)
    {
        IdxT parent = Links_14026E7C0(self, elem)->m_Parent;
        IdxT grandparent = Links_14026E7C0(self, parent)->m_Parent;
        IdxT gpLeft = Links_14026E7C0(self, Links_14026E7C0(self, parent)->m_Parent)->m_Left;
        if (gpLeft == parent)
        {
            IdxT uncle = Links_14026E7C0(self, grandparent)->m_Right;
            if (Links_14026E7C0(self, uncle)->m_Tag == 0)
            {
                g_Nodes_14173CB98[parent].m_Tag = 1;
                g_Nodes_14173CB98[uncle].m_Tag = 1;
                g_Nodes_14173CB98[grandparent].m_Tag = 0;
                elem = grandparent;
            }
            else
            {
                if (Links_14026E7C0(self, Links_14026E7C0(self, elem)->m_Parent)->m_Right == elem)
                {
                    elem = parent;
                    RotateLeft_14026FE90(self, elem);
                    parent = Links_14026E7C0(self, elem)->m_Parent;
                    grandparent = Links_14026E7C0(self, parent)->m_Parent;
                }
                g_Nodes_14173CB98[parent].m_Tag = 1;
                g_Nodes_14173CB98[grandparent].m_Tag = 0;
                RotateRight_14026FFB0(self, grandparent);
            }
        }
        else
        {
            IdxT uncle = Links_14026E7C0(self, grandparent)->m_Left;
            if (Links_14026E7C0(self, uncle)->m_Tag == 0)
            {
                g_Nodes_14173CB98[parent].m_Tag = 1;
                g_Nodes_14173CB98[uncle].m_Tag = 1;
                g_Nodes_14173CB98[grandparent].m_Tag = 0;
                elem = grandparent;
            }
            else
            {
                if (Links_14026E7C0(self, Links_14026E7C0(self, elem)->m_Parent)->m_Left == elem)
                {
                    elem = parent;
                    RotateRight_14026FFB0(self, elem);
                    parent = Links_14026E7C0(self, elem)->m_Parent;
                    grandparent = Links_14026E7C0(self, parent)->m_Parent;
                }
                g_Nodes_14173CB98[parent].m_Tag = 1;
                g_Nodes_14173CB98[grandparent].m_Tag = 0;
                RotateLeft_14026FE90(self, grandparent);
            }
        }
    }
    g_Nodes_14173CB98[IdxT(g_Root_14173CBB0)].m_Tag = 1;
}
} // namespace src_m0

// --- Merged from zqec_copy61.cpp ---
namespace src_m1 {
namespace
{
struct Node
{
    int left, right, parent, tag;
    const char* path;
    int state;
};
extern "C"
{
extern Node* g_Maps_14173CB98;
extern unsigned g_Capacity_14173CBA0;
extern int g_Count_14173CBB4, g_Last_14173CBBC;
const char* Search_14047C870(const char*, const char*);
void Copy_1411BD6D0(char*, const char*, size_t);
static DECOMP_NOINLINE Node* Links_14026E7C0(void*, int index)
{
    struct Nil : Node
    {
        Nil() { _ReadWriteBarrier(); left = right = parent = -1; tag = 1; }
    };
    static Nil invalid;
    return index == -1 ? &invalid : &g_Maps_14173CB98[index];
}
}
static FORCEINLINE bool Valid(int i)
{
    return unsigned(i) < g_Capacity_14173CBA0 && i <= g_Last_14173CBBC && Links_14026E7C0(nullptr, i)->left != i;
}
}

// @decomp va=0x14023e020 symbol=CopyMaps_14023E020 status=cleaned name=sub_14023e020 subsys=engine_core
extern "C" DECOMP_NOINLINE int CopyMaps_14023E020(const char* filter, bool twice, bool verbose, int max, int size, char (*out)[128])
{
    size_t len = 0;
    if (filter && *filter)
        len = strlen(filter);
    int found = 0;
    s64 position = 0;
    for (int pass = twice; pass >= 0; --pass)
    {
        if (position >= max)
            break;
        for (int i = 0; i < g_Count_14173CBB4; ++i)
        {
            if (position >= max)
                break;
            const char* path = Valid(i) ? g_Maps_14173CB98[i].path : "Invalid!!!";
            int state = Valid(i) ? g_Maps_14173CB98[i].state : 0;
            if (len && !Search_14047C870(path + 5, filter))
                continue;
            if (verbose)
            {
                char prefix[32];
                prefix[0] = 0;
                switch (state)
                {
                case 0:
                    Copy_1411BD6D0(prefix, "OUTDATED:  ", sizeof(prefix));
                    break;
                case 1:
                    Copy_1411BD6D0(prefix, "PENDING:  ", sizeof(prefix));
                    break;
                }
            }
            if (!state)
                continue;
            char* dest = out[position];
            if (size)
            {
                ptrdiff_t n = size;
                Copy_1411BD6D0(dest, path + 5, n);
                if (n > 0)
                    dest[n - 1] = 0;
            }
            ++found;
            ++position;
        }
    }
    return found;
}
} // namespace src_m1

// --- Merged from zqec_list61.cpp ---
namespace src_m2 {
namespace
{
struct Node
{
    int left, right, parent, tag;
    const char* path;
    int state;
};
struct Cmd
{
    int source, count;
    s64 offset;
    char text[1024];
    const char* args[64];
};
extern "C"
{
extern Node* g_Maps_14173CB98;
extern unsigned g_Capacity_14173CBA0;
extern int g_Count_14173CBB4, g_Last_14173CBBC;
const char* Search_14047C870(const char*, const char*);
void Copy_1411BD6D0(char*, const char*, size_t);
int Count_14023DEA0(const char*, bool, int*);
static DECOMP_NOINLINE Node* Links_14026E7C0(void*, int index)
{
    struct Nil : Node
    {
        Nil() { _ReadWriteBarrier(); left = right = parent = -1; tag = 1; }
    };
    static Nil invalid;
    return index == -1 ? &invalid : &g_Maps_14173CB98[index];
}
}
static FORCEINLINE bool Valid(int i)
{
    return unsigned(i) < g_Capacity_14173CBA0 && i <= g_Last_14173CBBC && Links_14026E7C0(nullptr, i)->left != i;
}
}

// @decomp va=0x14023e490 symbol=ListMaps_14023E490 status=cleaned name=sub_14023e490 subsys=engine_core
extern "C" DECOMP_NOINLINE void ListMaps_14023E490(Cmd* cmd)
{
    const char* filter = nullptr;
    if (cmd->count != 2 && cmd->count != 3)
        return;
    if (cmd->count == 2)
    {
        filter = cmd->args[1];
        if (!filter || !*filter)
            return;
        if (*filter == '*')
            filter = nullptr;
    }
    int pass = 0;
    int max = Count_14023DEA0(filter, true, &pass);
    if (max <= 0)
        return;
    size_t len = 0;
    if (filter && *filter)
        len = strlen(filter);
    int found = 0;
    for (pass = 1; pass >= 0; --pass)
    {
        if (found >= max)
            break;
        for (int i = 0; i < g_Count_14173CBB4; ++i)
        {
            if (found >= max)
                break;
            const char* path = Valid(i) ? g_Maps_14173CB98[i].path : "Invalid!!!";
            int state = 0;
            if (Valid(i))
                state = g_Maps_14173CB98[i].state;
            if (len && !Search_14047C870(path + 5, filter))
                continue;
            char prefix[32];
            prefix[0] = 0;
            switch (state)
            {
            case 0:
                Copy_1411BD6D0(prefix, "OUTDATED:  ", sizeof(prefix));
                break;
            case 1:
                Copy_1411BD6D0(prefix, "PENDING:  ", sizeof(prefix));
                break;
            }
            if (state)
                ++found;
        }
    }
}
} // namespace src_m2
