// SetActiveWeaponPrimaryAmmoTotal: validates active weapon slot, clamps ammo to capacity, and marks edict changed.
#include "tier0/platform.h"
#include <intrin.h>

namespace SetAmmoCDE960
{
struct GlobalVars
{
    byte pad00[0x78];
    byte* pEdicts; // +0x78
};

struct Weapon
{
    byte pad00[0x58];
    s16 m_iEdict;       // +0x58
    byte pad5A[0x11ce];
    s32 m_iAmmo1228;    // +0x1228
    byte pad122C[0x8a0];
    s32 m_iMaxAmmo1ACC; // +0x1acc
};

struct Inventory
{
    byte pad00[0x44];
    u32 m_hWeapons[3]; // +0x44
};

struct CEntInfo
{
    Weapon* m_pEntity;
    u32 m_SerialNumber;
    u32 pad0C;
    CEntInfo* m_pPrev;
    CEntInfo* m_pNext;
    byte pad20[0x10];
};

struct Character
{
    void** vtbl;
};

extern "C" GlobalVars* g_pGlobals_14D4EC368;
extern "C" CEntInfo g_EntInfoList_14241F1A8[];
extern "C" void Warn_1408DDB70(const char* fmt, ...);

using GetInventoryFn = Inventory* (*)(Character*);

static __forceinline Weapon* LookupEntity(u32 handle)
{
    if (handle == 0xffffffffu)
        return nullptr;
    u16 idx = static_cast<u16>(handle);
    u32 serial = handle >> 16;
    if (g_EntInfoList_14241F1A8[idx].m_SerialNumber != serial)
        return nullptr;
    return g_EntInfoList_14241F1A8[idx].m_pEntity;
}
} // namespace SetAmmoCDE960

// @decomp va=0x140cde960 symbol=SetActiveWeaponPrimaryAmmoTotal_140CDE960 status=cleaned name=sub_140cde960 subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetActiveWeaponPrimaryAmmoTotal_140CDE960(
    SetAmmoCDE960::Character* self, s32 slot, s32 ammo)
{
    using namespace SetAmmoCDE960;
    if (static_cast<u32>(slot) >= 3)
    {
        Warn_1408DDB70("SetActiveWeaponPrimaryAmmoTotal: invalid active slot specified %d.", slot);
        return;
    }
    Inventory* inv = reinterpret_cast<GetInventoryFn>(self->vtbl[0xa58 / 8])(self);
    Weapon* wep = LookupEntity(inv->m_hWeapons[slot]);
    if (!wep)
    {
        Warn_1408DDB70("Character doesn't have an active weapon");
        return;
    }
    s32 maxAmmo = (wep->m_iMaxAmmo1ACC <= 0) ? 0 : wep->m_iMaxAmmo1ACC;
    s32 clamped = (static_cast<u32>(ammo) < static_cast<u32>(maxAmmo)) ? ammo : maxAmmo;
    if (wep->m_iAmmo1228 != clamped)
    {
        if (wep->m_iEdict != -1)
        {
            s64 idx = wep->m_iEdict;
            _InterlockedOr16(
                reinterpret_cast<short*>(g_pGlobals_14D4EC368->pEdicts + 0x40 + idx * 2), 0x200);
        }
        wep->m_iAmmo1228 = clamped;
    }
}
