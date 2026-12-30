#include "mathlib/vector.h"

namespace
{
struct Player
{
    byte pad[0x638d];
    byte active;
    byte pad2;
    byte changed;
    byte pad3[0x665d - 0x6390];
    byte status;
    byte pad4[0x6d14 - 0x665e];
    byte primary;
    byte pad5[15];
    byte secondary;
};

struct MoveData
{
    byte pad[0x124];
    Vector origin;
};

struct Movement
{
    void* methods;
    Player* player;
    MoveData* move;
};

extern "C" void Player_GetPos_140BF1A30(Player*, Vector*);
extern "C" void SetMovement_140CFA4A0(Player*, int, int);
extern "C" void MoveHelper_Op_140BA4F30(Movement*, int);
extern "C" byte CheckPlayerStatus_140BF6880(Player*);
}

// @decomp va=0x140b99b60 symbol=MoveHelper_UpdateState_140B99B60 status=cleaned name=MoveHelper_UpdateState subsys=particles
extern "C" DECOMP_NOINLINE void MoveHelper_UpdateState_140B99B60(Movement* self)
{
    Vector pos;
    Player_GetPos_140BF1A30(self->player, &pos);
    MoveData* __restrict move = self->move;
    move->origin.x = pos.x;
    move->origin.y = pos.y;
    move->origin.z = pos.z;
    SetMovement_140CFA4A0(self->player, 2, 0);
    MoveHelper_Op_140BA4F30(self, 0);
    Player* p = self->player;
    p->status = CheckPlayerStatus_140BF6880(p);
    byte active = p->primary || p->secondary;
    if (p->active != active)
    {
        p->active = active;
        p->changed = 1;
    }
}
