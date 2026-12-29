// @decomp-ltcg
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"
#include <intrin.h>

namespace ClientWeaponVisible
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
static FORCEINLINE byte* Resolve(unsigned handle)
{
    if (handle == ~0u)
        return nullptr;
    const Entry& entry = g_ClientEntries_141F33F58[int(handle & 65535)];
    return entry.serial == (handle >> 16) ? entry.entity : nullptr;
}



union Handle
{
    unsigned value;
    struct { u16 index, serial; };
};
extern "C" volatile Handle g_Player_14172E9CC;
using Check = bool (*)(Weapon*);
using Get = Weapon* (*)(Weapon*);
using Query = bool (*)(void*, int);
extern "C" Query* g_View_1422D0710;
extern "C" bool IsActive_1407CF1D0(Weapon*, Weapon*);
extern "C" Weapon* Slot_1407CFAB0(Weapon*, int);
extern "C" bool Visible_140A3ACA0(Weapon*);

static FORCEINLINE Weapon* InSlot(Weapon* inventory, unsigned slot, int offset = 0x44)
{
    const unsigned& handle = (&inventory->Field<unsigned>(offset))[slot];
    if (handle == ~0u)
        return nullptr;
    const Entry& entry = g_ClientEntries_141F33F58[handle == ~0u ? 65535 : int(handle & 65535)];
    return entry.serial == (handle >> 16) ? reinterpret_cast<Weapon*>(entry.entity) : nullptr;
}

// @decomp va=0x140a3af50 symbol=ClientVisible_140A3AF50 status=matched name=ClientVisible subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool ClientVisible_140A3AF50(Weapon* self)
{
    int model;
    if (!Resolve(self->Field<unsigned>(0x1300)) && self->Field<int>(0x1320))
        model = self->Field<int>(0x1314) > 0 ? self->Field<int>(0x1314) : self->Field<int>(0x1320);
    else
        model = self->Field<int>(0x1314) > 0 ? self->Field<int>(0x1314) : self->Field<int>(0x1318);
    if (!model)
        return false;
    auto* owner = reinterpret_cast<Weapon*>(Resolve(self->Field<unsigned>(0x1300)));
    if (owner)
    {
        if (_mm_cvtsi128_si32(_mm_cvtsi32_si128(owner->Field<unsigned>(0x394) >> 13)) & 1)
            return false;
        unsigned local = g_Player_14172E9CC.value;
        if (local != ~0u)
        {
            const Entry& entry = g_ClientEntries_141F33F58[int(local & 65535)];
            if (entry.serial == g_Player_14172E9CC.serial && entry.entity &&
                !(*reinterpret_cast<s64*>(entry.entity + 0x9e8) & owner->Field<s64>(0x9e8)))
                return false;
        }
        if (owner->Field<Check*>(0)[0x598 / 8](owner) &&
            IsActive_1407CF1D0(owner->Field<Get*>(0)[0x848 / 8](owner), self))
            return true;
        unsigned slot = self->Field<unsigned>(0x29c0);
        if (slot < 2)
        {
            auto* other = InSlot(owner->Field<Get*>(0)[0x848 / 8](owner), slot);
            if (other && unsigned(other->Field<int>(0x27e0)) - 1 <= 4 &&
                Slot_1407CFAB0(owner, self->Field<int>(0x29c0)) == self)
            {
                byte* data = other->Field<byte*>(0x16b8);
                return data[0x689] || data[0x68a];
            }
        }
    }
    if ((!owner || owner->Field<int>(0x1724) == 1) && (_mm_cvtsi128_si32(_mm_cvtsi32_si128(self->Field<unsigned>(0x3ec) >> 5)) & 1))
        return false;
    if (!owner)
        return true;
    if (owner->Field<byte>(0x198) || (_mm_cvtsi128_si32(_mm_cvtsi32_si128(owner->Field<unsigned>(0x3ec) >> 2)) & 1))
        return false;
    if (Visible_140A3ACA0(self))
        return true;
    Weapon* player = owner->Field<Get*>(0)[0x550 / 8](owner);
    if (player && player->Field<byte>(0x3a92) && !g_View_1422D0710[0x110 / 8](&g_View_1422D0710, 0))
    {
        if (self->Field<int>(0x1330) == 2)
            return true;
    }
    else if (self->Field<unsigned>(0x29c0) < 2)
    {
        auto* inventory = owner->Field<Get*>(0)[0x848 / 8](owner);
        unsigned slot = self->Field<unsigned>(0x29c0);
        auto* selected = InSlot(owner, slot, 0xc8);
        if (selected)
            return selected == self;
        if (InSlot(inventory, slot) == self)
            return (&owner->Field<bool>(0xd0))[slot];
    }
    return *reinterpret_cast<bool*>(self->Field<byte*>(0x16b8) + 0x26c);
}
}
