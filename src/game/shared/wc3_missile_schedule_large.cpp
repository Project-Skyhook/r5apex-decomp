// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
// Source Engine game/shared: ScheduleMissileVelocity implementation.
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct ThinkSlot
{
    void (*callback)(byte*);
    byte data[0x10];
    int tick;
    int lastTick;
};

struct GlobalState
{
    byte pad[0x10];
    float time;
    byte unused[0x30];
    float interval;
    byte gap[0x30];
    short* flags;
};
}

extern "C" GlobalState* g_ThinkGlobals_14D4EC368;
extern "C" int FindThink_140B5CCB0(byte*, const char*);
extern "C" int RegisterThink_140B5CD50(byte*, const char*);
extern "C" void UpdateThink_140B5D0B0(byte*, bool);

template<class T>
static FORCEINLINE T& Field(byte* self, size_t offset)
{
    return *reinterpret_cast<T*>(self + offset);
}

static FORCEINLINE int GetIndex(byte* self, const char* name)
{
    int index = FindThink_140B5CCB0(self, name);
    if (index == -1)
        index = RegisterThink_140B5CD50(self, name);
    return index;
}

static FORCEINLINE void Schedule(byte* self, const char* name, void (*callback)(byte*))
{
    int index = GetIndex(self, name);
    Field<ThinkSlot*>(self, 0x98)[index].callback = callback;
    float time = g_ThinkGlobals_14D4EC368->time;
    int tick = time == -1.0f ? -1 : int(0.5f + time / g_ThinkGlobals_14D4EC368->interval);
    index = GetIndex(self, name);
    if (Field<ThinkSlot*>(self, 0x98)[index].tick != tick)
        Field<ThinkSlot*>(self, 0x98)[index].tick = tick;
    UpdateThink_140B5D0B0(self, tick != -1);
}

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

extern "C" void MissileVelocityThink_140FCA470(byte*);

// @decomp va=0x140fca7d0 symbol=ScheduleMissileVelocity_140FCA7D0 status=cleaned name=ScheduleMissileVelocity subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ScheduleMissileVelocity_140FCA7D0(byte* self, const float* first, const float* second)
{
    self[0x24f0] = 1;
    RandomStream* rng = &g_Random_14241D000;
    Field<float>(self, 0x24f4) = rng->methods->RandomFloat(rng, 0.0f, 1.0f);
    Field<float>(self, 0x238c) = first[0];
    Field<float>(self, 0x2390) = first[1];
    Field<float>(self, 0x2394) = first[2];
    Field<float>(self, 0x24bc) = second[0];
    Field<float>(self, 0x24c0) = second[1];
    Field<float>(self, 0x24c4) = second[2];
    Schedule(self, "MissileVelocityThink", MissileVelocityThink_140FCA470);
}
