// @decomp-flags /d2SSAOptimizer- /fp:precise
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Entity { void* table; int handle; };
struct Parameter
{
    int type;
    byte pad[12];
    int handle;
    int flags;
};
union Value { struct { unsigned type; unsigned padding; u64 data; }; __m128 packed; };
struct Event
{
    int kind;
    float time;
    const char* target;
    const char* input;
    int activator;
    int caller;
    int output;
    int targetHandle;
    struct { unsigned type; unsigned padding; u64 data; } script;
    Parameter argument;
    Parameter extra;
    Event* next;
    Event* prev;
};
static_assert(sizeof(Event) == 120, "Event size");
struct Pool
{
    int size, capacity, growth, count, peak;
    u16 alignment, blocks;
    void* reserved;
    Event* first;
};
struct Globals { byte pad[16]; float time; };
extern "C" Pool g_Pool_1423A32F0;
extern "C" Globals* g_Globals_14D4EC368;
extern "C" Event g_Head_1423A55F0;
extern "C" void GrowPool_1404795B0(Pool*);

struct VM { byte pad[0x60]; byte* shared; };
struct Script { void* methods; VM* vm; };
struct Entry { byte pad[0x10]; unsigned refs; };
extern "C" Script* g_script_14D4EA680;
extern "C" Entry* Lookup_140B34650(void*, Value*, void**, void**, bool);

static FORCEINLINE Event* Allocate()
{
    Event* event;
    auto& pool = g_Pool_1423A32F0;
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
    pool.first = *reinterpret_cast<Event**>(event);
    event->activator = -1;
    event->caller = -1;
    event->targetHandle = -1;
    event->argument.type = 0;
    event->argument.handle = -1;
    event->argument.flags = 0;
    event->extra.type = 0;
    event->extra.handle = -1;
    event->extra.flags = 0;
    event->script.type = 0x1000001;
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

// @decomp va=0x140d0e060 symbol=AddScriptEvent_140D0E060 status=matched name=sub_140d0e060 subsys=server_and_world
extern "C" DECOMP_NOINLINE void AddScriptEvent_140D0E060(void* self, Entity* target, Value value,
    const Parameter& argument, float delay, Entity* activator, Entity* caller, int output)
{
    Event* event = Allocate();
    Globals* globals = g_Globals_14D4EC368;
    event->kind = 1;
    event->time = delay + globals->time;
    event->target = nullptr;
    event->input = nullptr;
    event->activator = activator ? activator->handle : -1;
    event->caller = caller ? caller->handle : -1;
    event->output = output;
    event->targetHandle = target ? target->handle : -1;
    if (value.type & 0x08000000u)
    {
        void* slot;
        ++Lookup_140B34650(g_script_14D4EA680->vm->shared + 0x4050, &value, &slot, &self, true)->refs;
    }
    *reinterpret_cast<__unaligned Value*>(&event->script) = value;
    event->argument = argument;
    Insert_140D0E240(self, event);
}
