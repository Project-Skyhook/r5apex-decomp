#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: RegisterSharedEvent, IndexEvents.
// ---------------------------------------------------------------------------

namespace ClientAnimationEvents
{
struct Event
{
    int id;
    int type;
    u16 symbol;
    u16 isPrivate;
};
struct EventList
{
    Event* entries;
    byte storage[16];
    int count;
};
struct StudioEvent
{
    float cycle;
    u16 id;
    u16 reserved;
    int type;
    char options[256];
    int nameOffset;
};
struct Sequence
{
    byte padding[12];
    int flags;
    byte reserved[8];
    int count;
    int eventOffset;
};
extern "C" int g_HighestEvent_14D4D966C;
extern "C" EventList g_Events_1647BEEC0;
extern "C" void* g_EventNames_1647D8B50;
extern "C" int FindName_140C95E10(void**, const char*);
extern "C" int AppendVectorSlot_140842EA0(EventList*);
extern "C" u16 InsertName_1401B4CB0(void*, const char*, int*);

static FORCEINLINE Event* FindByName(const char* name)
{
    int index = FindName_140C95E10(&g_EventNames_1647D8B50, name);
    return index < 0 ? nullptr : &g_Events_1647BEEC0.entries[index];
}

static FORCEINLINE Event* FindById(int id)
{
    for (int i = 0; i < g_Events_1647BEEC0.count; ++i)
        if (g_Events_1647BEEC0.entries[i].id == id)
            return &g_Events_1647BEEC0.entries[i];
    return nullptr;
}

static FORCEINLINE Event* AddEvent(const char* name, int id, int type, bool isPrivate)
{
    int index = AppendVectorSlot_140842EA0(&g_Events_1647BEEC0);
    Event* __restrict event = &g_Events_1647BEEC0.entries[index];
    int symbolIndex = index;
    event->id = id;
    event->symbol = InsertName_1401B4CB0(g_EventNames_1647D8B50, name, &symbolIndex);
    int highest = g_HighestEvent_14D4D966C;
    event->isPrivate = isPrivate;
    event->type = type;
    g_HighestEvent_14D4D966C = id > highest ? id : highest;
    return event;
}

// @decomp va=0x140803c20 symbol=RegisterSharedEvent_140803C20 status=cleaned name=RegisterSharedEvent subsys=client_entities
extern "C" DECOMP_NOINLINE bool RegisterSharedEvent_140803C20(const char* name, int id, int type)
{
    if (FindByName(name) || FindById(id))
        return false;
    AddEvent(name, id, type, false);
    return true;
}

static FORCEINLINE int RegisterPrivateEvent(const char* name)
{
    if (Event* event = FindByName(name))
        return event->isPrivate ? event->id : -1;
    return AddEvent(name, g_HighestEvent_14D4D966C + 1, 0x10, true)->id;
}

// @decomp va=0x1407bf310 symbol=IndexEvents_1407BF310 status=cleaned name=IndexEvents subsys=client_entities
extern "C" DECOMP_NOINLINE void IndexEvents_1407BF310(Sequence* desc)
{
    if (!desc->count)
        return;
    desc->flags |= 0x10000;
    for (int i = 0; i < desc->count; ++i)
    {
        StudioEvent* event = reinterpret_cast<StudioEvent*>(reinterpret_cast<byte*>(desc) + desc->eventOffset) + i;
        if (!event || !(event->type & 0x400))
            continue;
        const char* name = reinterpret_cast<const char*>(event) + event->nameOffset;
        Event* found = FindByName(name);
        int id = found ? found->id : -1;
        if (id != -1)
        {
            event->id = u16(id);
            Event* info = FindById(id);
            event->type |= info ? info->type : -1;
        }
        else
            event->id = u16(RegisterPrivateEvent(name));
    }
}
}
