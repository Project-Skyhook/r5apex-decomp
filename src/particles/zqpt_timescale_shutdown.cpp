// Particles/game: disconnects and destroys a timescale subscription object.
#include "tier0/platform.h"

namespace ServerTimescale
{
struct Allocator;
struct Methods
{
    void* reserved[5];
    void (*free)(Allocator*, void*);
};
struct Allocator { Methods* methods; };
static Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc_140462930();

struct Storage
{
    void* memory;
    u64 capacity;
    s64 growSize;

    FORCEINLINE void Purge()
    {
        if (growSize >= 0)
        {
            if (memory)
            {
                if (!g_Allocator_14D40B538)
                    g_Allocator_14D40B538 = CreateGlobalMemAlloc_140462930();
                g_Allocator_14D40B538->methods->free(g_Allocator_14D40B538, memory);
                memory = nullptr;
            }
            capacity = 0;
        }
    }
};
struct SubscriptionMap
{
    void* compare;
    Storage entries;
    u16 root, count, freeHead, last;
    byte reserved[0x20];
};
struct Timescale
{
    void* methods;
    SubscriptionMap subscriptions;
    Storage changes;
    int count;
};
extern "C" byte g_Methods_1414DA8A8[], g_BaseMethods_1414D92F8[];
extern "C" void Shutdown_1408394A0(Timescale*);
extern "C" void Disconnect_140BBF470(Timescale*);
extern "C" void Clear_14047BEE0(SubscriptionMap*);
extern "C" void RemoveAll_1404810A0(SubscriptionMap*);

// @decomp va=0x140BBEAE0 symbol=DestroyTimescale_140BBEAE0 status=cleaned name=DestroyTimescale subsys=particles
extern "C" DECOMP_NOINLINE void DestroyTimescale_140BBEAE0(Timescale* self)
{
    self->methods = g_Methods_1414DA8A8;
    Shutdown_1408394A0(self);
    self->count = 0;
    self->changes.Purge();
    self->changes.Purge();
    self->methods = g_BaseMethods_1414D92F8;
    Disconnect_140BBF470(self);
    SubscriptionMap& map = self->subscriptions;
    Clear_14047BEE0(&map);
    RemoveAll_1404810A0(&map);
    map.freeHead = 0xffff;
    map.entries.Purge();
    map.last = 0xffff;
    map.entries.Purge();
}
}
