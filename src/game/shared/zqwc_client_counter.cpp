// @decomp-ltcg
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"
#include <intrin.h>

namespace ClientCounter
{
struct Weapon
{
    template<class T> FORCEINLINE T& Field(int offset) {return *reinterpret_cast<T*>(reinterpret_cast<byte*>(this) + offset);}
    byte pad[0x1708];
    void* callbacks[34];
};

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

static FORCEINLINE float EffectiveTime(Weapon* self)
{
    float time = Time();
    if ((self->Field<int>(0x18a4) > 0 || (!self->Field<int>(0x27e0) && !self->Field<byte>(0x19f1))) && self->Field<int>(0x2a4c) > 0)
        time = self->Field<float>(0x1310);
    return time;
}

extern "C" byte g_Active_1423312E8;
extern "C" byte g_Enabled_1423312F8;
extern "C" bool CanStart_140A55B60(Weapon*);
extern "C" bool ShouldDelay_140A59370(Weapon*);
extern "C" float Delay_140A593E0(Weapon*);

static FORCEINLINE float Scale(Weapon* self, byte* player, int axis)
{
    if (Resolve(*reinterpret_cast<unsigned*>(player + 0x3dc)))
    {
        if (*reinterpret_cast<int*>(player + 0x262c) == 2)
            return self->Field<float>(0x2018 + axis);
        return self->Field<float>(0x2010 + axis);
    }
    return self->Field<float>(0x2020 + axis);
}

// @decomp va=0x140a59090 symbol=StartCounter_140A59090 status=matched name=StartCounter subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void StartCounter_140A59090(Weapon* self)
{
    int& count = self->Field<int>(0x1674);
    if (count < 255)
        ++count;
    int value = count;
    if (!g_Active_1423312E8 || g_Enabled_1423312F8)
    {
        if (value == 1)
        {
            int& serial = self->Field<int>(0x2a04);
            serial = (serial + 1) % 1000;
        }
    }
    if (value != 1)
        return;
    float now = EffectiveTime(self);
    if (CanStart_140A55B60(self))
    {
        self->Field<float>(0x1374) = now;
        byte* owner = Resolve(self->Field<unsigned>(0x1300));
        using Player = byte* (*)(byte*);
        byte* player = owner ? (*reinterpret_cast<Player**>(owner))[0x550 / 8](owner) : nullptr;
        if (player)
        {
            float x = Scale(self, player, 0);
            self->Field<float>(0x1378) = x == 0.f ? 0.f : self->Field<float>(0x1380) / x;
            float y = Scale(self, player, 4);
            self->Field<float>(0x137c) = y == 0.f ? 0.f : self->Field<float>(0x1384) / y;
        }
    }
    if (ShouldDelay_140A59370(self))
    {
        self->Field<float>(0x13cc) = Delay_140A593E0(self);
        self->Field<float>(0x13c8) = now;
    }
}
}


