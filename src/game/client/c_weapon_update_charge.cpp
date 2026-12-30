#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Weapon
{
    byte pad[0x130c];
    float charge;
    float activeCharge;
    byte pad1314[0x166c - 0x1314];
    int mode;
    int primary;
    int secondary;
    byte pad1678[0x18a4 - 0x1678];
    int state;
    byte pad18A8[0x19f1 - 0x18a8];
    u8 disabled;
    byte pad19F2[0x27e0 - 0x19f2];
    int blocked;
    byte pad27E4[0x2a4c - 0x27e4];
    int amount;
};
}

// @decomp va=0x140a3e6b0 size=90 status=cleaned symbol=UpdateCharge_140A3E6B0 name=UpdateCharge subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void UpdateCharge_140A3E6B0(Weapon* self)
{
    s32 val = (self->mode > 0)
        ? self->primary
        : self->secondary;
    self->amount = val;
    self = reinterpret_cast<Weapon*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(self))));
    if ((self->state > 0 ||
        (self->blocked == 0 && self->disabled == 0)) &&
        self->amount > 0)
    {
        self->activeCharge = self->charge;
    }
    else
    {
        self->activeCharge = 0.0f;
    }
}
