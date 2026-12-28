#include "tier0/platform.h"

namespace
{
struct MovingPlayer
{
    byte pad[0x5a88];
    int stuckLast;
};

struct Movement
{
    void* methods;
    MovingPlayer* player;
    byte pad[0x50];
    bool processing;
    bool suppressStuckCheck;
};
}

// @decomp va=0x140ba42a0 symbol=GameMovement_IsMovingPlayerStuck status=cleaned name=CGameMovement::vfunc_8 subsys=particles
extern "C" DECOMP_NOINLINE bool GameMovement_IsMovingPlayerStuck(Movement* self)
{
    {
        if (!self->processing || self->suppressStuckCheck)
            goto failed;
        MovingPlayer* player = self->player;
        if (!player)
            goto failed;
        if (player->stuckLast > 0)
            return true;
        goto failed;
    }
failed:
    return false;
}
