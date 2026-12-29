// @decomp-ltcg
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
// Selects and plays the idle or alternate idle sequence for a client weapon.
#include "tier0/platform.h"
#include <intrin.h>

namespace ClientWeaponIdle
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

extern "C" int Sequence_1405FA240(Weapon*, int);
extern "C" bool Alternate_14086B040(byte*);
extern "C" bool TryPlay_140A58440(Weapon*, int);

// @decomp va=0x140a439b0 symbol=ClientIdle_140A439B0 status=cleaned name=ClientIdle subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ClientIdle_140A439B0(Weapon* self)
{
    if (!self->Field<byte>(0x1e4c))
    {
        byte* owner = Resolve(self->Field<unsigned>(0x1300));
        using Player = byte* (*)(byte*);
        byte* player = owner ? (*reinterpret_cast<Player**>(owner))[0x550 / 8](owner) : nullptr;
        if (player && player[0x2604] && (!self->Field<byte>(0x19f7) || self->Field<int>(0x1344) != 9) && Sequence_1405FA240(self, 478) != -1)
        {
            SetState_140A43910(self, 8);
            bool change = Alternate_14086B040(player) ? self->Field<int>(0x132c) != 592 : self->Field<int>(0x132c) != 478;
            if (change)
            {
                TryPlay_140A58440(self, 478);
                self->Field<float>(0x1340) = Time();
            }
            return;
        }
    }
    if (Time() >= self->Field<float>(0x1340))
    {
        int state = self->Field<int>(0x1344);
        if (state)
        {
            if (state == 13)
            {
                self->Field<byte>(0x13a6) = 0;
                self->Field<int>(0x1400) = 0;
            }
            SetState_140A43910(self, 0);
        }
        if (self->Field<byte>(0x16ac) || self->Field<int>(0x132c) == 557)
        {
            int index = self->Field<int>(0x24e4);
            int activity = unsigned(index) - 1 <= 2 && self->Field<byte>(0x29e2 + index) ? 468 + index : 468;
            int selected = Activity_140A57DC0(self, activity);
            if (selected == 468 || !Play_140A35C70(self, selected))
                Play_140A35C70(self, 468);
        }
    }
}
}


