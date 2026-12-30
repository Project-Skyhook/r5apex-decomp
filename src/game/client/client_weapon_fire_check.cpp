// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"

namespace ClientWeaponUse
{
struct ScriptArg
{
    union { void* object; byte value; int integer; float number; };
    int length;
    union { int type; struct { short flags, kind; }; };
};
struct VM
{
    byte pad[0x60];
    byte* shared;
};
struct ScriptVM
{
    void* methods;
    VM* vm;
};
struct Random
{
    void (**methods)(Random*, int);
};
struct Weapon
{
    template<class T> FORCEINLINE T& Field(int offset) {return *reinterpret_cast<T*>(reinterpret_cast<byte*>(this) + offset);}
    byte pad[0x1708];
    void* callbacks[28];
};

extern "C" Random* g_Random_14D415020;
extern "C" int g_Seed_14171FB20;
extern "C" int HashThreeWords_140C40FC0(int, int, int);
extern "C" ScriptVM* g_ScriptVM_14D4D9700;
extern "C" void* T13_7D9330(Weapon*);
extern "C" void ScriptCall_141055BF0(ScriptVM*, void*, ScriptArg*, int, ScriptArg*, void*);
extern "C" int g_CallbackSeeds_14172412C;

struct Entry
{
    byte* entity;
    unsigned serial;
    byte pad[20];
};
extern "C" Entry g_ClientEntries_141F33F58[];
extern "C" byte* g_ClientGlobals_14171F448;
extern "C" bool CombatChar_HasEnoughAmmoOrEnergy(byte*, int);

static FORCEINLINE byte* Resolve(const unsigned& handle)
{
    if (handle == ~0u)
        return nullptr;
    const Entry& entry = g_ClientEntries_141F33F58[int(handle & 65535)];
    return entry.serial == (handle >> 16) ? entry.entity : nullptr;
}

// @decomp va=0x140a43750 size=447 symbol=CanUse_140A43750 status=cleaned name=CanUse subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool CanUse_140A43750(Weapon* self)
{
    if (!self->Field<byte>(0x1348))
        return false;
    byte* owner = Resolve(self->Field<unsigned>(0x1300));
    using Busy = bool (*)(byte*);
    if (owner[0x730])
        return false;
    if ((*reinterpret_cast<Busy**>(owner))[0x4c0 / 8](owner))
        return false;
    ScriptArg result;
    result.type = 0;
    result.object = nullptr;
    if (self->callbacks[27])
    {
        if (g_Seed_14171FB20 != -1)
        {
            auto* random = g_Random_14D415020;
            auto* table = random->methods;
            int seed = HashThreeWords_140C40FC0(g_Seed_14171FB20, g_CallbackSeeds_14172412C, 0);
            table[0](random, seed);
        }
        ScriptArg arg;
        arg.object = T13_7D9330(self);
        arg.type = 0x230000;
        ScriptCall_141055BF0(g_ScriptVM_14D4D9700, self->callbacks[27], &arg, 1, &result, nullptr);
        if (result.kind == 6 && !result.value)
            return false;
    }
    bool answer = true;
    if (!(*reinterpret_cast<float*>(g_ClientGlobals_14171F448 + 0x28) >= self->Field<float>(0x1308)))
        return false;
    if (self->Field<int>(0x1690) > 0 && self->Field<float>(0x1d34) == 0.f && !CombatChar_HasEnoughAmmoOrEnergy(owner, self->Field<int>(0x1690)))
        answer = false;
    if (self->Field<float>(0x1d34) != 0.f && self->Field<int>(0x1bdc) > 0 && !CombatChar_HasEnoughAmmoOrEnergy(owner, self->Field<int>(0x1bdc)))
        answer = false;
    return answer;
}
}
