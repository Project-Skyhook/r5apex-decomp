#pragma once
#include "vscript/script_variant.h"
#include <intrin.h>

namespace WeaponCallback
{
using ScriptCallback::Variant;
using ScriptCallback::ScriptCall_141055BF0;
using ScriptCallback::g_ServerVM_14D4EA680;

struct Globals
{
    byte pad[0x28];
    float curtime;
    byte pad2[0x4c];
    short* flags;
};

struct RandomStream
{
    struct Methods
    {
        void (*Seed)(RandomStream*, int);
        int (*GetSeed)(RandomStream*);
        void* reserved;
        int (*RandomInt)(RandomStream*, int, int);
    }* methods;
};

extern "C" RandomStream g_Random_14241D000;

extern "C" Globals* g_Globals_14D4EC368;
extern "C" int g_Seed_141725118;
extern "C" int GetSeed_140C40FC0(int, int, int);
extern "C" void* ScriptHandle_140B5EB70(void*);

template<class T>
static FORCEINLINE T& Field(byte* self, int offset)
{
    return *reinterpret_cast<T*>(self + offset);
}

static FORCEINLINE void Seed(const int& index)
{
    if (g_Seed_141725118 != -1)
    {
        int seed = GetSeed_140C40FC0(g_Seed_141725118, index, 0);
        auto& rng = g_Random_14241D000;
        rng.methods->Seed(&rng, seed);
    }
}

static FORCEINLINE void Invoke(byte* self, void*& callback, const int& index)
{
    if (!callback)
        return;
    Seed(index);
    void* handle = ScriptHandle_140B5EB70(self);
    Variant arg;
    arg.flags = 0;
    arg.kind = 35;
    arg.object = handle;
    ScriptCall_141055BF0(g_ServerVM_14D4EA680, callback, &arg, 1, nullptr, nullptr);
}
}
