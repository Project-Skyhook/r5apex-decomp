// @decomp-remove-flag /fp:fast
// @decomp-flags /fp:precise
// Distribute a screen shake with distance falloff and team scaling.
#include "tier0/platform.h"
#include <intrin.h>

namespace Screens
{
struct Globals
{
    byte pad[0x34];
    int maxPlayers;
    byte gap[0x78 - 0x38];
    byte* data;
};
struct Player
{
    byte pad[0x234];
    u32 flags;
    byte gap[0x594 - 0x238];
    int team;
    byte gap2[0xae8 - 0x598];
    u64 realms;
    byte gap3[0x6300 - 0xaf0];
    int state;
};
struct Filter
{
    Player** list;
    byte pad[16];
    int count;
    FORCEINLINE int Find(Player* player) const
    {
        for (int i = 0; i < count; ++i)
            if (list[i] == player)
                return i;
        return -1;
    }
};
struct Vector { float x, y, z; };
struct Setting { byte pad[0x68]; float value; int enabled; };
extern "C" Setting* enabled_1427B76F8;
extern "C" Setting* maximum_1427AD048;
extern "C" Globals* globals_14D4EC368;
extern "C" const Vector* Position_140BF78F0(Player*, Vector*);
extern "C" bool Friendly_140BB6A40(int, int);
extern "C" void Shake_140E377B0(Player*, float, float, float, int);
static FORCEINLINE float Min(float a, float b)
{
    return _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(a), _mm_set_ss(b)));
}
}
using namespace Screens;

// @decomp va=0x140e37a30 symbol=ShakeArea_140E37A30 status=cleaned name=UTIL_ScreenShake subsys=server_and_world
extern "C" DECOMP_NOINLINE void ShakeArea_140E37A30(const Vector& origin, float amplitude, float frequency, float duration, float radius, int command, bool airborne, Filter* filter, Player* source, float teamScale, u64 mask)
{
    if (!enabled_1427B76F8->enabled)
        return;
    int count = globals_14D4EC368->maxPlayers;
    for (int i = 1; i <= count; ++i, count = globals_14D4EC368->maxPlayers)
    {
        Player* player = nullptr;
        if (i > 0 && i <= count)
        {
            if (short(i) == -1)
                continue;
            player = reinterpret_cast<Player**>(globals_14D4EC368->data + 0x3c040)[short(i)];
            if (!player || player->state == 2)
                continue;
        }
        // Keep the range fallback and the player validity check separate in MSVC.
        u64 address;
        _addcarry_u64(0, 0, (u64)player, &address);
        if (!address)
            continue;
        player = (Player*)address;
        bool grounded = command == 0 || command == 4 || command == 5;
        if (!airborne && grounded && !(player->flags & 1))
            continue;
        if (filter && filter->Find(player) >= 0)
            continue;
        if (!(player->realms & mask) || (source && !(source->realms & player->realms)))
            continue;
        float local = 0.0f;
        if (command != 1)
        {
            Vector point;
            const Vector& pos = *Position_140BF78F0(player, &point);
            float scaled;
            if (0.f >= radius)
                scaled = amplitude;
            else
            {
                float x = pos.x - origin.x;
                float y = pos.y - origin.y;
                float z = pos.z - origin.z;
                float distance = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(x*x + y*y + z*z)));
                float t = _mm_cvtss_f32(_mm_min_ss(_mm_max_ss(_mm_set_ss((distance - 0.f) / (radius - 0.f)), _mm_setzero_ps()), _mm_set_ss(1.f)));
                scaled = amplitude + (0.f - amplitude) * t;
            }
            local = Min(scaled, maximum_1427AD048->value);
            if (source && source != player && Friendly_140BB6A40(source->team, player->team))
                local *= teamScale;
            if (local <= 0.f)
                continue;
        }
        Shake_140E377B0(player, local, frequency, duration, command);
    }
}
