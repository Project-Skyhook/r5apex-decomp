// Server AI prioritize actor movement.
// @decomp-flags /fp:precise
#include "tier0/platform.h"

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

extern "C" AN2NavigationProfile* g_aiProfiles;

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
    const auto* profile = &g_aiProfiles[actor->profile];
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

