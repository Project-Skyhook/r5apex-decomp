// @decomp-ltcg
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"
#include <intrin.h>

namespace ClientAmmoRegen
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
    void* callbacks[39];
};

extern "C" Random* g_Random_14D415020;
extern "C" int g_Seed_14171FB20;
extern "C" int MakeSeed_140C40FC0(int, int, int);
extern "C" ScriptVM* g_ScriptVM_14D4D9700;
extern "C" void* ScriptHandle_1407D9330(Weapon*);
extern "C" void InvokeCallback_141055BF0(ScriptVM*, void*, ScriptArg*, int, ScriptArg*, void*);
extern "C" int g_CallbackSeeds_1417241D4;

struct Entry
{
    byte* entity;
    unsigned serial;
    byte pad[20];
};
extern "C" Entry g_ClientEntries_141F33F58[];
extern "C" byte* g_ClientGlobals_14171F448;

extern "C" int g_CallbackSeeds_1417241EC;
extern "C" bool CanRegen_140A59AC0(Weapon*);
extern "C" float Delay_140A58FB0(Weapon*);
extern "C" bool Audible_140A59A50(Weapon*, byte*);
extern "C" void Emit_140A4D550(Weapon*, const char*);

static FORCEINLINE byte* Resolve(const unsigned& handle)
{
    if (handle == ~0u)
        return nullptr;
    const Entry& entry = g_ClientEntries_141F33F58[int(handle & 65535)];
    return entry.serial == (handle >> 16) ? entry.entity : nullptr;
}


static FORCEINLINE void Callback(Weapon* self, int index, int& seedKey, ScriptArg& arg)
{
    if (self->callbacks[index])
    {
        if (g_Seed_14171FB20 != -1)
        {
            auto* random = g_Random_14D415020;
            auto* table = random->methods;
            int seed = MakeSeed_140C40FC0(g_Seed_14171FB20, seedKey, 0);
            table[0](random, seed);
        }
        void* handle = ScriptHandle_1407D9330(self);
        arg.flags = 0;
        arg.kind = 35;
        arg.object = handle;
        InvokeCallback_141055BF0(g_ScriptVM_14D4D9700, self->callbacks[index], &arg, 1, nullptr, nullptr);
    }
}

static FORCEINLINE unsigned Capacity(Weapon* self)
{
    int count = self->Field<int>(0x1b58);
    return count <= 0 ? 0 : count;
}

// @decomp va=0x140a59c40 symbol=AmmoRegen_140A59C40 status=matched name=AmmoRegen subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int AmmoRegen_140A59C40(Weapon* self)
{
    if (!CanRegen_140A59AC0(self))
        return -1;
    byte* globals = g_ClientGlobals_14171F448;
    float now = *reinterpret_cast<float*>(globals + 0x28);
    int mode = self->Field<int>(0x18a4);
    if ((mode > 0 || (!self->Field<int>(0x27e0) && !self->Field<byte>(0x19f1))) && self->Field<int>(0x2a4c) > 0)
        now = self->Field<float>(0x1310);
    float delay;
    if (!mode)
        delay = self->Field<float>(0x189c);
    else
    {
        delay = Delay_140A58FB0(self);
        globals = g_ClientGlobals_14171F448;
    }
    int ammo = self->Field<int>(0x1334);
    bool draining = self->Field<byte>(0x1b87) && delay + self->Field<float>(0x1304) > now;
    int target = draining ? 0 : Capacity(self);
    float rate = self->Field<float>(0x1ba0);
    if (draining && delay > 0.f)
        rate = float(Capacity(self)) / delay;

    ScriptArg arg;
    if (self->Field<float>(0x2aac) <= 0.f)
    {
        float start = now - *reinterpret_cast<float*>(globals + 0x30);
        self->Field<float>(0x1658) = start;
        self->Field<float>(0x2aac) = start;
        Callback(self, 34, g_CallbackSeeds_1417241D4, arg);
    }
    int direction = ammo < target ? 1 : -1;
    float update = (now - self->Field<float>(0x1658)) * rate;
    if (update < 1.f)
        return 0;
    int ticks = int(update);
    int next = ammo + ticks * direction;
    now = _mm_cvtss_f32(_mm_set_ss(now - (update - float(ticks)) / rate));
    next = next < 0 ? 0 : next;
    next = (next * direction < target * direction ? next * direction : target * direction) * direction;
    if (next < 0)
        return 0;
    self->Field<float>(0x1658) = now;

    unsigned maximum = Capacity(self);
    self->Field<unsigned>(0x1334) = unsigned(next) < maximum ? unsigned(next) : maximum;
    if (unsigned(next) >= unsigned(target))
        Callback(self, 35, g_CallbackSeeds_1417241EC, arg);
    byte* owner = Resolve(self->Field<unsigned>(0x1300));
    using Player = byte* (*)(byte*);
    byte* player = owner ? (*reinterpret_cast<Player**>(owner))[0x550 / 8](owner) : nullptr;
    if (player && Audible_140A59A50(self, player))
    {
        const char* sound = self->Field<const char*>(0x1bd0);
        if ((*sound && next >= self->Field<int>(0x1bbc)) ||
            (*(sound = self->Field<const char*>(0x1bc8)) && next >= self->Field<int>(0x1bb8)) ||
            (*(sound = self->Field<const char*>(0x1bc0)) && next >= self->Field<int>(0x1bb4)))
            Emit_140A4D550(self, sound);
    }
    return 0;
}
}


