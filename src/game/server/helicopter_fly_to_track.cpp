// @decomp-flags /fp:precise
// @decomp-ltcg
#include "tier0/pointer_bits.h"
#include <stddef.h>

namespace FlightTracking
{
struct Entity
{
    void* vtable;
    u32 handle;
};
struct PlayerEntity
{
    u8 reserved[0x6300];
    int state;
};
struct ServerEntries
{
    u8 reserved[0x3c048];
    PlayerEntity* firstPlayer;
};
extern "C" int Compare_140466D30(const char*, const char*);
extern "C" bool Match_140CE36B0(const char*, const char*);
struct Entry
{
    u8* entity;
    unsigned serial;
    u8 pad[12];
    Entry* next;
    const char* name;
    const char* className;
};

extern "C" Entry g_entities_14241F1A8[65536];
extern "C" Entry* g_first_14271F1A8;
struct Globals
{
    u8 pad[0x34];
    int maxClients;
    u8 pad2[0x40];
    ServerEntries* entries;
};
extern "C" Globals* globals_14D4EC368;
extern "C" u8* FindPicker_140DC23C0(u8*, void*);

static FORCEINLINE u8* Player()
{
    if (globals_14D4EC368->maxClients < 1)
        return nullptr;
    PlayerEntity* player = globals_14D4EC368->entries->firstPlayer;
    if (player && player->state != 2)
        return reinterpret_cast<u8*>(player);
    return nullptr;
}

static FORCEINLINE Entry* Next(u8* previous)
{
    if (previous)
    {
        u32 handle = reinterpret_cast<Entity*>(previous)->handle;
        return g_entities_14241F1A8[handle == ~0u ? 0xffff : handle & 0xffff].next;
    }
    return g_first_14271F1A8;
}

static DECOMP_NOINLINE u8* FindByName_140D37240(void*, u8* current, const char* name, u8* self, u8* activator, u8* caller, void*)
{
    if (!name || !*name)
        return nullptr;
    if (*name == '!')
    {
        if (current)
            return nullptr;
        if (!Compare_140466D30(name + 1, "player"))
            return Player();
        if (!Compare_140466D30(name + 1, "activator"))
            return activator;
        if (!Compare_140466D30(name + 1, "caller"))
            return caller;
        if (!Compare_140466D30(name + 1, "picker"))
        {
            u8* player = Player();
            return player ? FindPicker_140DC23C0(player, nullptr) : nullptr;
        }
        return !Compare_140466D30(name + 1, "self") ? self : nullptr;
    }

    for (Entry* entry = Next(current); entry; entry = entry->next)
    {
        if (entry->entity && entry->name &&
            (entry->name == name || Match_140CE36B0(name, entry->name)))
            return entry->entity;
    }
    return nullptr;
}

__declspec(dllexport) u8* FindNamedEntity(u8* current, const char* name, u8* self, u8* activator, u8* caller)
{
    return FindByName_140D37240(g_entities_14241F1A8, current, name, self, activator, caller, nullptr);
}


extern "C" u8 g_BaseEntityType_142895798[];
extern "C" void* CastEntity_14119FA5C(u8*, int, void*, void*, int);
extern "C" const char* GetKeyStr_140C947A0(u8*);
struct FlightTrack
{
    Entity entity;
    u8 pad[0x5b4 - sizeof(Entity)];
    unsigned flags;
    u8 gap[0xb10 - 0x5b8];
    FlightTrack* next;
    FlightTrack* previous;
    FlightTrack* alternate;
    u8 reserved[16];
    unsigned visited;
};
extern "C" unsigned g_PathVisit_14D4ECBD8;

template<bool reverse>
static FORCEINLINE FlightTrack* TrackStep(FlightTrack* track, unsigned flags)
{
    FlightTrack* alternate = track->alternate;
    if (alternate && (flags & 0x8004) == (reverse ? 0x8004 : 0x8000))
        return alternate;
    return reverse ? track->previous : track->next;
}

template<bool reverse>
static FORCEINLINE bool CanReach(FlightTrack* start, FlightTrack* goal, unsigned visit)
{
    FlightTrack* node = TrackStep<reverse>(start, start->flags);
    while (node)
    {
        const unsigned flags = node->flags;
        if ((flags & 1) || node == start || node->visited == visit)
            return false;
        node->visited = visit;
        if (node == goal)
            return true;
        node = TrackStep<reverse>(node, flags);
    }
    return false;
}

struct Helicopter;
static DECOMP_NOINLINE bool HeliCheckTrack_140CB1610(Helicopter*, FlightTrack* start, FlightTrack* goal)
{
    if (start == goal)
        return true;
    unsigned visit = g_PathVisit_14D4ECBD8;
    g_PathVisit_14D4ECBD8 = ++visit;
    if (CanReach<true>(start, goal, visit))
        return true;
    g_PathVisit_14D4ECBD8 = ++visit;
    return CanReach<false>(start, goal, visit);
}

struct FlightPosition { float x, y, z; };
struct HelicopterVTable
{
    void* reserved[0x540 / sizeof(void*)];
    FlightPosition* (*getPosition)(Helicopter*, FlightPosition*);
};
struct Helicopter
{
    HelicopterVTable* vtable;
    u8 pad[0x666c - sizeof(void*)];
    u32 goalHandle;
    u8 gap[0x66a8 - 0x6670];
    u8 active;
    u8 reserved[2];
    u8 activateOnGoal;
    u8 pad2[0x66d0 - 0x66ac];
    u8 hasGoal;
    u8 pad3[0x6728 - 0x66d1];
    u32 pathState;
};
struct FlyInput
{
    u8 header[0x10];
    u8 value[0x10];
};
static_assert(sizeof(Entry) == 0x30, "Entity list stride");
static_assert(offsetof(FlightTrack, visited) == 0xb38, "Track visit stamp");
static_assert(offsetof(Helicopter, pathState) == 0x6728, "Path state");
extern "C" u8 g_TrackType_1428986B8[];
extern "C" FlightTrack* HeliBuildPath_140CADF60(Helicopter*, FlightTrack*, FlightPosition*, float, bool, bool);
extern "C" void HeliSetGoal_140CB12F0(Helicopter*, FlightTrack*);
static FORCEINLINE u8* ResolveEHandle(u32 handle)
{
    if (handle == ~0u)
        return nullptr;
    Entry& slot = g_entities_14241F1A8[u16(handle)];
    return slot.serial == handle >> 16 ? slot.entity : nullptr;
}

// @decomp va=0x140cb1d60 size=312 symbol=CBaseHelicopter_InputFlyToTrack_140CB1D60 status=cleaned name=CBaseHelicopter::InputFlyToTrack subsys=server_and_world
extern "C" DECOMP_NOINLINE void CBaseHelicopter_InputFlyToTrack_140CB1D60(Helicopter* self, FlyInput* input)
{
    const char* name = GetKeyStr_140C947A0(input->value);
    if (!name || name[0] == '\0')
        name = "";
    u8* ent = FindByName_140D37240(g_entities_14241F1A8, nullptr, name, nullptr, nullptr, nullptr, nullptr);
    if (!ent)
        return;
    FlightTrack* track = static_cast<FlightTrack*>(CastEntity_14119FA5C(ent, 0, g_BaseEntityType_142895798, g_TrackType_1428986B8, 0));
    if (!track)
        return;
    u8* cur = ResolveEHandle(self->goalHandle);
    if (HeliCheckTrack_140CB1610(self, track, reinterpret_cast<FlightTrack*>(PointerOps::ThroughCarry(cur))))
        return;
    FlightPosition pos;
    FlightPosition* position = self->vtable->getPosition(self, &pos);
    FlightTrack* goal = HeliBuildPath_140CADF60(self, track, position, 0.0f, false, false);
    if (!goal || (goal->flags & 1))
        return;
    HeliSetGoal_140CB12F0(self, goal);
    self->goalHandle = goal->entity.handle;
    self->hasGoal = 1;
    self->pathState = 0;
    if (self->activateOnGoal && !self->active)
        self->active = 1;
}
} // namespace FlightTracking
