// Server cleanup helpers tearing down global vector storages.
#include "tier0/platform.h"

namespace ServerVectorCleanup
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
        count = 0;
        Purge(); // Vector teardown
        Purge(); // Backing storage teardown
    }
};

extern "C" Storage g_storage_14241E340;
extern "C" Storage g_storage_14241E320;
extern "C" Storage g_storage_14241E300;
extern "C" Storage g_storage_14241E2E0;
extern "C" Storage g_storage_1423CAE50;
extern "C" Storage g_storage_1423CAE30;
extern "C" Storage g_storage_1423CADE8;
extern "C" Storage g_storage_1423CADC8;
}
using namespace ServerVectorCleanup;

// @decomp va=0x140d76cf0 symbol=DestroyServerVectors_140D76CF0 status=cleaned name=DestroyServerVectors_140D76CF0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void DestroyServerVectors_140D76CF0()
{
    g_storage_14241E340.Destroy();
    g_storage_14241E320.Destroy();
    g_storage_14241E300.Destroy();
    g_storage_14241E2E0.Destroy();
}

// @decomp va=0x140d7da90 symbol=DestroyServerVectors_140D7DA90 status=cleaned name=DestroyServerVectors_140D7DA90 subsys=server_and_world
extern "C" DECOMP_NOINLINE void DestroyServerVectors_140D7DA90()
{
    g_storage_1423CAE50.Destroy();
    g_storage_1423CAE30.Destroy();
    g_storage_1423CADE8.Destroy();
    g_storage_1423CADC8.Destroy();
}
