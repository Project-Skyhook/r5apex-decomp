#include "tier1/utl_buffer_purge.h"
#include <intrin.h>

namespace
{
using Tree = ContainerPurge::Tree<u16>;
struct Node
{
    u16 left, right, parent, tag;
    int name;
    bool value;
};
struct System
{
    void** methods;
    byte gap[8];
    byte firstPool[0x28];
    byte reserved[0x10];
    void* strings;
    byte gap2[0x28];
    byte secondPool[0x30];
    BufferCleanup::Buffer storage;
    int count;
    Tree symbols;
    byte gap3[0x10];
    Tree expressions;
    byte gap4[8];
    byte lock[40];
};
static_assert(offsetof(System, expressions) == 0x100, "Expression table offset");
extern "C"
{
    extern System g_Keys_141F105C0;
    extern void* g_Methods_1413AA1F0[];
    extern void (*g_Report_14D40E7E8)(const char*, ...);
    __declspec(dllimport) void DeleteCriticalSection(void*);
    Node* TreeLinks_14059DFF0(Tree*, u16);
    void Clear_14059DE80(Tree*);
    void ReleaseBlocks_140479530(void*);
    void Purge_140479900(void*);
}
}

// @decomp va=0x14059cdf0 symbol=ShutdownKeys_14059CDF0 status=cleaned name=ShutdownKeyValuesSystem subsys=physics
extern "C" DECOMP_NOINLINE void ShutdownKeys_14059CDF0()
{
    System& system = g_Keys_141F105C0;
    system.methods = g_Methods_1413AA1F0;
    DeleteCriticalSection(system.lock);
    Tree& tree = system.expressions;
    constexpr u16 invalid = 0xffff;
    constexpr u16 zeroIndex = 0;
    u16 last = tree.lastAllocated;
    if (last != invalid)
    {
        u16 capacity = u16(tree.memory.allocationCount);
        u16 index = zeroIndex;
        index = index >= capacity ? invalid : index;
        while (index != invalid)
        {
            if (index < capacity && index <= last)
            {
                if (TreeLinks_14059DFF0(&tree, index)->left != index)
                {
                    static_cast<Node*>(tree.memory.data)[index].right = tree.freeHead;
                    static_cast<Node*>(tree.memory.data)[index].left = index;
                    tree.freeHead = index;
                }
                capacity = u16(tree.memory.allocationCount);
                last = tree.lastAllocated;
            }
            if (index == last)
                break;

            const u16 candidate = index + 1;
            u16 next = invalid;
            if (candidate < capacity)
                next = candidate;
            index = next;
        }
        tree.root = invalid;
        tree.count = 0;
    }
    tree.freeHead = invalid;
    BufferCleanup::Purge(tree.memory);
    tree.lastAllocated = 0xffff;
    BufferCleanup::Purge(tree.memory);
    Clear_14059DE80(&system.symbols);
    BufferCleanup::Purge(system.symbols.memory);
    system.count = 0;
    if (system.storage.growSize >= 0)
    {
        void* memory = system.storage.data;
        if (memory)
        {
            if (!BufferCleanup::g_pMemAlloc)
                BufferCleanup::g_pMemAlloc = BufferCleanup::CreateGlobalMemAlloc();
            BufferCleanup::g_pMemAlloc->Free(system.storage.data);
            system.storage.data = nullptr;
        }

        system.storage.allocationCount = 0;
    }
    BufferCleanup::Purge(system.storage);

    int leaks = *reinterpret_cast<int*>(system.secondPool + 12);
    if (leaks > 0 && g_Report_14D40E7E8)
        g_Report_14D40E7E8("Memory leak: mempool blocks left in memory: %d\n", leaks);
    ReleaseBlocks_140479530(system.secondPool);
    if (*reinterpret_cast<u64*>(system.firstPool + 24))
        Purge_140479900(system.firstPool);
    if (!BufferCleanup::g_pMemAlloc)
        BufferCleanup::g_pMemAlloc = BufferCleanup::CreateGlobalMemAlloc();
    BufferCleanup::g_pMemAlloc->Free(system.strings);
}
