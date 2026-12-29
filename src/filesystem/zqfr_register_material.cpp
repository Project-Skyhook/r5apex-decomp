// Material system: inserts a material entry into the material lookup tree.
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Material
{
    void** methods;
};

struct Record
{
    Material* material;
    u16 symbol;
    byte group;
    byte flags;
};

struct Links { u16 left, right, parent, color; };
struct Node { Links links; Record value; };
struct MaterialTree
{
    bool (*Less)(const Record&, const Record&);
    Node* nodes;
    byte padding[16];
    u16 root;
    u16 count;
    byte reserved[0x68 - 0x24];
    byte lock[40];
};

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
__declspec(dllimport) void EnterCriticalSection(void*);
__declspec(dllimport) void LeaveCriticalSection(void*);
__declspec(dllimport) u32 GetCurrentThreadId();
void InitializeSymbols_14047FDC0();
extern SymbolTable* g_SymbolTable_14D40E7D0;
void AcquireSymbolLock_1404630A0(SymbolLock*);
void InternName_140480280(SymbolTable*, u16*, const char*);
Links* TreeLinks_1403B2D20(MaterialTree*, u16);
u16 AllocateMaterialNode_1403B2B50(MaterialTree*);
void Tree_InsertRebalanceShort_1403B34C0(MaterialTree*, u16);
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
    u16 symbol;
    InternName_140480280(table, &symbol, name);
    lock.value = 0;
    return symbol;
}
}

// @decomp va=0x1403b20e0 symbol=RegisterMaterial_1403B20E0 status=cleaned name=RegisterMaterial subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void RegisterMaterial_1403B20E0(MaterialTree* tree, Material* material)
{
    struct Guard
    {
        void* lock;
        Guard(void* p) : lock(p) { EnterCriticalSection(lock); }
        ~Guard() { LeaveCriticalSection(lock); }
    } guard(tree->lock);

    Record item;
    item.symbol = 0xffff;
    item.material = material;
    item.symbol = Intern(reinterpret_cast<const char* (*)(Material*)>(material->methods[0])(material));
    item.group = reinterpret_cast<byte (*)(Material*)>(material->methods[1])(material);
    item.flags = reinterpret_cast<byte (*)(Material*)>(material->methods[0x4a0 / 8])(material);

    u16 current = tree->root;
    u16 parent = 0xffff;
    bool left = false;
    while (current != 0xffff)
    {
        parent = current;
        bool less = tree->Less(item, tree->nodes[current].value);
        auto links = TreeLinks_1403B2D20(tree, current);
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

    u16 index = AllocateMaterialNode_1403B2B50(tree);
    auto& links = tree->nodes[index].links;
    links.parent = parent;
    links.left = links.right = 0xffff;
    links.color = 0;
    if (parent != 0xffff)
    {
        if (left)
            tree->nodes[parent].links.left = index;
        else
            tree->nodes[parent].links.right = index;
    }
    else
        tree->root = index;
    Tree_InsertRebalanceShort_1403B34C0(tree, index);
    ++tree->count;
    Record& dest = tree->nodes[index].value;
    dest.material = item.material;
    dest.symbol = item.symbol;
    dest.group = item.group;
    dest.flags = item.flags;
    reinterpret_cast<void (*)(Material*, u16)>(material->methods[0x428 / 8])(material, index);
}
