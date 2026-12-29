// @decomp-flags /fp:precise
// Source Engine particles: find best matching weapon in inventory.
#include "tier0/platform.h"

namespace AgW4nPartB536C0
{
struct EntInfo_48
{
    u8* m_pEntity;
    s32 m_nSerial;
    u32 pad0C;
    u8 pad10[0x20];
};
static_assert(sizeof(EntInfo_48) == 0x30, "EntInfo_48 size");

struct EntVtbl
{
    u8 pad00[0x2E8];
    bool (*IsPlayer)(void* self);
    u8 pad2F0[0xA58 - 0x2F0];
    u8* (*GetInventory)(void* self);
};

struct HandleList
{
    u8 pad00[0x08];
    u32 m_hA[9];
};

struct WepInfo
{
    u8 pad00[0x264];
    s32 category;
};

struct Weapon
{
    u8 pad00[0x1238];
    u8 flag1238;
    u8 pad1239[0x15A8 - 0x1239];
    WepInfo* info;
    u8 pad15B0[0x2750 - 0x15B0];
    u32 kind;
};

extern "C"
{
    extern EntInfo_48 g_EntList_14241F1A8[];
    Weapon* sub_140bf2550(void* player, s32 arg);
    bool CheckEnt_140B52D20(HandleList* inv, Weapon* wep);
}

static __forceinline u8* ResolveHandle(u32 h)
{
    if (h != 0xFFFFFFFFu)
    {
        EntInfo_48* info = &g_EntList_14241F1A8[static_cast<u16>(h)];
        if (info->m_nSerial == static_cast<s32>(h >> 16))
            return info->m_pEntity;
    }
    return nullptr;
}
} // namespace AgW4nPartB536C0

using namespace AgW4nPartB536C0;

// @decomp va=0x140b536c0 size=251 status=cleaned symbol=EntInv_FindBestWeapon_140B536C0 name=sub_140b536c0 subsys=particles
extern "C" DECOMP_NOINLINE Weapon* EntInv_FindBestWeapon_140B536C0(u8* self, s32 arg)
{
    if ((*reinterpret_cast<EntVtbl**>(self))->IsPlayer(self))
    {
        u8* p = (*reinterpret_cast<EntVtbl**>(self))->IsPlayer(self) ? self : nullptr;
        Weapon* found = sub_140bf2550(p, arg);
        if (found)
            return found;
    }
    Weapon* best = nullptr;
    HandleList* inv = reinterpret_cast<HandleList*>((*reinterpret_cast<EntVtbl**>(self))->GetInventory(self));
    for (s64 i = 0; i < 9; ++i)
    {
        if (static_cast<u32>(i) < 9u)
        {
            Weapon* wep = reinterpret_cast<Weapon*>(ResolveHandle(inv->m_hA[static_cast<s32>(i)]));
            if (wep
                && (wep->kind - 1u) > 4u
                && wep->info->category != 2
                && wep->flag1238
                && !CheckEnt_140B52D20(inv, wep))
            {
                best = wep;
            }
        }
    }
    return best;
}
