// Source Engine: Destroys a datablock receiver and releases its backing buffers.
#include "tier0/platform.h"

#include <string.h>
namespace
{
struct Receiver
{
    void* vtable;
    void* owner;
    u16 sequence;
    bool active;
    int count;
    bool complete;
    int size, received, total;
    u64 time;
    byte flags[768];
    void* data;
};
struct Allocator
{
    virtual void Slot0() = 0;
    virtual void* Alloc(size_t) = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Free(void*) = 0;
};
extern "C" Allocator* g_pMemAlloc;
extern "C" Allocator* CreateGlobalMemAlloc();

static FORCEINLINE Allocator* Memory()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc;
}
extern "C" byte g_Receiver_14132B838[];
}

// @decomp va=0x140263b00 symbol=DestroyReceiver_140263B00 status=cleaned name=DestroyReceiver subsys=engine_core
extern "C" DECOMP_NOINLINE void DestroyReceiver_140263B00(Receiver* r)
{
    r->vtable = g_Receiver_14132B838;
    r->active = false;
    memset(r->data, 0, 0xc0000);
    r->count = 0;
    r->size = 0;
    r->received = 0;
    r->sequence = 0;
    r->total = 0;
    r->time = 0;
    r->complete = false;
    memset(r->flags, 0, sizeof(r->flags));
    memset(r->data, 0, 0xc0000);
    void* data = r->data;
    Memory()->Free(data);
    r->data = nullptr;
    r->owner = nullptr;
}
