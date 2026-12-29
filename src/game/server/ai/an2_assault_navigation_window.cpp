// Server AI check assault navigation window.
// @decomp-flags /fp:precise
#include "tier0/platform.h"

struct AN2FrameState
{
    byte base[0x10];
    float time;
};

namespace
{
struct Position { float x, y, z; };
struct Navigation
{
    byte prefix[0x18];
    int mode;
};
struct Route
{
    byte prefix[0x30];
    void* current;
};
struct Actor
{
    struct Methods
    {
        void* beforeLeader[0x240 / 8];
        Actor* (*Leader)(Actor*);
        void* beforeEnemy[(0x3f8 - 0x248) / 8];
        Actor* (*Enemy)(Actor*);
        void* beforeGoal[(0xd50 - 0x400) / 8];
        const Position& (*Goal)(Actor*);
    }* methods;
    byte beforePositionFlags[0x230 - 8];
    unsigned positionFlags;
    byte beforePosition[0x450 - 0x234];
    Position position;
    byte beforeNavigationKey[0x15f4 - 0x45c];
    int navigationKey;
    byte beforeMovementFlags[0x5bf8 - 0x15f8];
    unsigned movementFlags;
    byte flags;
    byte beforeNavigation[0x5c28 - 0x5bfd];
    Navigation* navigation;
    void* unused;
    Route* route;
};
struct Behavior
{
    void* methods;
    Actor* owner;
    byte beforeRanges[0xa0 - 0x10];
    float normalRange;
    float activeRange;
    byte beforeActive[0xb2 - 0xa8];
    bool active;
};
}

extern AN2FrameState* g_navigationGroupFrame;
extern "C" void* g_assaultNavigation;
extern "C" void UpdateEntityPosition_140D00790(Actor*);
extern "C" int FindNavigationKey_140CDE7F0(Actor*, int);
extern "C" int GetNavigationKey_140CDE3D0(Actor*);
extern "C" const Position* GetPosition_140B38600(Actor*);
extern "C" bool CheckPositionKey_140EF9B70(Actor*, const Position*, int);
extern "C" bool CheckNavigationConnection_140F1D4C0(void*, int, int, Actor*);
struct AI_ActorRangeVTable;
extern "C" float CAI_BaseNPC_GetWeaponRange28(AI_ActorRangeVTable*);

// @decomp va=0x140ee10f0 symbol=CheckAssaultNavigationWindow status=cleaned name=CheckAssaultNavigationWindow subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool CheckAssaultNavigationWindow(Behavior* behavior)
{
    auto* enemy = behavior->owner->methods->Enemy(behavior->owner);
    const bool active = behavior->active;
    if (!enemy)
    {
        if (active && (behavior->owner->flags & 1))
            return true;
        return false;
    }
    const float range = active ? behavior->activeRange : behavior->normalRange;
    if (range == 0.0f)
        return false;

    auto* actor = behavior->owner;
    const auto& goal = actor->methods->Goal(actor);
    if (static_cast<byte>(actor->positionFlags >> 11) & 1)
        UpdateEntityPosition_140D00790(actor);
    const float dx = actor->position.x - goal.x;
    const float dy = actor->position.y - goal.y;
    const float dz = actor->position.z - goal.z;
    if (dy * dy + dx * dx + dz * dz > range * range)
        return false;
    if (!(actor->movementFlags & 0x1800))
    {
        auto* leader = enemy->methods->Leader(enemy);
        if (leader)
        {
            if (actor->route->current && ((1u << actor->navigation->mode) & 0xe1))
            {
                const int key = FindNavigationKey_140CDE7F0(leader, actor->navigationKey);
                if (!CheckPositionKey_140EF9B70(actor, GetPosition_140B38600(leader), key))
                    return false;
            }
            else
            {
                const int leaderKey = GetNavigationKey_140CDE3D0(leader);
                const int ownKey = GetNavigationKey_140CDE3D0(actor);
                if (leaderKey != -1 && ownKey != -1 && !CheckNavigationConnection_140F1D4C0(g_assaultNavigation, ownKey, leaderKey, actor))
                    return false;
            }
        }
    }
    const float weaponRange = CAI_BaseNPC_GetWeaponRange28(reinterpret_cast<AI_ActorRangeVTable*>(behavior->owner));
    return g_navigationGroupFrame->time - weaponRange < 8.0f;
}
