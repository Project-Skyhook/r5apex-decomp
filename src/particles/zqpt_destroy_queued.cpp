// Particles: releases owned entries and clears the queued particle manager.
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
struct Entry
{
    byte data[0x88];
    Vector items;
};
struct CommandBuffer
{
    void* reserved;
    byte* buffer;
    u32 cursor;
};
struct Work
{
    void (*callback)(void*);
    void* target;
};
extern "C" void* g_Manager_14D4ECFE0;
extern "C" void* g_Target_14D4ECFD8;
extern "C" Entry* g_Owned_165DB1A40;
extern "C" bool g_Queued_165DB1BD8;
extern "C" void DestroyElement_140B0C730(void*);
extern "C" void FreeSized_14117FCF0(void*, size_t);
extern "C" void ExecuteWork_1402A0370(CommandBuffer*);
extern "C" void ReleaseTarget_140AA8370(void*);
extern "C" CommandBuffer* (*g_pfnReserve_14C1DF318)(void(*)(CommandBuffer*), u32, u32);
extern "C" void (*g_pfnCommit_14C1DF328)(u32);
extern "C" void (*g_pfnFlush_14C1DF330)();

extern "C" Vector g_List_165DB1BB8;
extern "C" Vector g_List_165DB1B98;
extern "C" Vector g_Lists_165DB1B08[4];
extern "C" Vector g_Groups_165DB1AE8;
extern "C" Entry g_Entry_165DB1A48;
extern "C" Vector g_Lists_165DB1940[8];
extern "C" void ShutdownParticleManager_140F4F5D0();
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

// @decomp va=0x140f4ecf0 symbol=DestroyParticleManager_140F4ECF0 status=cleaned name=DestroyParticleManager subsys=particles
extern "C" DECOMP_NOINLINE void DestroyParticleManager_140F4ECF0()
{
    g_Manager_14D4ECFE0 = nullptr;
    ShutdownParticleManager_140F4F5D0();
    Entry* owned = g_Owned_165DB1A40;
    if (owned)
    {
        int count = owned->items.count;
        for (int i = 0; i < count; ++i)
        {
            void* item = static_cast<void**>(owned->items.memory.data)[i];
            if (item)
            {
                DestroyElement_140B0C730(item);
                FreeSized_14117FCF0(item, 0x3e0);
            }
        }
        Clear(owned->items);
        DestroyEntry_1402B00D0(owned);
        FreeSized_14117FCF0(owned, sizeof(Entry));
        g_Owned_165DB1A40 = nullptr;
    }
    if (g_Queued_165DB1BD8 && g_Target_14D4ECFD8)
    {
        void* target = g_Target_14D4ECFD8;
        CommandBuffer* buffer = g_pfnReserve_14C1DF318(ExecuteWork_1402A0370, sizeof(Work), 7);
        Work* work = reinterpret_cast<Work*>(buffer->buffer + buffer->cursor);
        work->callback = ReleaseTarget_140AA8370;
        work->target = target;
        g_pfnCommit_14C1DF328(sizeof(Work));
        g_pfnFlush_14C1DF330();
        g_Target_14D4ECFD8 = nullptr;
    }
    Clear(g_List_165DB1BB8);
    Clear(g_List_165DB1B98);
    ClearArray(g_Lists_165DB1B08);
    for (int i = g_Groups_165DB1AE8.count - 1; i >= 0; --i)
    {
        Group& group = static_cast<Group*>(g_Groups_165DB1AE8.memory.data)[i];
        Clear(group.items);
    }
    Clear(g_Groups_165DB1AE8);
    DestroyEntry_1402B00D0(&g_Entry_165DB1A48);
    ClearArray(g_Lists_165DB1940);
}
