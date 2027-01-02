#include <intrin.h>
// @decomp-ltcg
// @decomp-flags /fp:precise
#include "mathlib/vector.h"
#include "game/client/entity_root_parent.h"

static DECOMP_NOINLINE u8* GetMoveParent_1407D8850(u8* entity)
{
    return FindRootParent(entity);
}

namespace
{
struct View
{
    byte pad[0x18a];
    bool useCached;
    byte pad2[0x228 - 0x18b];
    Vector cached;
};
struct Player
{
    byte pad[0x7fc];
    bool interpolate;
    byte pad2[0x20ec - 0x7fd];
    Vector velocity;
    byte pad3[0x2cc0 - 0x20f8];
    View fallback;
    byte gap[0x2f50 - 0x2cc0 - sizeof(View)];
    View* view;
};
struct Globals { byte pad[0x20]; float time; };
extern "C" Globals* g_Globals_14171F448;
extern "C" bool g_Enabled_1423312E8;
extern "C" void GetPosition_140858710(Player*, Vector*, bool);

}

// @decomp va=0x14085f210 symbol=GetInterpolatedPosition_14085F210 status=cleaned name=GetInterpolatedPosition subsys=client_entities
extern "C" DECOMP_NOINLINE Vector* GetInterpolatedPosition_14085F210(Player* __restrict player, Vector* out, u8* target)
{
    View* view = player->view ? player->view : &player->fallback;
    if (view->useCached)
    {
        out->x = view->cached.x;
        out->y = view->cached.y;
        out->z = view->cached.z;
        return out;
    }
    Vector origin;
    GetPosition_140858710(player, &origin, true);
    float x = origin.x, y = origin.y, z = origin.z;
    out->x = x;
    out->y = origin.y;
    out->z = origin.z;
    if (player->interpolate && target && g_Enabled_1423312E8)
    {
        u8* parent = GetMoveParent_1407D8850(target);
        if (parent && (byte(*reinterpret_cast<u32*>(parent + 0x394) >> 7) & 1))
        {
            float dt = g_Globals_14171F448->time - 1.0f;
            out->x = x - dt * player->velocity.x;
            out->y = y - dt * player->velocity.y;
            out->z = z - dt * player->velocity.z;
        }
    }
    return out;
}
