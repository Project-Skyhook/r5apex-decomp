// Source Engine: Destroys a datablock sender and releases its backing buffers.
#include "tier0/platform.h"

#include <string.h>
namespace
{
struct Sender
{
    void* vtable;
    byte pad[0x78];
    void* owner;
    bool active, timedOut, limited;
    u16 block, sequence;
    int size, fragments, field98, last, budget, sent;
    double fieldA8, now, lastAck, start;
    double times[768];
    char name[64];
    bool ack[768];
    byte* data;
    bool paused;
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
extern "C" byte g_Sender_14132BC40[];
}

// @decomp va=0x140263650 symbol=DestroySender_140263650 status=cleaned name=DestroySender subsys=engine_core
extern "C" DECOMP_NOINLINE void DestroySender_140263650(Sender* s)
{
    s->vtable = g_Sender_14132BC40;
    s->active = false;
    s->timedOut = false;
    s->block = 0;
    s->sequence = 0;
    s->size = 0;
    s->fragments = 0;
    s->field98 = 0;
    s->now = 0;
    s->lastAck = 0;
    s->budget = 0;
    s->start = 0;
    s->name[0] = 0;
    s->paused = false;
    s->last = -1;
    s->sent = 0;
    memset(s->ack, 0, sizeof(s->ack));
    memset(s->times, 0, sizeof(s->times));
    byte* data = s->data;
    Memory()->Free(data);
    s->data = nullptr;
    s->owner = nullptr;
}
