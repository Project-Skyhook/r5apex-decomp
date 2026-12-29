// @decomp-flags /fp:precise /d2SSAOptimizer-
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <intrin.h>
#include <cstring>
#include <math.h>

// --- Merged from zq2p_advance_path.cpp ---
namespace src_m0 {
namespace
{
struct Vector { float x, y, z; };
struct Actor { byte prefix[0x554]; Vector position; };
struct Waypoint
{
    Vector point;
    byte beforeFlags[0x20 - 12];
    unsigned flags;
    int type;
    Waypoint* next;
};
struct Path { byte prefix[16]; Waypoint* first; };
struct Navigator
{
    void* methods;
    Actor* owner;
    byte beforeProbe[0x28 - 16];
    void* probe;
    byte beforePath[0x40 - 0x30];
    Path* path;
    byte beforeTime[0xc0 - 0x48];
    float nextCheck;
};
struct Options
{
    unsigned mask;
    float distance, tolerance;
    byte beforePolicy[8];
    int policy;
    void* target;
    bool simplify;
};
struct Trace
{
    int status;
    Vector end;
    byte reserved[16];
    void* blocker;
    byte padding[4];
    float remaining;
    byte tail[16];
};
struct Frame { byte prefix[16]; float time; };
extern "C" const volatile float g_TraceDistance_1415BC068;
extern "C" Frame* g_Frame_14D4EC368;
extern "C" bool Simplify_140F162C0(Navigator*, float);
extern "C" void Probe_140F0A6F0(void*, int, const Vector&, const Vector&, unsigned, void*, float, int, Trace*);
extern "C" void Blocked_140F0EC70(Navigator*, float, Trace*);
extern "C" void Next_140F15820(Navigator*);
}

// @decomp va=0x140f16c40 symbol=TryAdvancePath_140F16C40 status=cleaned name=TryAdvancePath subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool TryAdvancePath_140F16C40(Navigator* nav, Options* options)
{
    if (!nav->path->first || nav->nextCheck > g_Frame_14D4EC368->time)
        return false;
    nav->nextCheck = float(g_Frame_14D4EC368->time + 0.3);
    if (options->simplify && Simplify_140F162C0(nav, 144.0f))
        return true;
    union { Waypoint* first; u64 firstAddress; };
    first = nav->path->first;
    bool checkDistance = !options->simplify || ((!first ? 0 : first->flags) & 0x22);
    u64 owner;
    _addcarry_u64(0, 0, reinterpret_cast<u64>(nav->owner), &owner);
    const Vector& origin = reinterpret_cast<Actor*>(owner)->position;
    float x = nav->path->first->point.x - origin.x;
    float y = nav->path->first->point.y - origin.y;
    float z = nav->path->first->point.z - origin.z;
    float distance = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(y*y + x*x + z*z)));
    if (checkDistance && !(distance < options->distance))
        return false;
    byte atGoal = nav->path->first ? (nav->path->first->flags >> 3) & 1 : 0;
    if (atGoal)
        return false;
    float length = g_TraceDistance_1415BC068;
    union { Waypoint* next; u64 nextAddress; };
    next = const_cast<Waypoint* volatile&>(first->next);
    Trace trace;
    std::memset(&trace, 0, sizeof(trace));
    Probe_140F0A6F0(nav->probe, 2, origin, next->point, options->mask, options->target, length, 0, &trace);
    if (trace.remaining - options->tolerance < 0.01 || (options->policy == 2 && trace.status == -98))
    {
        Next_140F15820(nav);
        return true;
    }
    if (trace.blocker && options->policy == 1)
        Blocked_140F0EC70(nav, options->tolerance - trace.remaining, &trace);
    return false;
}
} // namespace src_m0

// --- Merged from zq2p_primary_combat.cpp ---
namespace src_m1 {
namespace
{
struct Vector { float x, y, z; };
struct Actor;
struct Entry { Actor* actor; unsigned serial; byte pad[36]; };
extern "C" Entry g_Entries_14241F1A8[];
struct Reservation { unsigned slot; float until; };
struct Squad
{
    byte prefix[0x50];
    int count;
    byte beforeEnemy[0xc4 - 0x54];
    unsigned enemy;
    float lastChange;
    byte beforeReservations[0x100 - 0xcc];
    Reservation reservations[2];
};
struct Behavior { byte prefix[0x4c]; int state; };
struct Actor
{
    struct Methods
    {
        void* prefix[0x3f8 / 8];
        Actor* (*Enemy)(Actor*);
        void* beforeGoal[(0xd50 - 0x400) / 8];
        const Vector* (*GoalPosition)(Actor*);
        void* beforeCheck[(0xdc0 - 0xd58) / 8];
        bool (*Check)(Actor*, Actor*);
    }* methods;
    byte prefix[0x5a08 - 8];
    Behavior* behavior;
    byte beforeConditions[0x5a34 - 0x5a10];
    unsigned conditions, flags;
    byte beforeSquad[0x5dd0 - 0x5a3c];
    Squad* squad;
    byte beforeAssignment[0x5de4 - 0x5dd8];
    int assignment;
    float distance;
    int unused;
    int assignedNode;
};
struct Frame { byte prefix[0x10]; float time; };
struct Slots { int target; unsigned words[4]; };
extern "C" Frame* g_Frame_14D4EC368;
extern "C" float EstimateRouteLength_140F2A2A0(Actor*, const Vector*);
extern "C" Slots* GetSlots_140CA5FE0(Squad*, Actor*);
extern "C" bool CheckSquadDistance_140EF36B0(Actor*);

static FORCEINLINE bool CanReserve(Squad* squad)
{
    if (!squad)
        return true;
    const float time = g_Frame_14D4EC368->time;
    if (time - squad->lastChange < 0.5f)
        return false;
    union { unsigned handle; struct { unsigned keyIndex:16; unsigned serial:16; }; };
    handle = squad->enemy;
    if (handle == ~0u)
        return true;
    Entry& entry = g_Entries_14241F1A8[size_t(keyIndex)];
    if (entry.serial != serial)
        return true;
    Actor* target = entry.actor;
    if (!target)
        return true;
    for (s64 i = 0; i < 2; ++i)
    {
        Reservation& reservation = squad->reservations[i];
        if (reservation.until > time && reservation.slot - 1 <= 2)
            return false;
    }
    for (int slot = 1; slot <= 3; ++slot)
        if (GetSlots_140CA5FE0(squad, target)->words[s64(slot) >> 5] & (1u << (slot & 31)))
            return false;
    return true;
}
}

// @decomp va=0x140ef38e0 symbol=SelectPrimaryCombatSchedule_140EF38E0 status=cleaned name=SelectPrimaryCombatSchedule subsys=ai_and_nav
extern "C" DECOMP_NOINLINE int SelectPrimaryCombatSchedule_140EF38E0(Actor* actor)
{
    if (actor->assignedNode != -1 && !(byte(actor->flags >> 10) & 1))
        return 0;
    if (byte(actor->flags >> 10) & 1)
        return 40;
    bool advance = !(byte(actor->flags >> 3) & 1) && !actor->methods->Check(actor, actor->methods->Enemy(actor));
    if (actor->methods->Enemy(actor) && actor->squad && actor->squad->count > 2 && actor->assignment == 3)
    {
        if (EstimateRouteLength_140F2A2A0(actor, actor->methods->GoalPosition(actor)) > actor->distance * 1.1f)
            return 37;
        if (advance)
            return 12;
        if (CanReserve(actor->squad))
            return 73;
    }
    else if (advance && !(actor->behavior && actor->behavior->state == 2) && !(actor->behavior && actor->behavior->state == 1))
    {
        if (!actor->squad || actor->assignment == 1)
            return 40;
        if (actor->assignment == 2 && (byte(actor->conditions >> 7) & 1))
            return CheckSquadDistance_140EF36B0(actor) ? 20 : 12;
    }
    int result = 0;
    if (!(byte(actor->flags >> 12) & 1))
        result = 40;
    return result;
}
} // namespace src_m1

// --- Merged from zqan_local.cpp ---
namespace src_m2 {
namespace
{
struct Node { byte pad[0x24]; float height; };
extern "C" Node g_defaultNode_1427C0300;
struct Network
{
    byte pad[0x1068];
    int count;
    Node** nodes;

    FORCEINLINE Node* At(int index) const
    {
        if (index >= 0 && index < count)
            return nodes[index];
        if (count == 0)
            return &g_defaultNode_1427C0300;
        return nodes[0];
    }
};
struct Vector { float x,y,z; };
struct Actor { byte pad[0x5bf8]; unsigned modes; };
struct Finder { void* methods; Actor* actor; byte pad[0x18]; Network* network; };
extern "C" void* BuildPath_140F2E2D0(Finder*, int, Vector*, Vector*, void*, int, int, unsigned, float, float, float);
extern "C" void* BuildDirect_140F2E0E0(Finder*, int, Vector*, Vector*, void*, int, int, unsigned, float);
}

// @decomp va=0x140f2f6a0 symbol=FindLocalRoute_140F2F6A0 status=cleaned name=FindLocalRoute subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void* FindLocalRoute_140F2F6A0(Finder* self, Vector* start, Vector* end, void* target, int type, int index, unsigned flags, float limit)
{
    float height; if (index != -1) height = self->network->At(index)->height; else height = 0.f;
    void* path;
    if (flags & 1)
    {
        path = BuildPath_140F2E2D0(self, 0, start, end, target, type, index, flags, height, limit, 300.f);
        if (path) return path;
    }
    if (flags & 4)
    {
        path = BuildPath_140F2E2D0(self, 2, start, end, target, type, index, flags, height, limit, 9000.f);
        if (path) return path;
    }
    if ((flags & 16) && (self->actor->modes & 16))
    {
        path = BuildPath_140F2E2D0(self, 4, start, end, target, type, index, flags, height, limit, 300.f);
        if (path) return path;
    }
    if ((flags & 2) && (self->actor->modes & 2))
    {
        float x = start->x - end->x;
        float y = start->y - end->y;
        float z = start->z - end->z;
        if (!(float(fabs(double(z))) <= 24.f && _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(x*x + y*y))) <= 360000.f))
        {
            path = BuildDirect_140F2E0E0(self, 1, start, end, target, type, index, 2, height);
            if (path) return path;
        }
    }
    if ((flags & 8) && (self->actor->modes & 8))
    {
        path = BuildDirect_140F2E0E0(self, 3, start, end, target, type, index, 4, height);
        if (path) return path;
    }
    return nullptr;
}
} // namespace src_m2
