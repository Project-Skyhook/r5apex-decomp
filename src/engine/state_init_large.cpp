// @decomp-flags /GA
// Source Engine: Static engine state singleton initialization and shutdown registration.
#include "tier0/platform.h"
#include <stdlib.h>

extern "C" void ReleaseState_14121B000();
extern "C" void* g_StateVtable_1412FBE28[];
extern "C" byte g_StateStorage_1641E48A8[];

struct StateSlot
{
    byte pad[12];
    int count;
    byte reserved[40];

    StateSlot() : count(0) {}
};

struct StateBucket
{
    int index;
    int next;
    void* data;
    byte reserved[120];
};

struct StateHeader
{
    void** vtable;
    u16 flags;
    byte reserved[6];
    byte active;
    void* owner;
    u16 count;
};

struct EngineState
{
    u64 pad;
    StateSlot slots[256];
    int count;
    byte storage[0x4004];
    int used;
    byte extra[0x2004];
    void* buffer;
    int size;
    int reserved;
    StateBucket buckets[64];
    StateHeader header;

    EngineState()
    {
        count = 0;
        used = 0;
        header.vtable = g_StateVtable_1412FBE28;
        size = 0;
        header.flags = 0;
        header.active = 0;
        header.owner = nullptr;
        header.count = 0;
        buckets[0].data = &header;
        buffer = g_StateStorage_1641E48A8;
        buckets[0].index = -1;
        buckets[0].next = 1;
        for (int i = 1; i < 64; ++i)
            buckets[i].next = -1;
        atexit(ReleaseState_14121B000);
    }
};
static_assert(offsetof(EngineState, header) == 0xba28, "Header offset");

extern "C" EngineState* g_EngineState_14D40BAE0;

// @decomp va=0x140465330 symbol=InitEngineState_140465330 status=cleaned name=InitEngineState_140465330 subsys=engine_core
extern "C" DECOMP_NOINLINE void InitEngineState_140465330()
{
    static EngineState state;
    g_EngineState_14D40BAE0 = &state;
}
