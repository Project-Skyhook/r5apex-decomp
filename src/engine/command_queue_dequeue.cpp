#include "tier0/pointer_bits.h"
#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct Entry
{
    int tick;
    ptrdiff_t offset, length;
    int source;
    Entry* prev;
    Entry* next;
};
struct Command
{
    int source, argc;
    size_t argv0Length;
    char text[512];

    FORCEINLINE void Reset()
    {
        argc = 0;
        argv0Length = 0;
        text[0] = 0;
        source = -1;
    }
};
struct Queue
{
    char text[8192];
    ptrdiff_t used;
    byte storage[24];
    Entry* head;
    Entry* tail;
    Entry* freeList;
    size_t count;
    byte padding[32];
    int tick, lastTick;
    byte state[8];
    Entry* next;
    byte reserved[16];
    Command current;
};
static_assert(offsetof(Queue, current) == 0x2088, "Current command layout");
extern "C" bool Tokenize_14046F5F0(Command*, const char*);
extern "C" void Unlink_1404813C0(void*, Entry*);
}

// @decomp va=0x14046f0f0 symbol=DequeueNextCommand_14046F0F0 status=cleaned subsys=engine_core
extern "C" DECOMP_NOINLINE bool DequeueNextCommand_14046F0F0(Queue* __restrict queue)
{
    return [&queue]() -> bool
    {
        queue->current.Reset();
        if (queue->count == 0)
            return false;
        Entry* entry = PointerOps::ThroughSimd(queue->head);
        if (entry->tick > queue->lastTick)
            return false;
        queue->tick = entry->tick;
        if (entry->length > 0)
        {
            const char* text = reinterpret_cast<const char*>(queue) + entry->offset;
            queue->current.Reset();
            if (text)
                Tokenize_14046F5F0(&queue->current, text);
            queue->current.source = entry->source;
        }
        Unlink_1404813C0(&queue->storage, PointerOps::ThroughCarry(entry));
        entry->next = queue->freeList;
        queue->freeList = entry;
        queue->next = queue->head;
        return true;
    }();
}
