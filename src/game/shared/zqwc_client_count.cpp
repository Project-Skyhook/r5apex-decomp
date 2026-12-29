// @decomp-ltcg
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
// Plays a client weapon count activity when the tracked counter increases and updates timing.
#include "tier0/platform.h"
#include <intrin.h>

namespace ClientWeaponCount
{
struct ScriptArg
{
    union { void* object; bool value; int integer; float number; };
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
extern "C" int g_CallbackSeeds_141724174;

struct Entry
{
    byte* entity;
    unsigned serial;
    byte pad[20];
};
extern "C" Entry g_ClientEntries_141F33F58[];
extern "C" byte* g_ClientGlobals_14171F448;
extern "C" bool Play_140A35C70(Weapon*, int);
extern "C" int Activity_140A57DC0(Weapon*, int);
extern "C" int Count_140A50C50(Weapon*);
extern "C" void Reset_140A4C3A0(Weapon*);
extern "C" void Release_141057590(ScriptVM*, ScriptArg*);
extern "C" void Studio_1407CA870(Weapon*);
extern "C" float SequenceTime_1401D6100(byte*, int, float*);

static DECOMP_NOINLINE float EffectiveTime_140A3E670(Weapon* self)
{
    byte* globals = g_ClientGlobals_14171F448;
    if ((self->Field<int>(0x18a4) > 0 || (!self->Field<int>(0x27e0) && !self->Field<byte>(0x19f1))) && self->Field<int>(0x2a4c) > 0)
        return self->Field<float>(0x1310);
    return *reinterpret_cast<float*>(globals + 0x28);
}

static FORCEINLINE float Duration(Weapon* self, int sequence)
{
    using Model = void* (*)(void*);
    if (!self->Field<byte*>(0x10e0) && self->Field<Model*>(0x10)[11](&self->Field<Model*>(0x10)))
        Studio_1407CA870(self);
    byte* studio = self->Field<byte*>(0x10e0);
    if (studio)
    {
        byte* group = *reinterpret_cast<byte**>(studio + 0x10);
        int count = !group ? *reinterpret_cast<int*>(*reinterpret_cast<byte**>(studio + 8) + 0xc0) :
            *reinterpret_cast<int*>(group + 0x20);
        if (sequence < count && sequence >= 0)
            return SequenceTime_1401D6100(studio, sequence, &self->Field<float>(0xf34));
    }
    return 0.1f;
}

// @decomp va=0x140a42460 symbol=ClientCount_140A42460 status=cleaned name=ClientCount subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ClientCount_140A42460(Weapon* self)
{
    int count = Count_140A50C50(self);
    if (self->Field<int>(0x1664) == count)
        return;
    if (self->Field<int>(0x1664) >= count)
        return;
    int activity = Activity_140A57DC0(self, 477);
    bool played;
    if (activity == 477 || !(played = Play_140A35C70(self, activity)))
        played = Play_140A35C70(self, 477);
    self->Field<byte>(0x1662) = played;
    if (self->callbacks[30])
    {
        ScriptArg result;
        result.type = 0;
        result.object = nullptr;
        if (g_Seed_14171FB20 != -1)
        {
            auto* random = g_Random_14D415020;
            auto* table = random->methods;
            int seed = MakeSeed_140C40FC0(g_Seed_14171FB20, g_CallbackSeeds_141724174, 0);
            table[0](random, seed);
        }
        ScriptArg arg;
        arg.object = ScriptHandle_1407D9330(self);
        arg.type = 0x230000;
        InvokeCallback_141055BF0(g_ScriptVM_14D4D9700, self->callbacks[30], &arg, 1, &result, nullptr);
        bool accepted = false;
        switch (result.kind)
        {
        case 0: accepted = false; break;
        case 1: accepted = result.number != 0.f; break;
        case 5: accepted = result.integer != 0; break;
        case 6: accepted = result.value; break;
        }
        Release_141057590(g_ScriptVM_14D4D9700, &result);
        if (!accepted)
        {
            self->Field<float>(0x1340) = 0.f;
            Reset_140A4C3A0(self);
        }
    }
    if (self->Field<byte>(0x1662))
    {
        float rate = self->Field<float>(0xf20);
        float duration = Duration(self, self->Field<int>(0xf2c));
        float end = EffectiveTime_140A3E670(self) + duration / rate;
        float next = self->Field<float>(0x130c);
        __m128 limit = _mm_set_ss(end);
        self->Field<float>(0x1340) = end;
        self->Field<float>(0x1308) = end;
        self->Field<float>(0x130c) = _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(next), limit));
    }
    self->Field<int>(0x1664) = count;
}
}
