// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "vscript/script_variant.h"
#include <intrin.h>

namespace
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
    }* methods;
};

extern "C" RandomStream g_Random_14241D000;

extern "C" Globals* g_Globals_14D4EC368;
extern "C" byte* g_Head_14D4EE8A0;
extern "C" int g_Seed_141725118;
extern "C" int g_Index_14172CCBC;
extern "C" int GetSeed_140C40FC0(int, int, int);
extern "C" void* ScriptHandle_140B5EB70(void*);

template<class T>
static FORCEINLINE T& Field(byte* self, int offset)
{
    return *reinterpret_cast<T*>(self + offset);
}
}

// @decomp va=0x140fb84c0 size=330 symbol=StartSmartAmmo_140FB84C0 status=cleaned subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void StartSmartAmmo_140FB84C0(byte* self)
{
    if (self[0x1338] != 1)
    {
        short index = Field<short>(self, 0x58);
        if (index != -1)
            _InterlockedOr16(g_Globals_14D4EC368->flags + 32 + index, 0x200);
        self[0x1338] = 1;
    }
    if (self[0x234c])
    {
        float now = g_Globals_14D4EC368->curtime;
        float& time = Field<float>(self, 0x144c);
        if (time != now)
        {
            using Changed = void (*)(byte*, void*);
            Field<Changed*>(self, 0x1340)[0](self + 0x1340, &time);
            time = now;
        }
    }
    if (!Field<byte*>(self, 0x29e8) && !Field<byte*>(self, 0x29f0) && g_Head_14D4EE8A0 != self)
    {
        if (g_Head_14D4EE8A0)
            Field<byte*>(g_Head_14D4EE8A0, 0x29f0) = self;
        Field<byte*>(self, 0x29e8) = g_Head_14D4EE8A0;
        g_Head_14D4EE8A0 = self;
    }
    if (Field<void*>(self, 0x17a0))
    {
        if (g_Seed_141725118 != -1)
        {
            int seed = GetSeed_140C40FC0(g_Seed_141725118, g_Index_14172CCBC, 0);
            auto& rng = g_Random_14241D000;
            rng.methods->Seed(&rng, seed);
        }
        void* handle = ScriptHandle_140B5EB70(self);
        auto* vm = g_ServerVM_14D4EA680;
        Variant arg;
        arg.kind = 35;
        arg.flags = 0;
        static_cast<void* volatile&>(arg.object) = handle;
        void* callback = Field<void*>(self, 0x17a0);
        ScriptCall_141055BF0(vm, callback, &arg, 1, nullptr, nullptr);
    }
}
