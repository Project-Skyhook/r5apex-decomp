#include "tier0/platform.h"
#include "tier0/pointer_bits.h"

namespace
{
struct Player
{
    struct Methods
    {
        void* reserved[0x4b8 / 8];
        bool (*CanProcess)(Player*);
    }* methods;
    byte pad08[0x38c];
    u32 mask;
    byte pad398[0x690];
    u32 modeFlags;
    bool hasMode;
    byte padA2d;
    bool alternate;
    byte padA2f[0x3063];
    bool actionState;
};
static_assert(offsetof(Player, modeFlags) == 0xa28, "Player mode flag offset");
static_assert(offsetof(Player, actionState) == 0x3a92, "Player action-state offset");

struct Cvar
{
    byte reserved[0x6c];
    int value;
};
extern "C" Cvar* g_Mode_141F10E28;
}

// @decomp va=0x1406783e0 symbol=PlayerCanProcessAction_1406783E0 status=cleaned name=C_Player::vfunc_135 subsys=client_entities
extern "C" DECOMP_NOINLINE bool PlayerCanProcessAction_1406783E0(Player* self)
{
    self = PointerOps::ThroughSimd(self);
    if (g_Mode_141F10E28->value)
    {
        if (self->alternate)
            return false;
    }
    else
    {
        if (self->alternate && self->hasMode)
        {
            if (!(self->modeFlags & 0x800))
                return false;
        }
    }

    const u32 shifted = _mm_cvtsi128_si32(_mm_cvtsi32_si128(self->mask >> 17));
    if (shifted & 1)
        return false;
    if (!self->methods->CanProcess(self))
        return false;
    if (!self->actionState)
        return false;
    _ReadBarrier();
    return true;
}
