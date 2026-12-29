// Server AI destroy navigation vectors.
#include "tier0/platform.h"

namespace NavVectorCleanup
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

struct Storage;
extern "C" void ClearRecords_140F3FEC0(Storage*);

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
                if (!allocator)
                    g_allocator_14D40B538 = allocator = GetAllocator_140462930();
                allocator->Free(data);
                data = nullptr;
            }
            capacity = 0;
        }
    }

    FORCEINLINE void Destroy()
    {
        ClearRecords_140F3FEC0(this);
        Purge(); // Vector teardown
        Purge(); // Backing storage teardown
    }
};

extern "C" Storage g_storage_165DAD7A0;
extern "C" Storage g_storage_165DAD780;
extern "C" Storage g_storage_165DAD760;
extern "C" Storage g_storage_165DAD740;
extern "C" u16 g_sharedCount_165DAD7C2;
extern "C" void* g_sharedStorage_165DAD7C8;
}
using namespace NavVectorCleanup;

// @decomp va=0x140f243a0 symbol=DestroyNavigationVectors_140F243A0 status=cleaned subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void DestroyNavigationVectors_140F243A0()
{
    if (g_sharedCount_165DAD7C2 > 1)
    {
        Allocator* allocator = g_allocator_14D40B538;
        if (!allocator)
            g_allocator_14D40B538 = allocator = GetAllocator_140462930();
        allocator->Free(g_sharedStorage_165DAD7C8);
    }
    g_sharedStorage_165DAD7C8 = nullptr;

    g_storage_165DAD7A0.Destroy();
    g_storage_165DAD780.Destroy();
    g_storage_165DAD760.Destroy();
    g_storage_165DAD740.Destroy();
}
