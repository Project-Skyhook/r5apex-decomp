// Clears and releases the global VGUI registry data, index/name trees, and value lists.
#include "tier1/utl_buffer_purge.h"

namespace
{
struct List
{
    BufferCleanup::Buffer storage;
    int count;

    FORCEINLINE void Release()
    {
        BufferCleanup::Purge(storage);
        BufferCleanup::Purge(storage);
    }

    FORCEINLINE void Destroy()
    {
        count = 0;
        Release();
    }
};

using Tree = ContainerPurge::Tree<u16>;
struct Registry
{
    Tree names;
    byte pad[8];
    List values;
    byte reserved[8];
    Tree indices;
    byte gap[8];
    BufferCleanup::Buffer data;
    s64 size;
};

extern "C" Registry Registry_141F0BF20;
extern "C" void ClearRegistry_140535F60();
extern "C" void ClearIndices_140537DF0(Tree*);
extern "C" void ClearNames_140537D30(Tree*);

static FORCEINLINE void ReleaseTree(Tree& tree)
{
    tree.freeHead = 0xffff;
    BufferCleanup::Purge(tree.memory);
    tree.lastAllocated = 0xffff;
    BufferCleanup::Purge(tree.memory);
}
}

// @decomp va=0x140535ce0 symbol=ReleaseRegistry_140535CE0 status=cleaned name=ReleaseRegistry subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void ReleaseRegistry_140535CE0()
{
    ClearRegistry_140535F60();
    auto& registry = Registry_141F0BF20;
    registry.size = 0;
    BufferCleanup::Purge(registry.data);
    ClearIndices_140537DF0(&registry.indices);
    ReleaseTree(registry.indices);
    registry.values.Destroy();
    ClearNames_140537D30(&registry.names);
    ReleaseTree(registry.names);
}
