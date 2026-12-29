// @decomp-flags /fp:precise /d2SSAOptimizer-
#include <intrin.h>
#include "tier0/platform.h"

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
