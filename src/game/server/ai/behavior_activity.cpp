#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct BehaviorBridge
{
    byte base[0x104];
    int mode;
    byte modeState[0x294 - 0x108];
    unsigned flags;
    byte targetState[0x414 - 0x298];
    int target;
};
}

// @decomp va=0x140ede1f0 symbol=TranslateBehaviorActivity status=cleaned name=shared_vfunc_ede1f0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE int TranslateBehaviorActivity(const BehaviorBridge* self, int activity)
{
    _addcarry_u32(0, 0, activity, reinterpret_cast<unsigned*>(&activity));
    int result = activity;
    switch (activity)
    {
    case 2:
        switch (self->mode)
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
        if (*(reinterpret_cast<const byte*>(self) - 0x4ba8))
            return 64 + (self->target != -1);
        break;
    }
    return result;
}
