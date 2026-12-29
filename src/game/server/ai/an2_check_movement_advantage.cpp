// Server AI check movement advantage.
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

extern "C" AN2NavigationProfile* g_aiProfiles;

// @decomp va=0x140edcb30 symbol=CheckMovementAdvantage status=cleaned name=CheckMovementAdvantage subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool CheckMovementAdvantage(AI* actor, AI* other)
{
    auto* otherController = other->methods->Controller(other);
    if (otherController && otherController->bypass)
        return true;

    const auto* profile = &g_aiProfiles[actor->profile];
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



