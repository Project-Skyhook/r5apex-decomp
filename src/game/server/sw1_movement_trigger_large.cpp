// Server CTriggerPlayerMovement helpers: movement start touch and movement end touch.
#include "tier0/platform.h"

namespace
{
struct NetworkField
{
    virtual void Changed(void*) = 0;
};

template<bool entering>
static FORCEINLINE void UpdateMovement(byte* trigger, byte* player)
{
    using PassesFilter = bool (*)(byte*, byte*);
    using IsPlayer = bool (*)(byte*);
    if (!(*reinterpret_cast<PassesFilter**>(trigger))[0x8c8 / 8](trigger, player) ||
        !player || !(*reinterpret_cast<IsPlayer**>(player))[0x2e8 / 8](player))
        return;
    auto& flags = *reinterpret_cast<u32*>(trigger + 0x5b4);
    auto& buttons = *reinterpret_cast<int*>(player + 0x60f0);
    if (byte(flags >> 11) & 1)
    {
        if (entering)
            buttons |= 4;
        else
            buttons &= ~4;
    }
    if (byte(flags >> 12) & 1)
    {
        if (entering)
            buttons |= 0x8000;
        else
            buttons &= ~0x8000;
    }
    if ((byte(flags >> 7) & 1) && player[0x5b04] != !entering)
    {
        reinterpret_cast<NetworkField*>(player + 0x5a90)->Changed(player + 0x5b04);
        player[0x5b04] = !entering;
    }
}
}

// @decomp va=0x140c3aee0 symbol=MovementStartTouch_140C3AEE0 status=cleaned name=CTriggerPlayerMovement::vfunc_129 subsys=server_and_world
extern "C" void MovementStartTouch_140C3AEE0(byte* trigger, byte* player)
{
    UpdateMovement<true>(trigger, player);
}

// @decomp va=0x140c3af80 symbol=MovementEndTouch_140C3AF80 status=cleaned name=CTriggerPlayerMovement::vfunc_131 subsys=server_and_world
extern "C" void MovementEndTouch_140C3AF80(byte* trigger, byte* player)
{
    UpdateMovement<false>(trigger, player);
}
