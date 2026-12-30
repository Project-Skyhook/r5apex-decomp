// @decomp-flags /fp:precise
#include "mathlib/vector.h"
#include <intrin.h>
#include <cmath>

namespace
{
struct Input { byte pad[0x24]; Vector2D move; };
struct Item { byte pad[0x23fc]; bool active; };
struct Player
{
    byte pad[0x5a61];
    bool busy;
    byte gap[0x60dc - 0x5a62];
    int state, flags;
    byte gap2[0x639c - 0x60e4];
    Input fallback;
    byte gap3[0x6578 - 0x639c - sizeof(Input)];
    Input* input;
    byte gap4[0x65f0 - 0x6580];
    u32 action;
    byte gap5[0x67c5 - 0x65f4];
    bool overrideAction;
};
extern "C" bool Blocked_140BED400(Player*, int);
extern "C" Item* GetItem_140B54880(Player*);
extern "C" bool CheckAction_140BE96C0(Player*);
}

// @decomp va=0x140bed930 symbol=CanUseMovementInput_140bed930 status=cleaned name=CanUseMovementInput subsys=server_and_world
extern "C" DECOMP_NOINLINE bool CanUseMovementInput_140bed930(Player* player)
{
    Item* item;
    Input* input = player->input ? player->input : &player->fallback;
    float y = input->move.y, x = input->move.x;
    float lengthSquared = x*x + y*y;
    if (lengthSquared < 0.8f * 0.8f)
        goto blocked;
    if (lengthSquared != 0 && x / _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(lengthSquared))) < -0.707f)
        goto blocked;
    if (Blocked_140BED400(player, player->state))
        goto blocked;
    item = GetItem_140B54880(player);
    if (item && item->active && (player->busy || (player->flags & 0x30000)))
        goto blocked;
    if (CheckAction_140BE96C0(player) && !player->overrideAction && player->action - 1 <= 1)
        goto blocked;
    return true;
blocked:
    return false;
}
