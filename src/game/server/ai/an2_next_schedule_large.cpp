// Server AI select next schedule.
#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct Schedule
{
    int id;
};
struct NPC
{
    byte base[0x5980];
    Schedule* current;
    byte pad0[0x5a34 - 0x5988];
    unsigned conditions[2];
    byte pad1[0x5cd8 - 0x5a3c];
    byte flags[4];
    byte pad2[0x6a68 - 0x5cdc];
    int stage;
    int attempts, repeats;
    int attemptLimit, repeatLimit;

    bool IsSchedule(int id) const
    {
        return current && current->id == id;
    }
};
}

// @decomp va=0x140ef3fa0 symbol=SelectNextSchedule_140EF3FA0 status=cleaned name=SelectNextSchedule subsys=ai_and_nav
extern "C" DECOMP_NOINLINE int SelectNextSchedule_140EF3FA0(NPC* npc)
{
    switch (npc->stage)
    {
    case 0:
        if (npc->IsSchedule(45))
        {
            static_cast<volatile NPC*>(npc)->stage = 1;
            npc->attempts = 0;
            npc->repeats = 0;
            return 41;
        }
        break;
    case 1:
        if (npc->IsSchedule(41) && !(npc->flags[0] & 64))
        {
            npc->stage = 2;
            return 42;
        }
        if (++npc->attempts < npc->attemptLimit)
            return 41;
        break;
    case 2:
        if (npc->IsSchedule(42))
        {
            npc->stage = 3;
            return 43;
        }
        break;
    case 3:
        if (!(reinterpret_cast<byte*>(npc->conditions)[6] & 1) && npc->IsSchedule(43))
        {
            if (_mm_cvtsi128_si32(_mm_cvtsi32_si128(npc->conditions[0] >> 20)) & 1)
            {
                npc->stage = 4;
                return 52;
            }
            return 43;
        }
        break;
    case 4:
        if (++npc->repeats < npc->repeatLimit && npc->IsSchedule(52))
        {
            npc->stage = 3;
            return 43;
        }
        break;
    }
    npc->stage = 0;
    return 0;
}
