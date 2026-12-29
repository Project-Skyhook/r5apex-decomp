// @decomp-ltcg
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"
#include <intrin.h>

namespace ClientWeaponStart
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


extern "C" void ClientIdle_140A439B0(Weapon*);
extern "C" int AmmoType_140A5A6A0(Weapon*);
extern "C" int Reserve_140A5A830(Weapon*);
extern "C" void Notify_140A3C810(Weapon*);
extern "C" bool TryPlay_140A58440(Weapon*, int);
extern "C" bool Loaded_140A5AC80(Weapon*);
extern "C" bool Available_140A5ABB0(Weapon*);
extern "C" bool ClientEnd_140A44520(Weapon*, bool, bool);

// @decomp va=0x140a43b60 symbol=ClientStart_140A43B60 status=cleaned name=ClientStart subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool ClientStart_140A43B60(Weapon* self, bool immediate)
{
    byte* owner = Resolve(self->Field<unsigned>(0x1300));
    if (!owner)
        return false;
    if (self->Field<int>(0x1344) == 1 && !immediate)
        return true;
    if (owner[0x730])
        return false;
    self->Field<float>(0x1340) = 0.f;
    ClientIdle_140A439B0(self);
    if (self->Field<byte>(0x19f1) && self->Field<float>(0x1d34) == 0.f && !(self->Field<float>(0x1de8) > 0.f))
        self->Field<byte>(0x13a4) = 1;
    if (self->Field<int>(0x1b58) > 0 && !(!AmmoType_140A5A6A0(self) ? self->Field<int>(0x1338) : Reserve_140A5A830(self)) && self->Field<unsigned>(0x1334) > 0)
        self->Field<byte>(0x13ad) = 0;
    self->Field<byte>(0x1640) = 1;
    self->Field<byte>(0x1641) = 0;
    self->Field<byte>(0x13a7) = 0;
    self->Field<byte>(0x13bc) = 0;
    self->Field<byte>(0x1350) = 0;
    self->Field<int>(0x134c) = 0;
    if (immediate)
    {
        Notify_140A3C810(self);
        return true;
    }
    bool played = false;
    if (self->Field<byte>(0x13ac))
        played = TryPlay_140A58440(self, 452);
    owner = Resolve(self->Field<unsigned>(0x1300));
    using Player = byte* (*)(byte*);
    byte* player = owner ? (*reinterpret_cast<Player**>(owner))[0x550 / 8](owner) : nullptr;
    if (player && player[0x2604] && unsigned(self->Field<int>(0x27e0)) - 1 > 4 && !self->Field<byte>(0x1e4c))
    {
        played = TryPlay_140A58440(self, 450);
        if (!played)
            return true;
    }
    else if (!played)
    {
        if (!self->Field<byte>(0x13ab))
            played = TryPlay_140A58440(self, 451);
        if (!played)
            played = TryPlay_140A58440(self, 449);
    }
    float duration = 0.f;
    if (played)
        duration = Duration_140A4C820(self, self->Field<int>(0xf2c));
    self->Field<byte>(0x13ab) = 1;
    self->Field<byte>(0x13ac) = 0;
    float end = duration + Time();
    float next = self->Field<float>(0x130c);
    __m128 limit = _mm_set_ss(end);
    self->Field<float>(0x1308) = end;
    self->Field<float>(0x130c) = _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(next), limit));
    SetState_140A43910(self, 1);
    Notify_140A3C810(self);
    if (self->Field<int>(0x1b58) > 0 && !Loaded_140A5AC80(self) && Available_140A5ABB0(self) &&
        unsigned(self->Field<int>(0x27e0)) - 1 > 4)
        ClientEnd_140A44520(self, player && player[0x2604], false);
    return true;
}
}


