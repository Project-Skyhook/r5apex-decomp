// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
// Source Engine game/shared: UpdateAmmoRegen implementation.
#include "tier0/platform.h"

extern "C" byte* g_WeaponGlobals_14D4EC368;
#include <intrin.h>

template<class T>
static FORCEINLINE T& Field(byte* self, size_t offset)
{
    return *reinterpret_cast<T*>(self + offset);
}


namespace
{
struct ScriptArg
{
    union { void* object; byte value; };
    int pad;
    int type;
};
struct Random
{
    void (**methods)(Random*, int);
};
}
extern "C" Random g_Random_14241D000;
extern "C" int g_Seed_141725118;
extern "C" int MakeSeed_140C40FC0(int, int, int);
extern "C" void* g_ScriptVM_14D4EA680;
extern "C" void* ScriptHandle_140B5EB70(byte*);
extern "C" void InvokeCallback_141055BF0(void*, void*, ScriptArg*, int, ScriptArg*, void*);

extern "C" int g_RegenSeed_14172CC8C;
extern "C" int RegenAmmo_14101CFC0(byte*);
extern "C" int RegenContinuous_14101D3F0(byte*);

static FORCEINLINE void SetTime(byte* self, size_t offset, float value, byte*& globals)
{
    if (Field<float>(self, offset) != value)
    {
        short index = Field<short>(self, 0x58);
        if (index != -1)
        {
            _InterlockedOr16(Field<short*>(globals, 0x78) + 0x20 + index, 0x200);
            globals = g_WeaponGlobals_14D4EC368;
        }
        _ReadWriteBarrier();
        Field<float>(self, offset) = value;
    }
}

// @decomp va=0x14101d800 symbol=UpdateAmmoRegen_14101D800 status=cleaned name=UpdateAmmoRegen subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int UpdateAmmoRegen_14101D800(byte* self)
{
    if (Field<volatile float>(self, 0x1548) == -2.f)
    {
        byte* globals = g_WeaponGlobals_14D4EC368;
        float time = Field<float>(globals, 0x28);
        if ((Field<int>(self, 0x1814) > 0 || (!Field<int>(self, 0x2750) && !self[0x1961])) && Field<int>(self, 0x29bc) > 0)
            time = Field<float>(self, 0x1200);
        SetTime(self, 0x11f4, time - Field<float>(self, 0x180c), globals);
        if (Field<float>(self, 0x1548) != -1.f)
        {
            int size = Field<int>(self, 0x1ac8);
            if (Field<int>(self, 0x1224) == (size <= 0 ? 0 : size) && Field<void*>(self, 0x1790))
            {
                if (g_Seed_141725118 != -1)
                {
                    int seed = MakeSeed_140C40FC0(g_Seed_141725118, g_RegenSeed_14172CC8C, 0);
                    g_Random_14241D000.methods[0](&g_Random_14241D000, seed);
                }
                ScriptArg arg;
                void* object = ScriptHandle_140B5EB70(self);
                arg.type = 0x230000;
                arg.object = object;
                InvokeCallback_141055BF0(g_ScriptVM_14D4EA680, Field<void*>(self, 0x1790), &arg, 1, nullptr, nullptr);
                globals = g_WeaponGlobals_14D4EC368;
            }
        }
        SetTime(self, 0x1548, -1.f, globals);
    }
    if (Field<float>(self, 0x1b18) == 0.f)
        return RegenAmmo_14101CFC0(self);
    else
        return RegenContinuous_14101D3F0(self);
}
