// Server toggle entity overlays.
#include "tier0/platform.h"

namespace
{
struct Point { float x, y, z; };
struct Entity
{
    void* methods;
    int handle;
    byte pad[0x230 - 12];
    unsigned flags;
    byte gap[0x450 - 0x234];
    Point origin;
    byte gap2[0x5e0 - 0x45c];
    int overlays;
    byte gap3[0x6300 - 0x5e4];
    int state;
};
struct Command { int reserved, count; byte gap[0x410 - 8]; const char* args[64]; };
extern int client_14D4ECBF4;
extern void CalcPosition_140D00790(Entity*);

struct Entry
{
    Entity* entity;
    byte reserved[16];
    Entry* next;
    byte pad[16];
};
struct Slots { byte pad[0x3c040]; Entity* items[1]; };
struct Globals { byte pad[0x34]; int maxClients; byte gap[0x78 - 0x38]; Slots* slots; };
struct Context { byte pad[0x6c]; int index; };
extern "C" Context* g_context_1423A0E98;
extern "C" Globals* g_server_14D4EC368;
extern "C" Entry g_Entries_14241F1A8[];
extern "C" Entry* g_First_14271F1A8;
extern "C" int ParseInt_1411ADD80(const char*);

static FORCEINLINE Entity* Next(Entity* previous)
{
    Entry* entry;
    if (!previous)
        entry = g_First_14271F1A8;
    else
    {
        unsigned index = previous->handle == -1 ? 0xffffu : previous->handle & 0xffffu;
        entry = &g_Entries_14241F1A8[index];
        if (!entry)
            return nullptr;
        entry = entry->next;
    }
    return entry ? entry->entity : nullptr;
}

static FORCEINLINE Entity* Player(int index)
{
    Entity* current = nullptr;
    if (index > 0 && index <= g_server_14D4EC368->maxClients)
    {
        if (short(index) != -1)
            current = g_server_14D4EC368->slots->items[short(index)];
        if (!current || current->state == 2)
            current = nullptr;
    }
    return current;
}

static FORCEINLINE const Point& Origin(Entity* entity)
{
    if (u8(entity->flags >> 11) & 1)
        CalcPosition_140D00790(entity);
    return entity->origin;
}
}

// @decomp va=0x140cfde40 symbol=ToggleEntityOverlays_140CFDE40 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void ToggleEntityOverlays_140CFDE40(const Command& args)
{
    Point center = Origin(Player(client_14D4ECBF4 + 1));
    int radius = g_context_1423A0E98->index;
    int limit = radius * radius;
    const char* value = args.count > 1 ? args.args[1] : "";
    if (value)
    {
        int requested = ParseInt_1411ADD80(value);
        if (requested)
            limit = requested * requested;
    }
    Entity* entity = nullptr;
    while ((entity = Next(entity)) != nullptr)
    {
        const Point& pos = Origin(entity);
        float dx = pos.x - center.x;
        float dy = pos.y - center.y;
        float dz = pos.z - center.z;
        if (dx * dx + dy * dy + dz * dz > limit)
            continue;
        entity->overlays ^= 1;
    }
}
