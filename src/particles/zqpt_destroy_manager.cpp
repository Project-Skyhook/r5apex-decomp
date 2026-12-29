// Particles: clears lists and tears down the global particle manager.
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
struct Vector
{
    Storage memory;
    int count;
};
struct Group
{
    void* key;
    Vector items;
};
struct Entry;

extern "C" Vector g_List_165788EA8;
extern "C" Vector g_List_165788E88;
extern "C" Vector g_Lists_165788DF8[4];
extern "C" Vector g_Groups_165788DD8;
extern "C" Entry g_Entry_165788D38;
extern "C" Vector g_Lists_165788C30[8];
extern "C" void ShutdownParticleManager_140B1A260();
extern "C" void DestroyEntry_1402B00D0(Entry*);
static Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();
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

static FORCEINLINE void Clear(Vector& list)
{
    list.count = 0;
    Purge(list.memory);
    Purge(list.memory);
}

template<size_t N>
static FORCEINLINE void ClearArray(Vector (&lists)[N])
{
    size_t n = N;
    Vector* end = lists + N;
    do
    {
        --end;
        --n;
        Clear(*end);
    } while (n);
}
}

// @decomp va=0x140b19e40 symbol=DestroyParticleManager_140B19E40 status=cleaned name=DestroyParticleManager subsys=particles
extern "C" DECOMP_NOINLINE void DestroyParticleManager_140B19E40()
{
    ShutdownParticleManager_140B1A260();
    Clear(g_List_165788EA8);
    Clear(g_List_165788E88);
    ClearArray(g_Lists_165788DF8);
    for (int i = g_Groups_165788DD8.count - 1; i >= 0; --i)
    {
        Group& group = static_cast<Group*>(g_Groups_165788DD8.memory.data)[i];
        Clear(group.items);
    }
    Clear(g_Groups_165788DD8);
    DestroyEntry_1402B00D0(&g_Entry_165788D38);
    ClearArray(g_Lists_165788C30);
}
