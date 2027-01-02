// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"
#include <intrin.h>
#include <math.h>

namespace ClientPlayerDecay
{
struct Vector { float x, y, z; };
struct Player
{
    byte data[0x1a6c];
    float speed;
    byte pad[0x2098-0x1a70];
    Vector velocity;
};
struct Globals { byte data[0x30]; float frametime; };
extern "C" Globals* g_Globals_14171F448;
extern "C" Vector g_Zero_167215060;

// @decomp va=0x14085ed70 symbol=DecayVelocity_14085ED70 status=cleaned name=sub_14085ed70 subsys=client_entities
extern "C" DECOMP_NOINLINE void DecayVelocity_14085ED70(Player* player)
{
    Vector v = player->velocity;
    if (g_Zero_167215060.x == v.x && g_Zero_167215060.y == v.y && g_Zero_167215060.z == v.z)
        return;
    float lenSq = v.x*v.x + v.y*v.y + v.z*v.z;
    float speed = player->speed;
    float length = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(lenSq)));
    float frame = g_Globals_14171F448->frametime;
    float decay = expf(-10.f * (0.f > frame ? 0.f : frame));
    float bound = speed * 2.f;
    float clamped = bound < length ? bound : length;
    float next = clamped * decay + (1.f - decay) * 0.f;
    if (next <= 0.f || length <= 0.f)
    {
        player->velocity.x = g_Zero_167215060.x;
        player->velocity.y = g_Zero_167215060.y;
        player->velocity.z = g_Zero_167215060.z;
    }
    else
    {
        float scale = next / length;
        float x = scale * v.x;
        v.y = scale * v.y;
        player->velocity.x = x;
        v.z = scale * v.z;
        player->velocity.y = v.y;
        player->velocity.z = v.z;
    }
}
}
