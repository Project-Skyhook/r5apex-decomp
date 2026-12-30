#include "tier0/platform.h"

namespace
{
struct Entity { byte reserved[0x38]; int index; };
struct Slot { Entity* entity; u32 serial; byte reserved[20]; };
struct List { void* methods; Slot slots[65536]; };
extern "C" List g_List_141F33F50;
struct Event
{
    byte reserved[0x18];
    u32 handle;
    const char* name;
    int index;
    bool start;
    float duration;
};
struct Manager
{
    struct Methods { void* pad[13]; bool (*Lookup)(Manager*, int, const char**); }* methods;
};
extern "C" Manager* g_Manager_14D415038;
extern "C" int g_Source_1655B9644;
extern "C" int g_Index_1655B9660;
extern "C" float g_Duration_1655B9650;
extern "C" void SetName_14095B420(const char*);
extern "C" void Dispatch_140956660(int);

static FORCEINLINE Entity* Resolve(u32 h)
{
    if (h == ~0u)
        return nullptr;
    Slot& slot = g_List_141F33F50.slots[u16(h)];
    return slot.serial == (h >> 16) ? slot.entity : nullptr;
}
}

// @decomp va=0x1406d6dc0 symbol=DispatchClientEvent_1406D6DC0 status=cleaned name=DispatchClientEvent subsys=client_entities
extern "C" DECOMP_NOINLINE void DispatchClientEvent_1406D6DC0(Event* event)
{
    if (event->index != 0x3ff && !g_Manager_14D415038->methods->Lookup(g_Manager_14D415038, event->index, &event->name))
        return;
    u32 h = event->handle;
    if (!Resolve(h))
        return;
    g_Source_1655B9644 = 3;
    g_Index_1655B9660 = Resolve(h)->index;
    SetName_14095B420(event->name);
    if (event->start)
    {
        g_Duration_1655B9650 = event->duration;
        Dispatch_140956660(1);
    }
    else
        Dispatch_140956660(2);
}
