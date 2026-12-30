#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Service
{
    struct Methods
    {
        void* pad00[2];
        void (*Release)(Service*, int);
    }* methods;
};
struct Server
{
    byte reserved[0x2d07600];
    u16 flags[16384];
    u16 values[16384];
    u16 handles[16384];
    byte types[16384];
    void* objects[16384];
    void* data[16384];
};
extern "C" Server g_Server_16073AE00;
extern "C" Service* g_Service_14B37DE78;
}

// @decomp va=0x14027a6f0 symbol=Server_ClearSlot status=cleaned subsys=engine_core
extern "C" DECOMP_NOINLINE void Server_ClearSlot(s16 index)
{
    auto& slots = g_Server_16073AE00;
    _InterlockedAnd16(reinterpret_cast<volatile short*>(&slots.flags[index]), short(~0x200));
    slots.handles[index] = 0xffff;
    auto* server = g_Service_14B37DE78;
    server->methods->Release(server, index);
    slots.flags[index] &= 0xfe7e;
    slots.values[index] = 0;
    slots.data[index] = nullptr;
    slots.objects[index] = nullptr;
    slots.types[index] = 0xff;
}
