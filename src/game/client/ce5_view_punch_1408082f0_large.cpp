// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast
#include "tier0/platform.h"
#include <intrin.h>

// ---------------------------------------------------------------------------
// Source Engine client entities: ViewPunch.
// ---------------------------------------------------------------------------

namespace ClientViewPunch
{
struct RandomStream
{
    virtual void SetSeed(int) = 0;
    virtual void Reserved() = 0;
    virtual float RandomFloat(float, float) = 0;
};
struct Vector { float x,y,z; };
struct Player
{
    byte data[0x20b0];
    Vector velocity, angles, localVelocity;
    byte pad[0x2240 - 0x20d4];
    byte* settings;
};
extern "C" RandomStream* g_Random_14D415020;
extern "C" int g_Seed_14171FB20;
extern "C" int SharedSeed_140C40FC0(int, int, int);
extern "C" bool g_Predicting_1423312E8;
extern "C" bool g_FirstPrediction_1423312F8;
extern "C" byte g_Effects_141F06DE0[];
extern "C" void Play_1409A68F0(const char*, void*, int);
extern "C" Vector g_ZeroAngles_167215070;

static FORCEINLINE float Sample(int key)
{
    RandomStream* stream = g_Random_14D415020;
    stream->SetSeed(SharedSeed_140C40FC0(g_Seed_14171FB20, key, 0));
    return stream->RandomFloat(-.5f, .5f);
}

static FORCEINLINE void Apply(Player* player, Vector value)
{
    player->velocity.x += value.x * 20.f;
    player->velocity.y += value.y * 20.f;
    player->velocity.z += value.z * 20.f;
    player->localVelocity.x += value.x * .2f * 20.f;
    player->localVelocity.y += value.y * .2f * 20.f;
    player->localVelocity.z += value.z * .2f * 20.f;
    player->angles.x += g_ZeroAngles_167215070.x;
    player->angles.y += g_ZeroAngles_167215070.y;
    player->angles.z += g_ZeroAngles_167215070.z;
}

extern "C" u32 g_EffectOffset_142386788;

// @decomp va=0x1408082f0 symbol=ViewPunch_1408082F0 status=cleaned name=ViewPunch subsys=client_entities
extern "C" DECOMP_NOINLINE void ViewPunch_1408082F0(Player* player)
{
    float x = Sample(0x76704A58);
    float y = Sample(0x76704A59);
    float z = Sample(0x76704A5A);
    Apply(player, {10.f + x * 3.f, 0.f + y * 10.f, 0.f + z * 10.f});
    _ReadWriteBarrier();
    const char* effect = *reinterpret_cast<const char**>(player->settings + g_EffectOffset_142386788);
    if ((!g_Predicting_1423312E8 || g_FirstPrediction_1423312F8) && *effect)
        Play_1409A68F0(effect, g_Effects_141F06DE0, 0);
}
}
