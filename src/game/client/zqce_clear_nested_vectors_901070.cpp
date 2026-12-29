// Release nested client vectors in reverse order.
#include "tier0/platform.h"

namespace ClientCollectionTeardown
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


extern "C" int g_count_142328BD8;
extern "C" Storage* g_vectors_142328BC0;

}
using namespace ClientCollectionTeardown;

// @decomp va=0x140901070 symbol=ClearNestedVectors_140901070 status=cleaned name=sub_140901070 subsys=client_entities
extern "C" DECOMP_NOINLINE void ClearNestedVectors_140901070()
{
    for (int i = g_count_142328BD8 - 1; i >= 0; --i)
        g_vectors_142328BC0[i].Destroy();
    g_count_142328BD8 = 0;
}
