// @decomp-flags /EHa
// Source Engine networksystem: NetworkVector::Vector destructor releasing owned buffer elements.
#include "tier0/platform.h"

namespace NetworkVector
{
struct Allocator
{
    void (**vtable)(Allocator*, void*);
};

extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* GetAllocator_140462930();

struct Storage
{
    void* data;
    size_t capacity;
    s64 growSize;

    FORCEINLINE ~Storage() { Purge(); }

    FORCEINLINE void Purge()
    {
        if (growSize < 0)
            return;
        if (data)
        {
            if (!g_Allocator_14D40B538)
                g_Allocator_14D40B538 = GetAllocator_140462930();
            g_Allocator_14D40B538->vtable[5](g_Allocator_14D40B538, data);
            data = nullptr;
        }
        capacity = 0;
    }
};

struct Vector
{
    Storage storage;
    int count;
    DECOMP_NOINLINE ~Vector();
};

// @decomp va=0x1403454f0 symbol=??1Vector@NetworkVector@@QEAA@XZ status=cleaned name=NetworkVector::~Vector subsys=network
Vector::~Vector()
{
    count = 0;
    storage.Purge();
}
}
