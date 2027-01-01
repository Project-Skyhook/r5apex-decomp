// @decomp-flags /d2SSAOptimizerCFG- /d2SSAOptimizer-
// @decomp-ltcg
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"
#include <intrin.h>

namespace ClientMovement
{
struct Weapon
{
    byte reserved[0x1300];
    unsigned ownerHandle;
    byte gap[0x1f2c - 0x1304];
    float crouchScale, specialScale, movingScale, airScale;
};

struct Player
{
    byte reserved[0x98];
    byte flags;
    byte pad99[0x140 - 0x99];
    float velocityX, velocityY;
    byte pad148[0x3dc - 0x148];
    unsigned ground;
    int stance;
    byte pad3e4[0x1a44 - 0x3e4];
    int elapsed;
    byte pad1a48[0x262c - 0x1a48];
    int state;
    byte pad2630[0x276d - 0x2630];
    byte grounded;
    byte pad276e[0x2815 - 0x276e];
    byte fast;
    byte pad2816[0x2a7c - 0x2816];
    byte special;
};

struct Entry
{
    byte* entity;
    unsigned serial;
    byte pad[20];
};
extern "C" Entry g_ClientEntries_141F33F58[];
static FORCEINLINE byte* Resolve(const unsigned& handle)
{
    if (handle == ~0u)
        return nullptr;
    const Entry& entry = g_ClientEntries_141F33F58[int(handle & 65535)];
    return entry.serial == (handle >> 16) ? entry.entity : nullptr;
}

extern "C" float Base_140A57500(Weapon*, int);
static FORCEINLINE float Smooth(float t)
{
    t = t < 0.f ? 0.f : (t > 1.f ? 1.f : t);
    return (3.f - 2.f * t) * (t * t);
}

static DECOMP_NOINLINE float Amount_140869500(Player* player)
{
    switch (player->state)
    {
    case 1:
        return 1.f - Smooth(float(player->elapsed) / (player->fast ? 200.f : 400.f));
    case 2:
        return 1.f;
    case 3:
        return Smooth(float(player->elapsed) / 200.f);
    default:
        return 0.f;
    }
}
extern "C" float Air_140865D90(Player*);
extern "C" float Speed_140869BD0(Player*, int);
extern "C" void Update_140620060(Player*);

// @decomp va=0x140a57670 size=468 symbol=MovementFactor_140A57670 status=cleaned name=MovementFactor subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE float MovementFactor_140A57670(Weapon* self, int mode)
{
    byte* owner = Resolve(self->ownerHandle);
    using GetPlayer = Player* (*)(byte*);
    Player* player = owner ? (*reinterpret_cast<GetPlayer**>(owner))[0x550 / 8](owner) : nullptr;
    if (!player)
        return 1.f;
    float base = Base_140A57500(self, mode);
    float amount = Amount_140869500(player);
    float scale = amount * (self->crouchScale - 1.f) + 1.f;
    float air;
    if (!Resolve(player->ground) && !player->grounded)
    {
        float t = Air_140865D90(player);
        air = (self->airScale - 1.f) * t + 1.f;
    }
    else
        air = 1.f;
    if (player->special)
        air = self->specialScale;
    int stance = player->stance <= 0 ? 2 : (player->flags >> 1) & 1;
    float limit = Speed_140869BD0(player, stance);
    Update_140620060(player);
    float y = player->velocityY;
    float x = player->velocityX;
    float speed = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(x * x + y * y)));
    float moving = speed > limit * 0.5f ? self->movingScale : 1.f;
    return scale * base * air * moving;
}
}
