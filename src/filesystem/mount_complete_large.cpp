// Source Engine filesystem: CompleteMount implementation.
#include "tier0/platform.h"
#include <intrin.h>

namespace MountCompletion {
struct Job {
    u64 state;
    u8 storage[56];
};
struct Request {
    int index;
    u8 state;
};
struct Allocator {
    struct Methods {
        void* reserved[5];
        void (*free)(Allocator*, void*);
    }* ops;
};
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();
extern "C" u32 g_MountJob_14171A9B0;
extern "C" Job g_Jobs_167EE3E20[];
extern "C" Request* g_MountRequest_1671710A8;
extern "C" void* g_MountBuffer_1671710A0;
extern "C" void* g_MountContext_167171090;
}
using namespace MountCompletion;

// @decomp va=0x140399e10 symbol=CompleteMount_140399E10 status=cleaned name=CompleteMount subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool CompleteMount_140399E10()
{
    if (g_MountRequest_1671710A8)
    {
        u32 job = g_MountJob_14171A9B0;
        u32 generation = static_cast<u32>(g_Jobs_167EE3E20[job & 0xfff].state >> 32);
        // Materialize the generation mask before comparing the two job IDs.
        _addcarry_u32(0, generation & 0xffffc000, 0, &generation);
        if (generation != (job & 0xffffc000))
        {
            Allocator* allocator = g_Allocator_14D40B538;
            void* buffer = g_MountBuffer_1671710A0;
            g_MountRequest_1671710A8->state = 2;
            if (!allocator)
            {
                allocator = CreateAllocator_140462930();
                g_Allocator_14D40B538 = allocator;
            }
            allocator->ops->free(allocator, buffer);
            g_MountBuffer_1671710A0 = nullptr;
            g_MountContext_167171090 = nullptr;
            g_MountRequest_1671710A8 = nullptr;
        }
    }
    return !g_MountRequest_1671710A8;
}
