// @decomp-flags /fp:precise
#include "mathlib/vector.h"
#include <intrin.h>

namespace
{
struct Globals
{
    byte pad[16];
    float curtime;
};
struct NPC
{
    struct Methods
    {
        void* slots[426];
        const Vector* (*LastKnown)(NPC*);
        const Vector* (*LastSeen)(NPC*);
    }* methods;
    byte pad[0x5a34 - 8];
    unsigned conditions;
};
extern "C" Globals* gpGlobals_14D4EC368;
extern "C" float LastTime_140EA47B0(NPC*);
}

// @decomp va=0x140ea46a0 symbol=ChooseEnemyPosition_140EA46A0 status=cleaned name=sub_140ea46a0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE const Vector* ChooseEnemyPosition_140EA46A0(NPC* npc)
{
    const Vector* known = npc->methods->LastKnown(npc);
    if (!(static_cast<byte>(npc->conditions >> 13) & 1) &&
        gpGlobals_14D4EC368->curtime - LastTime_140EA47B0(npc) < 8.0f)
    {
        const Vector* seen = npc->methods->LastSeen(npc);
        const float x = seen->x;
        const float y = seen->y;
        const float dy = y - known->y;
        _ReadBarrier();
        const float z = seen->z;
        const float dz = z - known->z;
        const float dx = x - known->x;
        if (dx * dx + dy * dy + dz * dz < 40000.0f)
            return seen;
    }
    return known;
}
