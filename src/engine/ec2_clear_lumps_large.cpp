// Source Engine engine: ClearLumps implementation.
#include <intrin.h>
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
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc();

struct Part
{
    byte reserved[0x30];
    void* data;
    void* indices;
    void* lookup;
    byte padding[0x40];
};
struct Lump
{
    Part* parts;
    int count;
    byte reserved[0x4ac];
    void* name;
    byte padding[0x50];
    Storage storage;
    int size;
};
static_assert(sizeof(Lump) == 0x530, "Lump layout");
struct Node
{
    Lump* lump;
    u16 prev, next;
    unsigned flags;
};
struct LumpList
{
    Storage storage;
    u16 head, tail, firstFree, allocated;
    u16 count, last;
    Node* elements;
};
extern "C" LumpList g_Lumps_141730E50;
extern "C" void Delete_14117FCF0(void*, size_t);
extern "C" void ClearLumpPointerVector_1402248B0(Storage*);
extern "C" void RemoveAllMapLumps_140223A70();

static FORCEINLINE void Free(void* data)
{
    u64 allocationAddress;
    _addcarry_u64(0, reinterpret_cast<u64>(data), 0, &allocationAddress);
    data = reinterpret_cast<void*>(allocationAddress);
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = CreateGlobalMemAlloc();
    g_Allocator_14D40B538->methods->Free(g_Allocator_14D40B538, data);
}

template<bool IsGlobal>
static FORCEINLINE void Purge(Storage& memory)
{
    if (memory.grow < 0)
        return;
    void* data = memory.data;
    if (data)
    {
        Allocator* allocator = g_Allocator_14D40B538;
        if (!allocator)
        {
            allocator = CreateGlobalMemAlloc();
            if (!IsGlobal)
                data = memory.data;
            g_Allocator_14D40B538 = allocator;
            if (IsGlobal)
                data = memory.data;
        }
        allocator->methods->Free(allocator, data);
        memory.data = nullptr;
    }
    memory.capacity = 0;
}
static FORCEINLINE void Release(Lump* lump)
{
    Delete_14117FCF0(lump->name, 1);
    for (int j = 0; j < lump->count; ++j)
    {
        Free(lump->parts[j].lookup);
        Free(lump->parts[j].data);
        Free(lump->parts[j].indices);
    }
    Free(lump->parts);
    ClearLumpPointerVector_1402248B0(&lump->storage);
    Purge<false>(lump->storage);
    Purge<false>(lump->storage);
}
}

// @decomp va=0x1402231c0 symbol=ClearLumps_1402231C0 status=cleaned name=ClearLumps subsys=engine_core
extern "C" DECOMP_NOINLINE void ClearLumps_1402231C0()
{
    LumpList& list = g_Lumps_141730E50;
    u16 i = list.head;
    while (i != 0xffff)
    {
        Lump* lump = static_cast<Node*>(list.storage.data)[i].lump;
        i = static_cast<Node*>(list.storage.data)[i].next;
        if (lump)
        {
            Release(lump);
            Delete_14117FCF0(lump, sizeof(Lump));
        }
    }
    RemoveAllMapLumps_140223A70();
    Purge<true>(list.storage);
    list.firstFree = 0xffff;
    list.count = 0;
    list.last = 0xffff;
    list.elements = static_cast<Node*>(list.storage.data);
}




