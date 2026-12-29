// @decomp-ltcg
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"
#include <intrin.h>

namespace ClientWeaponRefresh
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
extern "C" int g_CallbackSeeds_14172421C;

struct Entry
{
    byte* entity;
    unsigned serial;
    byte pad[20];
};
extern "C" Entry g_ClientEntries_141F33F58[];
extern "C" byte* g_ClientGlobals_14171F448;
extern "C" void Update_140A5E910(Weapon*, bool);
extern "C" void Activate_140A5FC90(Weapon*, byte);
extern "C" void Refresh_140A5FB10(Weapon*);
extern "C" void Adjust_140A5F810(Weapon*);
extern "C" void Apply_140A608B0(Weapon*, bool);
extern "C" int g_CallbackSeeds_141724234;
union Handle { unsigned value; struct { u16 index, serial; }; };
extern "C" volatile Handle g_Player_14172E9CC;
extern "C" void Finish_140A46E00(Weapon*);
extern "C" byte Mode_140A5C6F0(Weapon*);
extern "C" int Index_140A25F00(Weapon*);
extern "C" void Notify_140683480(byte*, void*, int, int);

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

// @decomp va=0x140a5e3a0 symbol=ClientRefresh_140A5E3A0 status=matched name=ClientRefresh subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ClientRefresh_140A5E3A0(Weapon* self)
{
    if (self->Field<int>(0x1344) == 7 && self->Field<float>(0x1678) >= *reinterpret_cast<float*>(g_ClientGlobals_14171F448 + 0x28))
        Finish_140A46E00(self);
    self->Field<byte>(0x3930) = 0;
    Update_140A5E910(self, false);
    byte mode = Mode_140A5C6F0(self);
    if (mode != self->Field<byte>(0x2a78))
    {
        Activate_140A5FC90(self, 2);
        Activate_140A5FC90(self, 3);
        self->Field<byte>(0x2a78) = mode;
    }
    else
        Activate_140A5FC90(self, 0);
    Refresh_140A5FB10(self);
    Adjust_140A5F810(self);
    Apply_140A608B0(self, false);

    unsigned handle = g_Player_14172E9CC.value;
    if (handle != ~0u)
    {
        const Entry& slot = g_ClientEntries_141F33F58[int(handle & 65535)];
        byte* player = slot.serial == g_Player_14172E9CC.serial ? slot.entity : nullptr;
        if (player && player[0x3a92])
            Notify_140683480(player, self->Field<void*>(0x3910), self->Field<int>(0x3918), Index_140A25F00(self));
    }
    if (self->Field<byte>(0x1449) != self->Field<byte>(0x1448))
    {
        ScriptArg arg;
        if (self->Field<byte>(0x1448))
            Callback(self, 37, g_CallbackSeeds_14172421C, arg);
        else
            Callback(self, 38, g_CallbackSeeds_141724234, arg);
        self->Field<byte>(0x1449) = self->Field<byte>(0x1448);
    }
}
}


