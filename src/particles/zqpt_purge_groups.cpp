// Particles: purges all particle group lists and releases allocated storage.
#include "tier0/platform.h"

namespace
{
struct Allocator
{
    struct Methods
    {
        void* slots0[5];
        void (*Free)(Allocator*, void*);
    }* methods;
};

struct Storage
{
    void* data;
    size_t capacity;
    ptrdiff_t grow;
};
struct List
{
    Storage memory;
    size_t count;
};
struct Vector
{
    Storage memory;
    int count;
};

struct Group
{
    void* key;
    List items;
    byte reserved[16];
};
extern "C" List g_List_142348A80;
extern "C" Vector g_Vector_142348AC0;
extern "C" Vector g_Groups_142348AE0;
static Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();
extern "C" void DestroyVec188_697C30(Vector*);

static FORCEINLINE void Purge(Storage& memory)
{
    if (memory.grow < 0)
        return;
    if (memory.data)
    {
        if (!g_Allocator_14D40B538)
            g_Allocator_14D40B538 = CreateAllocator_140462930();
        g_Allocator_14D40B538->methods->Free(g_Allocator_14D40B538, memory.data);
        memory.data = nullptr;
    }
    memory.capacity = 0;
}
}

// @decomp va=0x140b0d140 symbol=PurgeGroups_140B0D140 status=cleaned name=PurgeGroups subsys=particles
extern "C" DECOMP_NOINLINE void PurgeGroups_140B0D140()
{
    for (int i = g_Groups_142348AE0.count - 1; i >= 0; --i)
    {
        Group& group = static_cast<Group*>(g_Groups_142348AE0.memory.data)[i];
        group.items.count = 0;
        Purge(group.items.memory);
    }
    g_Groups_142348AE0.count = 0;
    Purge(g_Groups_142348AE0.memory);
    Purge(g_Groups_142348AE0.memory);
    DestroyVec188_697C30(&g_Vector_142348AC0);
    Purge(g_Vector_142348AC0.memory);
    Purge(g_Vector_142348AC0.memory);
    g_List_142348A80.count = 0;
    Purge(g_List_142348A80.memory);
}
