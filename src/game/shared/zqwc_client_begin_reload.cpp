// @decomp-ltcg
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"
#include <intrin.h>

namespace BeginClientReload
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
extern "C" void* ScriptHandle_1407D9330(byte*);
extern "C" void InvokeCallback_141055BF0(ScriptVM*, void*, ScriptArg*, int, ScriptArg*, void*);
extern "C" int g_CallbackSeeds_14172406C;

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
    return entry.serial == _mm_cvtsi128_si32(_mm_cvtsi32_si128(handle >> 16)) ? entry.entity : nullptr;
}


static FORCEINLINE float Time()
{
    return *reinterpret_cast<float*>(g_ClientGlobals_14171F448 + 0x28);
}


extern "C" int AmmoType_140A5A6A0(Weapon*);
extern "C" void* g_CanReload_141723518;
extern "C" void Reset_140A4C3A0(Weapon*);
extern "C" void Finish_140A46AE0(Weapon*);
extern "C" void Prepare_140A4BF40(Weapon*);
extern "C" bool Ready_140A57D60(Weapon*);
extern "C" bool Start_140A4B9E0(Weapon*, bool, byte, int);
extern "C" void ClientReload_140A4BD40(Weapon*, bool);

// @decomp va=0x140a4bab0 symbol=BeginReload_140A4BAB0 status=matched name=BeginReload subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool BeginReload_140A4BAB0(Weapon* self)
{
    self->Field<byte>(0x13a7) = 0;
    self->Field<byte>(0x13b1) = 1;
    self->Field<byte>(0x13b2) = 1;
    if (!self->Field<int>(0x13fc) && !self->Field<byte>(0x13ae))
        self->Field<byte>(0x13af) = 0;
    if (!self->Field<byte>(0x26fc))
        return false;
    if (unsigned(self->Field<int>(0x27e0)) - 1 <= 4)
        return false;

    int reserve;
    if (!AmmoType_140A5A6A0(self))
        reserve = self->Field<int>(0x1338);
    else
    {
        byte* owner = Resolve(self->Field<unsigned>(0x1300));
        int type = *reinterpret_cast<int*>(self->Field<byte*>(0x16b8) + 0x268);
        reserve = reinterpret_cast<int*>(owner + 0x1ec8)[type];
    }
    if (!reserve)
        return false;
    int capacity = self->Field<int>(0x1b58);
    bool empty = false;
    if (capacity <= 0)
        return false;
    int ammo = self->Field<int>(0x1334);
    int missing = capacity - ammo;
    if (!ammo || (self->Field<byte>(0x13af) && self->Field<int>(0x13fc)) || self->Field<byte>(0x13a6))
        empty = true;
    if (missing)
    {
        void* callback = g_CanReload_141723518;
        if (callback)
        {
            byte* owner = Resolve(self->Field<unsigned>(0x1300));
            using Player = byte* (*)(byte*);
            byte* player = owner ? (*reinterpret_cast<Player**>(owner))[0x550 / 8](owner) : nullptr;
            ScriptArg pair[2];
            ScriptArg& result = pair[0];
            ScriptArg& arg = pair[1];
            result.type = 0x60000;
            result.value = 1;
            arg.object = ScriptHandle_1407D9330(player);
            arg.flags = 0;
            arg.kind = 35;
            InvokeCallback_141055BF0(g_ScriptVM_14D4D9700, callback, &arg, 1, &result, nullptr);
            if (!result.value)
                return false;
        }
        Reset_140A4C3A0(self);
        if (self->Field<byte>(0x1d5e) && self->Field<float>(0x1654) == 1.f)
            return false;
        Finish_140A46AE0(self);
        Prepare_140A4BF40(self);
        self->Field<float>(0x165c) = 0.f;
        SetState_140A43910(self, 10);
        self->Field<byte>(0x13b0) = Ready_140A57D60(self);
        byte variant = self->Field<byte>(0x1d1a);
        if (empty && Start_140A4B9E0(self, true, variant, self->Field<int>(0x13fc)))
            self->Field<byte>(0x13af) = 1;
        else
            Start_140A4B9E0(self, false, variant, self->Field<int>(0x13fc));
        ClientReload_140A4BD40(self, true);
        if (!self->Field<int>(0x13fc))
            self->Field<float>(0x1408) = Time();
        return true;
    }
    return false;
}
}


