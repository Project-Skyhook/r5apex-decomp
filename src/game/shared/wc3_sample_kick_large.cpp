// Source Engine game/shared: SampleKick implementation.
#include "tier0/platform.h"

struct Kick
{
    float pitch, yaw;
    float pitchRange, yawRange;
};

struct KickPattern
{
    byte pad[0x24];
    Kick kicks[1];
};

struct RandomStream
{
    struct Methods
    {
        void (*Seed)(RandomStream*, int);
        void* unused;
        float (*RandomFloat)(RandomStream*, float, float);
        int (*RandomInt)(RandomStream*, int, int);
    }* methods;
};

extern "C" RandomStream g_Random_14241D000;

// @decomp va=0x14100d530 symbol=SampleKick_14100D530 status=cleaned name=SampleKick subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void SampleKick_14100D530(const KickPattern* pattern, float scale, int index, int seed, float* yaw, float* pitch)
{
    const Kick kick = pattern->kicks[index];
    RandomStream* rng = &g_Random_14241D000;
    rng->methods->Seed(rng, seed);
    const float yawSign = rng->methods->RandomInt(rng, 0, 1) == 0 ? -1.f : 1.f;
    *yaw = (rng->methods->RandomFloat(rng, 0.f, kick.yawRange * 0.5f) * yawSign + kick.yaw) * scale;
    const float pitchSign = rng->methods->RandomInt(rng, 0, 1) == 0 ? -1.f : 1.f;
    *pitch = (rng->methods->RandomFloat(rng, 0.f, kick.pitchRange * 0.5f) * pitchSign + kick.pitch) * scale;
}
