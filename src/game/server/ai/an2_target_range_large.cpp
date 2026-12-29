// Server AI check target range.
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Vector
{
    float x, y, z;
};
struct CVar
{
    byte pad[0x68];
    float value;
};
struct Globals
{
    byte pad[0x10];
    float time;
};
struct Target
{
    byte pad[0x220];
    float nextCheck;
    float delay;
};
struct NPC
{
    struct Methods
    {
        void* slots[127];
        Target* (*GetTarget)(NPC*);
    }* methods;
    byte pad[0x5a34 - 8];
    unsigned conditions[3];

    bool Has(int bit) const
    {
        return _mm_cvtsi128_si32(_mm_cvtsi32_si128(conditions[bit >> 5] >> (bit & 31))) & 1;
    }
};
extern "C" CVar* g_Range_1427BF5A8;
extern "C" Globals* gpGlobals_14D4EC368;
extern "C" Vector* GetPosition_140E9B940(NPC*, Vector*);
extern "C" bool InRange_140EC8C30(NPC*, Target*, const Vector*, float, bool);
}

// @decomp va=0x140eda220 symbol=CheckTargetRange_140EDA220 status=cleaned name=CheckTargetRange subsys=ai_and_nav
extern "C" DECOMP_NOINLINE int CheckTargetRange_140EDA220(NPC* npc)
{
    Target* target = npc->methods->GetTarget(npc);
    if (!target)
        return 0;
    if (!npc->Has(14) && (!npc->Has(6) || npc->Has(47)))
        return 0;
    float range = g_Range_1427BF5A8->value;
    Vector position;
    if (!InRange_140EC8C30(npc, target, GetPosition_140E9B940(npc, &position), range, false))
        return 0;
    target->nextCheck = gpGlobals_14D4EC368->time + target->delay;
    return 56;
}
