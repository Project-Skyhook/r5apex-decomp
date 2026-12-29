#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct Entity
{
    byte pad[0x78];
    const char* className;
    byte gap[0x238 - 0x80];
    const char* name;
};
struct Entry { Entity* entity; unsigned serial; byte pad[36]; };
extern "C" Entry g_entries_14241F1A8[];

struct Parameter
{
    int type;
    byte pad[12];
    int handle;
    int flags;
};
struct Event
{
    int kind;
    float time;
    const char* target;
    const char* input;
    int activator;
    unsigned caller;
    int output;
    int targetHandle;
    int scriptType;
    byte pad[12];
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

static DECOMP_NOINLINE int Compare_140466D30(const char* left, const char* right)
{
    auto* a = reinterpret_cast<const byte*>(left);
    auto* b = reinterpret_cast<const byte*>(right);
    for (;;)
    {
        int x = *a++;
        int y = *b++;
        if (x == y)
        {
            if (!x) return 0;
        }
        else
        {
            if (!y) return x - y;
            if (x >= 'A' && x <= 'Z') x += 32;
            if (y >= 'A' && y <= 'Z') y += 32;
            if (x != y) return x - y;
        }

        x = *a++;
        y = *b++;
        if (x == y)
        {
            if (!x) return 0;
        }
        else
        {
            if (!y) return x - y;
            if (x >= 'A' && x <= 'Z') x += 32;
            if (y >= 'A' && y <= 'Z') y += 32;
            if (x != y) return x - y;
        }
    }
}


extern "C" void Destroy_140CCF4C0(Event*);

static FORCEINLINE Entity* Resolve(unsigned handle)
{
    if (handle == ~0u)
        return nullptr;
    Entry& entry = g_entries_14241F1A8[u16(handle)];
    return entry.serial == handle >> 16 ? entry.entity : nullptr;
}
static FORCEINLINE const char* Text(const char* value)
{
    if (!value)
        return "";
    return value;
}
}

// @decomp va=0x140d0e990 symbol=CancelEvents_140D0E990 status=cleaned name=CancelEvents::CancelEvents subsys=server_and_world
extern "C" DECOMP_NOINLINE void CancelEvents_140D0E990(void* context, Entity* caller)
{
    _addcarry_u64(0, 0, reinterpret_cast<u64>(caller), reinterpret_cast<u64*>(&caller));
    if (!caller)
        return;
    Event* event = g_Head_1423A55F0.next;
    while (event)
    {
        bool remove = false;
        if (Resolve(event->caller) == caller &&
            !Compare_140466D30(Text(Resolve(event->caller)->name), Text(caller->name)) &&
            !Compare_140466D30(Text(Resolve(event->caller)->className), Text(caller->className)))
            remove = true;
        Event* current = event;
        event = event->next;
        if (remove)
        {
            current->prev->next = current->next;
            if (current->next)
                current->next->prev = current->prev;
            Destroy_140CCF4C0(current);
            --g_Pool_1423A32F0.count;
            *reinterpret_cast<Event**>(current) = g_Pool_1423A32F0.first;
            g_Pool_1423A32F0.first = current;
        }
    }
}
