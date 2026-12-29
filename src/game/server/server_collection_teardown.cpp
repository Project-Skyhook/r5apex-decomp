// Server teardown helpers destroying vector owners, nested vectors, and server records.
#include "tier0/platform.h"

namespace ServerCollectionTeardown
{
struct Allocator
{
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Free(void*) = 0;
};
extern "C" Allocator* g_allocator_14D40B538;
extern "C" Allocator* GetAllocator_140462930();

struct Storage
{
    void* data;
    u64 capacity;
    s64 growSize;
    int count;

    FORCEINLINE void Purge()
    {
        if (growSize >= 0)
        {
            if (data)
            {
                Allocator* allocator = g_allocator_14D40B538;
                void* allocation = data;
                if (!allocator)
                {
                    allocator = GetAllocator_140462930();
                    allocation = data;
                    g_allocator_14D40B538 = allocator;
                }
                allocator->Free(allocation);
                data = nullptr;
            }
            capacity = 0;
        }
    }

    FORCEINLINE void Clear()
    {
        count = 0;
        Purge();
    }

    FORCEINLINE void Destroy()
    {
        Clear();
        Purge();
    }
};


extern "C" void* g_vtable_141522118[];
extern "C" void* g_vtable_14151B460[];
extern "C" void* g_vtable_141510548[];
extern "C" int g_count_165C557A8;
extern "C" Storage* g_vectors_165C55790;

struct Record
{
    void* first;
    void* second;
    u8 pad[16];
    void* extra;
};
extern "C" Record** g_records_165D2D4C0;
extern "C" int g_recordCount_165D2D4D8;

static FORCEINLINE Allocator* GetAllocator()
{
    if (!g_allocator_14D40B538)
        g_allocator_14D40B538 = GetAllocator_140462930();
    return g_allocator_14D40B538;
}
}
using namespace ServerCollectionTeardown;

// @decomp va=0x140d2a600 symbol=DestroyVectorOwner_140D2A600 status=cleaned name=DestroyVectorOwner subsys=server_and_world
extern "C" DECOMP_NOINLINE void DestroyVectorOwner_140D2A600(u8* owner)
{
    *reinterpret_cast<void***>(owner) = g_vtable_141522118;
    *reinterpret_cast<void***>(owner + 0x10) = g_vtable_14151B460;
    reinterpret_cast<Storage*>(owner + 0xd8)->Destroy();
    *reinterpret_cast<void***>(owner) = g_vtable_141510548;
}

// @decomp va=0x140d87b20 symbol=ClearNestedVectors_140D87B20 status=cleaned name=ClearNestedVectors subsys=server_and_world
extern "C" DECOMP_NOINLINE void ClearNestedVectors_140D87B20()
{
    for (int i = g_count_165C557A8 - 1; i >= 0; --i)
        g_vectors_165C55790[i].Destroy();
    g_count_165C557A8 = 0;
}

// @decomp va=0x140e1b3a0 symbol=ClearServerRecords_140E1B3A0 status=cleaned name=ClearServerRecords subsys=server_and_world
extern "C" DECOMP_NOINLINE void ClearServerRecords_140E1B3A0()
{
    int count = g_recordCount_165D2D4D8;
    for (int i = 0; i < count; ++i)
    {
        Record* record = g_records_165D2D4C0[i];
        GetAllocator()->Free(record->first);
        GetAllocator()->Free(record->second);
        if (record->extra)
        {
            Allocator* allocator = g_allocator_14D40B538;
            void* extra = record->extra;
            if (!allocator)
            {
                allocator = GetAllocator_140462930();
                extra = record->extra;
                g_allocator_14D40B538 = allocator;
            }
            allocator->Free(extra);
        }
        GetAllocator()->Free(record);
    }
    g_recordCount_165D2D4D8 = 0;
}
