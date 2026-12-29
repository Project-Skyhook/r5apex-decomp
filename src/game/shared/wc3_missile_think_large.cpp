// Source Engine game/shared: MissileThink implementation.
#include "tier0/platform.h"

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

struct Vector { float x, y, z; };
using ChangedFn = void (*)(byte*, void*);
extern "C" float* g_Globals_14D4EC368;
extern "C" void Finish_140FC8890(byte*, void*);
extern "C" __declspec(noalias) void SetAngles_140D02300(byte*, const Vector&);
extern "C" __declspec(noalias) void AngleVectors_14042C150(const Vector&, Vector*);
extern "C" __declspec(noalias) void SetVelocity_140D01D90(byte*, const Vector&);
extern "C" void SetNextThink_140B5CEC0(byte*, float, const char*);

// @decomp va=0x140fc8720 symbol=MissileThink_140FC8720 status=cleaned name=MissileThink subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void MissileThink_140FC8720(byte* self)
{
    float time = g_Globals_14D4EC368[4];
    if (time > *reinterpret_cast<float*>(self + 0x24a0))
        return Finish_140FC8890(self, nullptr);
    if (time > *reinterpret_cast<float*>(self + 0x24a4) && self[0x499] != 1)
    {
        (*reinterpret_cast<ChangedFn**>(self))[0x7e8 / 8](self, self + 0x499);
        self[0x499] = 1;
    }

    Vector& current = *reinterpret_cast<Vector*>(self + 0x560);
    Vector angles = current;
    auto& rng = g_Random_14241D000;
    angles.y += rng.methods->RandomFloat(&rng, -20.f, 20.f);
    angles.x += rng.methods->RandomFloat(&rng, -1.f, 8.f);
    SetAngles_140D02300(self, angles);
    Vector forward;
    AngleVectors_14042C150(current, &forward);
    Vector velocity = { forward.x * 1000.f, forward.y * 1000.f, forward.z * 1000.f };
    SetVelocity_140D01D90(self, velocity);
    SetNextThink_140B5CEC0(self, g_Globals_14D4EC368[4] + 0.05f, nullptr);
}
