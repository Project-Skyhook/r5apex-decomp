// @decomp-ltcg
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"
#include <intrin.h>

namespace ClientStartCharge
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
extern "C" int g_CallbackSeeds_141723FAC;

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
    const Entry& entry = g_ClientEntries_141F33F58[int(handle & 65535)];
    return entry.serial == (handle >> 16) ? entry.entity : nullptr;
}


static FORCEINLINE float Time()
{
    return *reinterpret_cast<float*>(g_ClientGlobals_14171F448 + 0x28);
}


extern "C" byte g_Active_1423312E8;
extern "C" byte g_Enabled_1423312F8;
extern "C" void Unlink_140B34440(void*, void*);
extern "C" void Free_14117FCF0(void*, int);
extern "C" void Stop_140A4C450(Weapon*);
extern "C" void Reset_140A607A0(Weapon*, bool);
extern "C" float Fraction_140A50850(Weapon*);

static FORCEINLINE bool Invoke(Weapon* self)
{
    ScriptArg result;
    result.type = 0;
    result.object = nullptr;
    if (g_Seed_14171FB20 != -1)
    {
        auto* random = g_Random_14D415020;
        auto* table = random->methods;
        int seed = MakeSeed_140C40FC0(g_Seed_14171FB20, g_CallbackSeeds_141723FAC, 0);
        table[0](random, seed);
    }
    ScriptArg arg;
    arg.object = ScriptHandle_1407D9330(self);
    arg.type = 0x230000;
    InvokeCallback_141055BF0(g_ScriptVM_14D4D9700, self->callbacks[11], &arg, 1, &result, nullptr);
    bool answer = false;
    short kind = result.kind;
    switch (kind)
    {
    case 0: answer = false; break;
    case 1: answer = result.number != 0.f; break;
    case 5: answer = result.integer != 0; break;
    case 6: answer = result.value; break;
    }
    void* data = result.object;
    if (kind == 0x23 && (*static_cast<int*>(data) & 0x8000000))
        Unlink_140B34440(g_ScriptVM_14D4D9700->vm->shared + 0x4050, data);
    if (result.flags & 1)
    {
        switch (kind)
        {
        case 0x22:
        case 0x29: Free_14117FCF0(data, 1); break;
        case 0x23: Free_14117FCF0(data, 8); break;
        }
    }
    return answer;
}


// @decomp va=0x140a4c010 symbol=StartCharge_140A4C010 status=cleaned name=StartCharge subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void StartCharge_140A4C010(Weapon* self)
{
    if ((!g_Active_1423312E8 || g_Enabled_1423312F8) && self->Field<byte>(0x3968))
    {
        Stop_140A4C450(self);
        Reset_140A607A0(self, true);
    }
    if (self->callbacks[11] && !Invoke(self))
        return;
    if (!self->Field<byte>(0x1d5c))
        self->Field<int>(0x1664) = 0;
    float duration = self->Field<float>(0x1d34);
    bool timed = duration > 0.f;
    if (!timed)
        self->Field<float>(0x1654) = 1.f;
    float now = Time();
    float elapsed = !timed ? 0.f : Fraction_140A50850(self) * duration;
    self->Field<float>(0x164c) = now - elapsed;
    self->Field<int>(0x1668) = 0;
    SetState_140A43910(self, 5);
    self->Field<byte>(0x1661) = 1;
    byte* owner = Resolve(self->Field<unsigned>(0x1300));
    self->Field<u64>(0x13d8) = 0;
    int selected = Activity_140A57DC0(self, 472);
    if ((selected == 472 || !Play_140A35C70(self, selected)) && !Play_140A35C70(self, 472))
    {
        int index = self->Field<int>(0x24e4);
        int activity = unsigned(index) - 1 <= 2 && self->Field<byte>(0x29e2 + index) ? 468 + index : 468;
        selected = Activity_140A57DC0(self, activity);
        if (selected == 468 || !Play_140A35C70(self, selected))
            Play_140A35C70(self, 468);
    }
    if (owner)
    {
        int slot = self->Field<int>(0x27e0);
        if (unsigned(slot) - 1 <= 4 && owner[0x1750])
        {
            byte* data = self->Field<byte*>(0x16b8);
            if (!data[0x275] && data[0x274])
            {
                using Animate = void (*)(byte*, Weapon*, int, float, float, bool);
                (*reinterpret_cast<Animate**>(owner))[0x860 / 8](owner, self, 794, self->Field<float>(0x1e40), 0.f, slot == 2);
            }
        }
    }
    self->Field<float>(0x1340) = Time();
    _ReadWriteBarrier();
    if (!g_Active_1423312E8 || g_Enabled_1423312F8)
        self->Field<byte>(0x3968) = 1;
}
}
