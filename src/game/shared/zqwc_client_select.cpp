// @decomp-ltcg
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"
#include <intrin.h>

namespace ClientWeaponSelect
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

static FORCEINLINE float Time()
{
    return *reinterpret_cast<float*>(g_ClientGlobals_14171F448 + 0x28);
}


struct Parameters
{
    void* source;
    void* target;
    int index;
};
extern "C" void Reset_140A592B0(Weapon*);
extern "C" void Stop_140A4C3A0(Weapon*);
extern "C" void Cancel_140A46BB0(Weapon*);
extern "C" void Prepare_140A42B40(Weapon*, bool);
extern "C" void Apply_1407D7180(Parameters*, Weapon*, Parameters, float, void*);
extern "C" bool TryPlay_140A58440(Weapon*, int);
extern "C" void ClientNotify_140A3CC30(Weapon*);
extern "C" void Clear_140A59870(Weapon*);

static FORCEINLINE byte* Owner(const unsigned& handle)
{
    if (handle == ~0u)
        return nullptr;
    const Entry& entry = g_ClientEntries_141F33F58[handle == ~0u ? 65535 : int(handle & 65535)];
    return entry.serial == _mm_cvtsi128_si32(_mm_cvtsi32_si128(handle >> 16)) ? entry.entity : nullptr;
}

// @decomp va=0x140a440a0 symbol=ClientSelect_140A440A0 status=cleaned name=ClientSelect subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool ClientSelect_140A440A0(Weapon* self, bool alternate)
{
    if (!Owner(self->Field<unsigned>(0x1300)))
        return false;
    int state = self->Field<int>(0x1344);
    if (state == 11)
        return false;
    byte* globals;
    if (state == 2 || ((globals = g_ClientGlobals_14171F448), state == 4 &&
        self->Field<float>(0x1e2c) > self->Field<float>(0x1308) - *reinterpret_cast<float*>(globals + 0x28)) || self->Field<byte>(0x2a50))
        return true;

    self->Field<byte>(0x2a50) = 1;
    self->Field<byte>(0x13aa) = alternate;
    self->Field<byte>(0x1350) = 0;
    self->Field<int>(0x134c) = 0;
    if (self->Field<float>(0x165c) == -1.f && (!self->Field<byte>(0x1d5e) || self->Field<float>(0x1654) != 1.f))
        self->Field<float>(0x165c) = self->Field<float>(0x1e64) + *reinterpret_cast<float*>(globals + 0x28);

    Reset_140A592B0(self);
    Stop_140A4C3A0(self);
    if (self->Field<int>(0x1344) == 7 && self->Field<float>(0x1678) > Time())
        Cancel_140A46BB0(self);
    Prepare_140A42B40(self, true);
    self->Field<byte>(0x134a) = 0;
    Parameters params;
    params.source = nullptr;
    params.target = reinterpret_cast<void*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(0)));
    params.index = -1;
    Apply_1407D7180(&params, self, params, 0.f, nullptr);
    float duration = 0.f;
    if (self->Field<int>(0x1344) != 12 || !(self->Field<byte>(0x1364) & 2))
    {
        byte* owner = Owner(self->Field<unsigned>(0x1300));
        using Player = byte* (*)(byte*);
        byte* player = owner ? (*reinterpret_cast<Player**>(owner))[0x550 / 8](owner) : nullptr;
        if ((player && player[0x2604] && TryPlay_140A58440(self, 454)) || TryPlay_140A58440(self, 453))
            duration = Duration_140A4C820(self, self->Field<int>(0xf2c));
    }
    float end = duration + Time();
    self->Field<float>(0x1308) = end;
    self->Field<float>(0x1340) = end;
    SetState_140A43910(self, 2);
    ClientNotify_140A3CC30(self);
    if (self->Field<int>(0x1354) != -1)
        Clear_140A59870(self);
    self->Field<byte>(0x13a8) = 0;
    self->Field<byte>(0x2a50) = 0;
    return true;
}
}


