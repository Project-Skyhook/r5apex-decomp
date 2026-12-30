// @decomp-flags /fp:precise
#include "mathlib/vector.h"
#include <intrin.h>
#include <cmath>

namespace
{
struct Input { byte pad[0x24]; Vector2D move; };
struct Item { byte pad[0x248c]; bool active; };
struct Player
{
    byte pad[0x1881];
    bool busy;
    byte gap[0x25dc - 0x1882];
    int flags, reserved, state;
    byte gap2[0x262c - 0x25e8];
    u32 action;
    byte gap3[0x2815 - 0x2630];
    bool overrideAction;
    byte gap4[0x2cc0 - 0x2816];
    Input fallback;
    byte gap5[0x2f50 - 0x2cc0 - sizeof(Input)];
    Input* input;
};
extern "C" bool Blocked_140864C40(Player*, int);
extern "C" Item* GetItem_1407D0870(Player*);
extern "C" bool CheckAction_140861860(Player*);
}

// @decomp va=0x140865160 symbol=CanUseMovementInput_140865160 status=cleaned name=CanUseMovementInput subsys=client_entities
extern "C" DECOMP_NOINLINE bool CanUseMovementInput_140865160(Player* player)
{
    Item* item;
    Input* input = player->input ? player->input : &player->fallback;
    float y = input->move.y, x = input->move.x;
    float lengthSquared = x*x + y*y;
    if (lengthSquared < 0.8f * 0.8f)
        goto blocked;
    if (lengthSquared != 0 && x / _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(lengthSquared))) < -0.707f)
        goto blocked;
    if (Blocked_140864C40(player, player->state))
        goto blocked;
    item = GetItem_1407D0870(player);
    if (item && item->active && (player->busy || (player->flags & 0x30000)))
        goto blocked;
    if (CheckAction_140861860(player) && !player->overrideAction && player->action - 1 <= 1)
        goto blocked;
    return true;
blocked:
    return false;
}
