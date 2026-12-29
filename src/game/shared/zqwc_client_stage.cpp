// @decomp-ltcg
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
// Advances a client weapon stage activity and sets playback rate and duration.
#include "tier0/platform.h"
#include <intrin.h>

namespace ClientWeaponStage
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
extern "C" int g_CallbackSeeds_1417241BC;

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
    const Entry& entry = g_ClientEntries_141F33F58[handle == ~0u ? 65535 : int(handle & 65535)];
    return entry.serial == (handle >> 16) ? entry.entity : nullptr;
}


static FORCEINLINE float Time()
{
    return *reinterpret_cast<float*>(g_ClientGlobals_14171F448 + 0x28);
}

extern "C" bool Ready_140A57D60(Weapon*);
extern "C" int Lookup_140A582A0(Weapon*, int);
extern "C" void SetRate_140A56DA0(Weapon*, float);

// @decomp va=0x140a447d0 symbol=ClientStage_140A447D0 status=cleaned name=ClientStage subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool ClientStage_140A447D0(Weapon* self)
{
    if (!Resolve(self->Field<unsigned>(0x1300)))
        return false;

    float duration;
    if (self->Field<byte>(0x1d5e) && self->Field<float>(0x1654) == 1.f)
    {
        self->Field<byte>(0x13b0) = Ready_140A57D60(self);
        int activity = self->Field<int>(0x1404) + 549;
        int selected = Lookup_140A582A0(self, activity);
        if (selected == activity || !Play_140A35C70(self, selected))
            Play_140A35C70(self, activity);
        duration = Duration_140A4C820(self, self->Field<int>(0xf2c));
        if (self->Field<float>(0x165c) == -1.f)
            duration += self->Field<float>(0x1d48);
        SetState_140A43910(self, 20);
    }
    else
    {
        duration = self->Field<float>(0x165c);
        if (duration == -1.f)
            duration = self->Field<float>(0x1e64);
        else
            duration -= Time();
        int selected = Activity_140A57DC0(self, 548);
        if (selected == 548 || !Play_140A35C70(self, selected))
            Play_140A35C70(self, 548);
        SetState_140A43910(self, 19);
    }
    float end = duration + Time();
    float next = self->Field<float>(0x130c);
    __m128 limit = _mm_set_ss(end);
    self->Field<float>(0x1308) = end;
    self->Field<float>(0x1340) = end;
    self->Field<float>(0x130c) = _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(next), limit));
    SetRate_140A56DA0(self, 1.f);
    if (self->callbacks[33])
    {
        ScriptArg first;
        bool starting = self->Field<float>(0x165c) == -1.f;
        first.flags = 0;
        first.kind = 6;
        first.value = starting;
        if (g_Seed_14171FB20 != -1)
        {
            auto* random = g_Random_14D415020;
            auto* table = random->methods;
            int seed = MakeSeed_140C40FC0(g_Seed_14171FB20, g_CallbackSeeds_1417241BC, 0);
            table[0](random, seed);
        }
        ScriptArg args[2];
        void* handle = ScriptHandle_1407D9330(self);
        args[0].flags = 0;
        args[0].kind = 35;
        args[0].object = handle;
        args[1] = first;
        InvokeCallback_141055BF0(g_ScriptVM_14D4D9700, self->callbacks[33], args, 2, nullptr, nullptr);
    }
    for (int remaining = 1; remaining > 0; --remaining)
        self->Field<float>(0x165c) = end;
    return true;
}
}
