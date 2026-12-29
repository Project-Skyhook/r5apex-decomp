// Registers effect names and runs script and system precache callbacks.
#include "tier0/platform.h"

namespace
{
struct StringTable
{
    struct
    {
        void* pad[8];
        int (*AddString)(StringTable*, bool, const char*, int, const void*);
    }* methods;

    FORCEINLINE void AddString(const char* name)
    {
        methods->AddString(this, true, name, -1, nullptr);
    }
};
struct Globals
{
    byte pad[0x70];
    int mode;
};
struct System
{
    struct
    {
        void* pad[24];
        void (*Precache)(System*);
    }* methods;
};
struct VM;

extern "C" StringTable* g_EffectDispatch_14D4ECBF8;
extern "C" VM* g_ScriptVM_14D4EA680;
extern "C" Globals* g_ServerGlobals_14D4EC368;
extern "C" void* g_PrecacheCallback_141729368;
extern "C" System** g_Systems_165C56460;
extern "C" int g_SystemCount_165C56478;
extern "C" void RunPrecacheCallback_141055BF0(VM*, void*, void*, int, void*, void*);
}

// @decomp va=0x140bb3b90 symbol=PrecacheEffectDispatch_140BB3B90 status=cleaned name=PrecacheEffectDispatch subsys=particles
extern "C" DECOMP_NOINLINE void PrecacheEffectDispatch_140BB3B90()
{
    g_EffectDispatch_14D4ECBF8->AddString("ParticleEffect");
    g_EffectDispatch_14D4ECBF8->AddString("ParticleEffectStop");
    g_EffectDispatch_14D4ECBF8->AddString("Impact");
    g_EffectDispatch_14D4ECBF8->AddString("MissileImpact");
    g_EffectDispatch_14D4ECBF8->AddString("MissileAirBurst");
    g_EffectDispatch_14D4ECBF8->AddString("RagdollImpact");
    g_EffectDispatch_14D4ECBF8->AddString("SplashImpact");
    g_EffectDispatch_14D4ECBF8->AddString("ExplodeImpact");
    g_EffectDispatch_14D4ECBF8->AddString("watersplash");
    g_EffectDispatch_14D4ECBF8->AddString("waterripple");
    g_EffectDispatch_14D4ECBF8->AddString("bloodimpact");
    g_EffectDispatch_14D4ECBF8->AddString("PlayWeaponParticleEffect");
    g_EffectDispatch_14D4ECBF8->AddString("StopWeaponParticleEffect");
    g_EffectDispatch_14D4ECBF8->AddString("GameMovementImpactEvent");

    auto* vm = g_ScriptVM_14D4EA680;
    if (!vm)
        return;
    if (g_ServerGlobals_14D4EC368->mode != 1 && g_PrecacheCallback_141729368)
        RunPrecacheCallback_141055BF0(vm, g_PrecacheCallback_141729368, nullptr, 0, nullptr, nullptr);
    for (int i = 0; i < g_SystemCount_165C56478; ++i)
    {
        auto* system = (i >= 0 && i < g_SystemCount_165C56478) ? g_Systems_165C56460[i] : nullptr;
        system->methods->Precache(system);
    }
}
