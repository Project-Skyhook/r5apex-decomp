// Server CAI_AssaultBehavior condition gathering helper.
#include "tier0/platform.h"
#include <intrin.h>

namespace AISquad
{
struct Behavior;
struct NPC
{
    void** methods;
    byte pad[0x5980 - 8];
    int* schedule;
    byte pad2[0x5a34 - 0x5988];
    u32 conditions[4];
    byte pad3[0x5bfc - 0x5a44];
    u32 flags;
    byte pad4[0x5cd8 - 0x5c00];
    u32 state;

    void* enemy()
    {
        using GetEnemy = void* (*)(NPC*);
        return reinterpret_cast<GetEnemy>(methods[127])(this);
    }
};
struct Behavior { void** methods; NPC* owner; };
extern void Stop_140EE02B0(Behavior*);
extern bool Check_140EE12F0(Behavior*);
extern bool Arrived_140EE10F0(Behavior*);
}
using namespace AISquad;

// @decomp va=0x140ee1430 symbol=AI_AssaultConditions_140EE1430 status=cleaned name=CAI_AssaultBehavior::AssaultConditions subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void AI_AssaultConditions_140EE1430(Behavior* self)
{
    auto npc = self->owner;
    if ((npc->flags & 0x10000000) && (npc->state & 0x20000))
    {
        Stop_140EE02B0(self);
        npc->conditions[0] |= 0x20000000;
    }
    else if (npc->schedule && *npc->schedule == 126)
    {
        if (Check_140EE12F0(self))
            npc->conditions[0] |= 0x20000000;
        if (Arrived_140EE10F0(self))
        {
            npc->conditions[3] |= 0x40000000;
            _ReadWriteBarrier();
            npc->conditions[3] |= 0x40;
            if (self->owner->enemy())
                npc->conditions[0] |= 0x20000000;
        }
    }
}
