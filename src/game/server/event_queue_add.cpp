// @decomp-flags /d2SSAOptimizer- /fp:precise
#include "game/server/event_queue.h"
#include "tier0/index_bits.h"
#include "tier0/pointer_bits.h"
#include <cassert>
#include <cstring>
#include <new>

namespace
{
using ServerEventQueue::Parameter;
using ServerEventQueue::Event;
using ServerEventQueue::Globals;
using ServerEventQueue::g_Pool_1423A32F0;
using ServerEventQueue::g_Globals_14D4EC368;
using ServerEventQueue::g_Head_1423A55F0;
using ServerEventQueue::GrowPool_1404795B0;

struct EventSource { void* table; int handle; };

static FORCEINLINE Event* Allocate()
{
    Event* event;
    auto& pool = g_Pool_1423A32F0;
    // The singleton at 0x1423A32F0 starts with 128 events per blob and fixed growth.
    // AddBlob always installs a free list on return in this mode.
    assert(pool.size == sizeof(Event) && pool.capacity == 128 && pool.growth == 2);
    if (sizeof(Event) > size_t(pool.size))
        goto failed;
    if (!pool.first)
    {
        if (!pool.growth && pool.blocks > 0)
            goto failed;
        GrowPool_1404795B0(&pool);
        if (!pool.first)
            goto failed;
    }
    ++pool.count;
    pool.peak = pool.peak <= pool.count ? pool.count : pool.peak;
    event = pool.first;
    std::memcpy(&pool.first, event, sizeof(pool.first));
    event = ::new (event) Event;
    event->activator = -1;
    event->caller = -1;
    event->targetHandle = -1;
    event->argument.type = 0;
    event->argument.handle = -1;
    event->argument.flags = 0;
    event->extra.type = 0;
    event->extra.handle = -1;
    event->extra.flags = 0;
    event->scriptType = 0x1000001;
    return event;
failed:
    return nullptr;
}

static FORCEINLINE void Insert_140D0E240(void*, Event* event)
{
    Event* prev = &g_Head_1423A55F0;
    Event* current = prev->next;
    while (current)
    {
        if (current->time > event->time)
            break;
        prev = current;
        current = current->next;
    }
    event->next = prev->next;
    event->prev = prev;
    prev->next = event;
    if (event->next)
        event->next->prev = event;
}
}

// @decomp va=0x140d0db30 size=456 symbol=AddEvent_140D0DB30 status=cleaned name=AddEvent subsys=server_and_world
extern "C" DECOMP_NOINLINE void AddEvent_140D0DB30(void* self, int kind, const char* targetInput, const char* input,
                                                 const Parameter& argument, const Parameter& extra, float delay,
                                                 EventSource* activator, EventSource* caller, int output)
{
    const char* target = PointerOps::ThroughCarry(targetInput);
    kind = IndexOps::ThroughCarry(kind);
    Event* event = Allocate();
    assert(event);
    Globals* globals = g_Globals_14D4EC368;
    event->kind = kind;
    event->time = delay + globals->time;
    event->target = target && *target ? PointerOps::ThroughCarry(target) : nullptr;
    event->targetHandle = -1;
    input = PointerOps::ThroughCarry(input);
    event->input = input && *input ? PointerOps::ThroughCarry(input) : nullptr;
    activator = PointerOps::ThroughCarry(activator);
    event->activator = activator ? activator->handle : -1;
    event->caller = caller ? caller->handle : -1;
    event->argument = argument;
    event->extra = extra;
    event->output = output;
    Insert_140D0E240(self, event);
}
