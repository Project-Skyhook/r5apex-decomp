// @decomp-ltcg
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"
#include <intrin.h>

namespace ClientWeaponCycle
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
    const Entry& entry = g_ClientEntries_141F33F58[int(handle & 65535)];
    return entry.serial == _mm_cvtsi128_si32(_mm_cvtsi32_si128(handle >> 16)) ? entry.entity : nullptr;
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

struct Angles { float pitch, yaw; };
struct ViewAngles { Angles aim; float roll; };
extern "C" bool CanPlay_140A46260(Weapon*, int);
extern "C" void SetStage_140A4E000(Weapon*, int);
extern "C" void GetAngles_140856C10(byte*, ViewAngles*);
extern "C" byte* g_Limit_142346688;
extern "C" float Delay_140A58FB0(Weapon*);

static FORCEINLINE bool Play(Weapon* self, int activity)
{
    int selected = Activity_140A57DC0(self, activity);
    return (selected != activity && Play_140A35C70(self, selected)) || Play_140A35C70(self, activity);
}

// @decomp va=0x140a45100 symbol=ClientCycle_140A45100 status=matched name=ClientCycle subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool ClientCycle_140A45100(Weapon* self)
{
    byte* owner = Resolve(self->Field<unsigned>(0x1300));
    using Player = byte* (*)(byte*);
    byte* player = owner ? (*reinterpret_cast<Player**>(owner))[0x550 / 8](owner) : nullptr;
    if (!CanPlay_140A46260(self, 23))
        return false;
    if (self->Field<byte*>(0x16b8)[0x278])
    {
        int stage = 0;
        int count = self->Field<int>(0x166c);
        if (count)
        {
            int index = self->Field<int>(0x1670);
            stage = !index ? 1 : (index >= count - 1 ? 3 : 2);
        }
        SetStage_140A4E000(self, stage);
    }
    if (self->Field<byte>(0x19f1))
        self->Field<byte>(0x13a4) = 1;
    self->Field<byte>(0x1640) = 1;
    self->Field<byte>(0x1641) = 1;
    SetState_140A43910(self, 14);

    ViewAngles angles;
    using Check = bool (*)(byte*);
    if (player && (*reinterpret_cast<Check**>(player))[0x4b8 / 8](player) && player[0x3a92] &&
        (*reinterpret_cast<Check**>(player))[0x4b8 / 8](player) && player[0x3a93])
        GetAngles_140856C10(player, &angles);
    else
        *reinterpret_cast<double*>(&angles.aim) = *reinterpret_cast<double*>(player + 0x1ebc);
    if (!(angles.aim.pitch < *reinterpret_cast<float*>(g_Limit_142346688 + 0x68) && Play(self, 543)))
        Play(self, 542);
    self->Field<byte>(0x1350) = 2;
    self->Field<float>(0x1304) = EffectiveTime(self);
    float duration = Duration_140A4C820(self, self->Field<int>(0xf2c));
    float now = EffectiveTime(self);
    float delay = Delay_140A58FB0(self) + now;
    float end = duration + self->Field<float>(0x1304);
    self->Field<float>(0x1308) = end;
    self->Field<float>(0x1340) = end;
    self->Field<float>(0x130c) = delay;
    return true;
}
}




