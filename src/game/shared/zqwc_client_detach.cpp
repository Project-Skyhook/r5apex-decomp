// @decomp-ltcg
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"
#include <intrin.h>

namespace ClientWeaponDetach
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
    return entry.serial == (handle >> 16) ? entry.entity : nullptr;
}


static FORCEINLINE float Time()
{
    return *reinterpret_cast<float*>(g_ClientGlobals_14171F448 + 0x28);
}

static DECOMP_NOINLINE bool GraceWindow_140A25F50(Weapon* self)
{
    float start = self->Field<float>(0x164c);
    bool active = start > self->Field<float>(0x1650) && start != 0.f;
    if (self->Field<byte>(0x1d5c))
    {
        float duration = self->Field<float>(0x1d34);
        if ((Time() - start < duration || !(duration > 0.f)) && active)
            return true;
    }
    return false;
}

extern "C" byte g_Active_1423312E8;
extern "C" byte* g_Option_142346108;
extern "C" void FinishCharge_140A4C4F0(Weapon*, bool, int);
extern "C" void Finish_140A46AE0(Weapon*);
extern "C" void Cleanup_140A3FA00(Weapon*);
extern "C" void Reset_140A592B0(Weapon*);
extern "C" void Stop_1409F5690(Weapon*);
extern "C" void Clear_140A5DF00(Weapon*);
extern "C" void Notify_140A59870(Weapon*);
extern "C" void Hide_1407D9F20(Weapon*);
extern "C" void Detach_140A39620(Weapon*);
extern "C" bool CanKeep_14086E850(byte*, int);
extern "C" void Switch_1408700B0(byte*, int);
extern "C" void ClientNotify_140A3CC30(Weapon*);
extern "C" void Release_1406207F0(byte*);

// @decomp va=0x140a3ca50 symbol=ClientDetach_140A3CA50 status=cleaned name=ClientDetach subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ClientDetach_140A3CA50(Weapon* self)
{
    if (g_Active_1423312E8)
    {
        if (unsigned(self->Field<int>(0x1344)) - 5 <= 1 || GraceWindow_140A25F50(self) || self->Field<byte>(0x1661))
            FinishCharge_140A4C4F0(self, false, 0);
        Finish_140A46AE0(self);
    }
    if (self->Field<int>(0x166c) > 0 && self->Field<int>(0x1670) >= 1)
        Cleanup_140A3FA00(self);
    Reset_140A592B0(self);
    if (self->Field<byte>(0x1448))
        Stop_1409F5690(self);
    Clear_140A5DF00(self);
    SetState_140A43910(self, 0);
    if (self->Field<int>(0x1354) != -1)
        Notify_140A59870(self);
    if (!self->Field<byte*>(0x16b8)[0x26c])
    {
        Hide_1407D9F20(self);
        self->Field<byte>(0x438) = 0;
    }
    Detach_140A39620(self);
    byte* owner = Resolve(self->Field<unsigned>(0x1300));
    using Player = byte* (*)(byte*);
    byte* player = owner ? (*reinterpret_cast<Player**>(owner))[0x550 / 8](owner) : nullptr;
    _ReadWriteBarrier();
    if (player && unsigned(self->Field<int>(0x27e0)) - 1 > 4 &&
        (!*reinterpret_cast<int*>(g_Option_142346108 + 0x6c) || !CanKeep_14086E850(player, self->Field<int>(0x29c0))))
        Switch_1408700B0(player, self->Field<int>(0x29c0) + 1);
    ClientNotify_140A3CC30(self);
    self->Field<u64>(0xb30) = 0;
    self->Field<u64>(0xb38) = 0;
    self->Field<u64>(0xb40) = 0;
    self->Field<u64>(0xb48) = 0;
    self->Field<int>(0xb70) = 0;
    self->Field<s64>(0xb74) = -1;
    self->Field<int>(0xb7c) = -1;
    self->Field<float>(0xb80) = 0.f;
    if (byte* entity = Resolve(self->Field<unsigned>(0x6400)))
    {
        Release_1406207F0(entity);
        self->Field<unsigned>(0x6400) = ~0u;
    }
}
}


