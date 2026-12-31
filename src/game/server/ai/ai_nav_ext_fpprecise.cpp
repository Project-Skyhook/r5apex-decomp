// @decomp-flags /fp:precise
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <xmmintrin.h>

// --- Merged from an2_assault_navigation_window.cpp ---
namespace src_u0 {
// Server AI check assault navigation window.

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

extern "C" AN2FrameState* gpGlobals_14D4EC368;
extern "C" void* g_Network_14D4ECF30;
extern "C" void UpdateEntityPosition_140D00790(Actor*);
extern "C" int FindNavigationKey_140CDE7F0(Actor*, int);
extern "C" int GetNavigationKey_140CDE3D0(Actor*);
extern "C" const Position* GetPosition_140B38600(Actor*);
extern "C" bool CheckPositionKey_140EF9B70(Actor*, const Position*, int);
extern "C" bool CheckNavigationConnection_140F1D4C0(void*, int, int, void*);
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
                if (leaderKey != -1 && ownKey != -1 && !CheckNavigationConnection_140F1D4C0(g_Network_14D4ECF30, ownKey, leaderKey, actor))
                    return false;
            }
        }
    }
    const float weaponRange = CAI_BaseNPC_GetWeaponRange28(reinterpret_cast<AI_ActorRangeVTable*>(behavior->owner));
    return gpGlobals_14D4EC368->time - weaponRange < 8.0f;
}
} // namespace src_u0

// --- Merged from an2_check_movement_advantage.cpp ---
namespace src_u1 {
// Server AI check movement advantage.

struct AN2NavigationProfile
{
    byte beforeRanges[0x1974];
    float primaryRange;
    float alternativeRange;
    float verticalRange;
    byte beforeThresholds[0x19c4 - 0x1980];
    float reserveFraction;
    float phaseLimit;
    float budgetFraction;
    float heightLimit;
    float phaseFraction;
    float movementFraction;
    float heightDifference;
    byte afterThresholds[0x1e10 - 0x19e0];
};

namespace
{
struct AI
{
    struct Methods
    {
        void* base[0x230 / 8];
        bool (*HasMovementScale)(AI*);
        void* beforeLeader;
        AI* (*Leader)(AI*);
        void* beforeController[(0x480 - 0x248) / 8];
        AI* (*Controller)(AI*);
    }* methods;
    byte beforeMovement[0x488 - 8];
    int movementBase;
    int movement;
    byte beforePosition[0xab8 - 0x490];
    int movementSpent;
    int movementAllowance;
    byte beforeBypass[0xb50 - 0xac0];
    bool bypass;
    byte beforeHeight[0x1638 - 0xb51];
    float height;
    byte beforeCycle[0x1680 - 0x163c];
    int cycle;
    byte beforeProfile[0x5b40 - 0x1684];
    int profile;
    byte beforeScale[0x649c - 0x5b44];
    int scale;
};
}

extern "C" AN2NavigationProfile* g_Settings_165E4B850;

// @decomp va=0x140edcb30 symbol=CheckMovementAdvantage status=cleaned name=CheckMovementAdvantage subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool CheckMovementAdvantage(AI* actor, AI* other)
{
    auto* otherController = other->methods->Controller(other);
    if (otherController && otherController->bypass)
        return true;

    const auto* profile = &g_Settings_165E4B850[actor->profile];
    int otherMovement = other->movement;
    otherController = other->methods->Controller(other);
    const int otherSpent = !otherController ? other->movementSpent : otherController->movementSpent;
    const auto* leader = other->methods->Leader(other);
    if (leader)
    {
        const int cycle = leader->cycle;
        if (cycle > 0)
        {
            const int phase = otherMovement % cycle;
            if (phase > 0 && phase < cycle * profile->phaseFraction)
                return true;
        }
        const bool tooHigh = actor->height - leader->height > profile->heightDifference;
        if (tooHigh)
            return tooHigh;
    }

    auto* controller = actor->methods->Controller(actor);
    const int spent = !controller ? actor->movementSpent : controller->movementSpent;
    controller = actor->methods->Controller(actor);
    const int allowance = !controller ? actor->movementAllowance : controller->movementAllowance;
    const int movement = actor->movement;
    const int base = actor->movementBase;
    if (other->methods->HasMovementScale(other))
    {
        const auto* scaled = other->methods->HasMovementScale(other) ? other : nullptr;
        otherMovement *= scaled->scale;
    }
    const int scale = actor->scale;
    const int weightedMovement = movement * scale;
    const int weightedBase = base * scale;
    const int movementBudget = weightedBase + allowance;
    const int movementOffset = weightedMovement - otherSpent - otherMovement + spent;
    return movementOffset > movementBudget * profile->movementFraction;
}
} // namespace src_u1

// --- Merged from an2_prioritize_actor_movement.cpp ---
namespace src_u2 {
// Server AI prioritize actor movement.

struct AN2NavigationProfile
{
    byte beforeRanges[0x1974];
    float primaryRange;
    float alternativeRange;
    float verticalRange;
    byte beforeThresholds[0x19c4 - 0x1980];
    float reserveFraction;
    float phaseLimit;
    float budgetFraction;
    float heightLimit;
    float phaseFraction;
    float movementFraction;
    float heightDifference;
    byte afterThresholds[0x1e10 - 0x19e0];
};

namespace
{
struct AI
{
    struct Methods
    {
        void* base[0x230 / 8];
        bool (*HasMovementScale)(AI*);
        void* beforeLeader;
        AI* (*Leader)(AI*);
        void* beforeController[(0x480 - 0x248) / 8];
        AI* (*Controller)(AI*);
    }* methods;
    byte beforePriority[0x364 - 8];
    float priority;
    byte beforeMovement[0x488 - 0x368];
    int movementBase;
    int movement;
    byte beforeFlags[0x5b6 - 0x490];
    byte flags;
    byte beforePosition[0xab8 - 0x5b7];
    int movementSpent;
    int movementAllowance;
    byte beforeBypass[0xb50 - 0xac0];
    bool bypass;
    byte beforeHeight[0x1638 - 0xb51];
    float height;
    byte beforeCycle[0x1680 - 0x163c];
    int cycle;
    byte beforeProfile[0x5b40 - 0x1684];
    int profile;
    byte beforeScale[0x649c - 0x5b44];
    int scale;
};
}

extern "C" AN2NavigationProfile* g_Settings_165E4B850;

struct CBaseEntityEx;
extern "C" int CBaseEntity_GetFieldAB8(CBaseEntityEx*);

// @decomp va=0x140edc920 symbol=PrioritizeActorMovement status=cleaned name=PrioritizeActorMovement subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool PrioritizeActorMovement(AI* actor, AI* other)
{
    if (other->priority > actor->priority)
        return true;
    if (actor->priority > other->priority)
        return false;
    const auto* otherController = other->methods->Controller(other);
    if (otherController && otherController->bypass && !(otherController->flags & 1))
        return false;

    auto* controller = actor->methods->Controller(actor);
    const int spent = !controller ? actor->movementSpent : controller->movementSpent;
    controller = actor->methods->Controller(actor);
    const int allowance = !controller ? actor->movementAllowance : controller->movementAllowance;
    const auto* profile = &g_Settings_165E4B850[actor->profile];
    if (static_cast<float>(allowance) > 0.0f && spent > allowance * profile->reserveFraction)
        return false;

    const int cycle = actor->cycle;
    const int movement = actor->movement;
    const int base = actor->movementBase;
    if (cycle > 0)
    {
        const int phase = movement % cycle;
        if (phase > 0 && phase < cycle * profile->phaseLimit)
            return true;
    }
    const auto* leader = other->methods->Leader(other);
    if (leader)
    {
        const bool belowLimit = actor->height - leader->height < profile->heightLimit;
        if (belowLimit)
            return belowLimit;
    }

    int otherMovement = other->movement;
    if (other->methods->HasMovementScale(other))
    {
        const auto* scaled = other->methods->HasMovementScale(other) ? other : nullptr;
        otherMovement *= scaled->scale;
    }
    const int otherTotal = CBaseEntity_GetFieldAB8(reinterpret_cast<CBaseEntityEx*>(other)) + otherMovement;
    const int scale = actor->scale;
    const int weightedBase = base * scale;
    const int weightedMovement = movement * scale;
    const int movementBudget = weightedBase + allowance;
    const int movementOffset = otherTotal - weightedMovement - spent;
    return movementBudget * profile->budgetFraction < movementOffset;
}
} // namespace src_u2

// --- Merged from an3_hint_faces_entity.cpp ---
namespace src_u3 {
// Server AI AI hint faces entity.

namespace AIOrigin
{
struct Vector
{
    float x, y, z;
    void copy(const Vector& v) { x = v.x; y = v.y; z = v.z; }
};
struct Movement { byte pad[0x18]; int mode; };
struct Entity;
extern void Update_140D00790(Entity*);
struct Entry { Entity* ptr; unsigned serial; byte pad[36]; };
extern Entry entries_14241F1A8[];
struct Handle
{
    unsigned value;
    Entity* get() const
    {
        if (value == ~0u)
            return nullptr;
        Entry& entry = entries_14241F1A8[static_cast<unsigned short>(value)];
        return entry.serial == (value >> 16) ? entry.ptr : nullptr;
    }
};
struct Entity
{
    byte pad[0x230];
    unsigned flags;
    byte pad2[0x450 - 0x234];
    Vector origin;
    byte pad3[0xb60 - 0x45c];
    Handle parent;
    byte directionGap[0x10];
    float facingThreshold;

    const Vector& position()
    {
        if (static_cast<byte>(flags >> 11) & 1)
            Update_140D00790(this);
        return origin;
    }
};
extern Vector* World_140C1C060(Vector*, Entity*, const Vector&);
struct Random { void** methods; };
extern Random random_14241D000;
}
using namespace AIOrigin;



extern "C" Vector* AI_HintDirection_140EFD320(Entity*, Vector*);
extern "C" float g_NormalizeNumerator_1415BB7F4;
extern "C" float g_MinLength_163FEA524;

// @decomp va=0x140efd5a0 symbol=AI_HintFacesEntity_140EFD5A0 status=cleaned subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool AI_HintFacesEntity_140EFD5A0(Entity* self, Entity* subject)
{
    struct { Vector origin; Vector scratch; } points;
    points.origin = self->position();
    float startX, startY, startZ;
    if (self->parent.get())
    {
        const Vector& world = *World_140C1C060(&points.scratch, self->parent.get(), points.origin);
        startX = world.x;
        startY = world.y;
        startZ = world.z;
    }
    else
    {
        startZ = points.origin.z;
        startY = points.origin.y;
        startX = points.origin.x;
    }
    const Vector& end = subject->position();
    const float x = end.x - startX;
    const float y = end.y - startY;
    const float z = end.z - startZ;
    const float length = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(y*y + x*x + z*z)));
    const float inverse = g_NormalizeNumerator_1415BB7F4 / _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(length), _mm_load_ss(&g_MinLength_163FEA524)));
    const Vector& direction = *AI_HintDirection_140EFD320(self, &points.scratch);
    const float dot = inverse*y*direction.y + inverse*x*direction.x + inverse*z*direction.z;
    return dot > self->facingThreshold;
}
} // namespace src_u3
