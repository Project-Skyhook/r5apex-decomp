// @decomp-ltcg
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
// Prepares a client weapon for its next activity state, handling grace windows and callbacks.
#include "tier0/platform.h"
#include <intrin.h>

namespace ClientWeaponPrepare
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
    void* callbacks[34];
};

extern "C" Random* g_Random_14D415020;
extern "C" int g_Seed_14171FB20;
extern "C" int MakeSeed_140C40FC0(int, int, int);
extern "C" ScriptVM* g_ScriptVM_14D4D9700;
extern "C" void* ScriptHandle_1407D9330(Weapon*);
extern "C" void InvokeCallback_141055BF0(ScriptVM*, void*, ScriptArg*, int, ScriptArg*, void*);
extern "C" int g_CallbackSeeds_141724084;

struct Entry
{
    byte* entity;
    unsigned serial;
    byte pad[20];
};
extern "C" Entry g_ClientEntries_141F33F58[];
extern "C" byte* g_ClientGlobals_14171F448;
extern "C" void SetState_140A43910(Weapon*, int);
extern "C" bool Play_140A35C70(Weapon*, int);
extern "C" int Activity_140A57DC0(Weapon*, int);
extern "C" float Duration_140A4C820(Weapon*, int);

static FORCEINLINE byte* Resolve(const unsigned& handle)
{
    if (handle == ~0u)
        return nullptr;
    Entry* slot = &g_ClientEntries_141F33F58[handle == ~0u ? 65535 : int(handle & 65535)];
    const Entry& entry = *reinterpret_cast<Entry*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<s64>(slot))));
    return entry.serial == (handle >> 16) ? entry.entity : nullptr;
}


static FORCEINLINE float Time()
{
    return *reinterpret_cast<float*>(g_ClientGlobals_14171F448 + 0x28);
}

static DECOMP_NOINLINE bool GraceWindow_140A25F50(Weapon* self)
{
    float start = self->Field<float>(0x164c);
    bool active = start > self->Field<float>(0x1650) && start != 0.f;
    if (self->Field<byte>(0x1d5c))
    {
        float duration = self->Field<float>(0x1d34);
        if ((Time() - start < duration || !(duration > 0.f)) && active)
            return true;
    }
    return false;
}
extern "C" void Reset_140A4C3A0(Weapon*);
extern "C" void Finish_140A46AE0(Weapon*);
extern "C" bool TryPlay_140A58440(Weapon*, int);
extern "C" void Notify_140A59870(Weapon*);

// @decomp va=0x140a44340 symbol=ClientPrepare_140A44340 status=cleaned name=ClientPrepare subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool ClientPrepare_140A44340(Weapon* self)
{
    byte* owner = Resolve(self->Field<unsigned>(0x1300));
    if (!owner || self->Field<int>(0x1344) == 11)
        return false;
    if (self->Field<int>(0x1344) == 4)
        return true;
    self->Field<byte>(0x1350) = 0;
    if (!GraceWindow_140A25F50(self))
        Reset_140A4C3A0(self);
    Finish_140A46AE0(self);
    SetState_140A43910(self, 4);
    if (self->callbacks[20])
    {
        if (g_Seed_14171FB20 != -1)
        {
            auto* random = g_Random_14D415020;
            auto* table = random->methods;
            int seed = MakeSeed_140C40FC0(g_Seed_14171FB20, g_CallbackSeeds_141724084, 0);
            table[0](random, seed);
        }
        ScriptArg arg;
        void* handle = ScriptHandle_1407D9330(self);
        arg.flags = 0;
        arg.kind = 35;
        arg.object = handle;
        InvokeCallback_141055BF0(g_ScriptVM_14D4D9700, self->callbacks[20], &arg, 1, nullptr, nullptr);
    }

    float duration = 0.f;
    bool played = false;
    int activity = Activity_140A57DC0(self, 458);
    if ((activity != 458 && Play_140A35C70(self, activity)) || Play_140A35C70(self, 458))
    {
        duration = Duration_140A4C820(self, self->Field<int>(0xf2c));
        played = true;
    }
    else
        TryPlay_140A58440(self, 468);
    if (owner[0x452] == 12)
        duration *= 0.5f;
    float end = duration + Time();
    self->Field<float>(0x1308) = end;
    self->Field<float>(0x1340) = end;
    if (self->Field<int>(0x1354) != -1)
        Notify_140A59870(self);
    self->Field<byte>(0x13a8) = 0;
    return played;
}
}
