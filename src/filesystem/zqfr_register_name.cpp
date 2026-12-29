// Material system: interns a name in the material registry table.
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Links { int left, right, parent, color; };
struct Node { Links links; u16 symbol; };
struct Tree
{
    bool (*Less)(const u16&, const u16&);
    Node* nodes;
    byte padding[16];
    int root;
    int count;
};
struct Registry { byte reserved[0x30]; Tree names; };

union SymbolLock
{
    struct { volatile long state; u32 thread; };
    u64 value;
};
struct SymbolTable
{
    byte reserved[0x60];
    SymbolLock lock;
};

extern "C" {
__declspec(dllimport) u32 GetCurrentThreadId();
void InitializeSymbols_14047FDC0();
extern SymbolTable* g_SymbolTable_14D40E7D0;
void AcquireSymbolLock_1404630A0(SymbolLock*);
void InternName_140480280(SymbolTable*, u16*, const char*);
Links* TreeLinks_1403B3190(Tree*, int);
int AllocateNode_1403CBB80(Tree*);
void Rebalance_1403CBD90(Tree*, int);
}

static FORCEINLINE u16 Intern(const char* name)
{
    InitializeSymbols_14047FDC0();
    auto table = g_SymbolTable_14D40E7D0;
    auto& lock = table->lock;
    if (!(lock.state & 0x10000) && !_InterlockedCompareExchange(&lock.state, 0x10000, 0))
        lock.thread = GetCurrentThreadId();
    else
        AcquireSymbolLock_1404630A0(&lock);
    struct Guard
    {
        SymbolLock& lock;
        ~Guard() { lock.value = 0; }
    } guard{lock};
    u16 symbol;
    InternName_140480280(table, &symbol, name);
    return symbol;
}
}

// @decomp va=0x1403b6d30 symbol=RegisterName_1403B6D30 status=cleaned name=RegisterName subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool RegisterName_1403B6D30(Registry* self, const char* name)
{
    u16 item = 0xffff;
    item = Intern(name);
    Tree* tree = &self->names;
    int current = tree->root;
    while (current != -1)
    {
        if (tree->Less(item, tree->nodes[current].symbol))
            current = TreeLinks_1403B3190(tree, current)->left;
        else if (tree->Less(tree->nodes[current].symbol, item))
            current = TreeLinks_1403B3190(tree, current)->right;
        else
            break;
    }
    if (current != -1)
        return false;

    current = tree->root;
    int parent = -1;
    bool left = false;
    while (current != -1)
    {
        parent = current;
        bool less = tree->Less(item, tree->nodes[current].symbol);
        auto links = TreeLinks_1403B3190(tree, current);
        if (less)
        {
            current = links->left;
            left = true;
        }
        else
        {
            current = links->right;
            left = false;
        }
    }

    int index = AllocateNode_1403CBB80(tree);
    auto& links = tree->nodes[index].links;
    links.parent = parent;
    links.left = links.right = -1;
    links.color = 0;
    if (parent != -1)
    {
        auto nodes = tree->nodes;
        if (left)
            nodes[parent].links.left = index;
        else
            nodes[parent].links.right = index;
    }
    else
        tree->root = index;
    Rebalance_1403CBD90(tree, index);
    ++tree->count;
    u64 addr;
    _addcarry_u64(0, u64(tree->nodes), 0, &addr);
    reinterpret_cast<Node*>(addr)[index].symbol = item;
    return true;
}
