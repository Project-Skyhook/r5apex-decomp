// Server AI translate NPC schedule.
#include "tier0/platform.h"

namespace
{
struct NPC
{
    byte base[0xdc0];
    bool allowTransition;
    byte pad[0x5a6c - 0xdc1];
    int state;
    byte scheduleState[0x5bfc - 0x5a70];
    unsigned flags;
    byte targetState[0x5d7c - 0x5c00];
    int target;
};
}

// @decomp va=0x140ef8e10 symbol=TranslateNPCSchedule status=cleaned name=TranslateNPCSchedule subsys=ai_and_nav
extern "C" DECOMP_NOINLINE int TranslateNPCSchedule(NPC* self, int schedule)
{
    switch (schedule)
    {
    case 2:
        switch (self->state)
        {
        case 2:
            return 9;
        case 3:
            return 19;
        }
        break;
    case 47:
        if (self->flags & 0x200)
            return 46;
        break;
    case 63:
        if (self->allowTransition)
            return 64 + (self->target != -1);
        break;
    }
    return schedule;
}
