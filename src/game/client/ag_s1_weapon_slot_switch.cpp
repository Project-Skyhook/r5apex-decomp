// Client local-player weapon slot switch commands.
// @decomp-flags /d2SSAOptimizer- /GA
#include "tier0/platform.h"

namespace WeaponSlotSwitch
{
struct CHandle
{
    u16 m_Index;
    u16 m_Serial;
};

struct CEntInfo
{
    void* m_pEntity;     // +0x00
    s32 m_SerialNumber;  // +0x08
    u8 m_pad0c[0x14];
};

struct IWeaponSwitchVtbl
{
    u8 m_pad00[0x50];
    void (*SelectSlot)(void* self, s32 unused, s32 slot);
    void (*ConfirmSlot)(void* self);
};

struct IWeaponSwitch
{
    IWeaponSwitchVtbl* vtbl;
};

struct CPlayer
{
    u8 m_pad00[0x16b8];
    u32 m_hWeaponSlot0;      // +0x16b8
    u32 m_hWeaponSlot1;      // +0x16bc
    u32 m_hWeaponSlot2;      // +0x16c0
    u8 m_pad16c4[0xac0];
    u8 m_bFlag2184;          // +0x2184
    u8 m_pad2185[0xaf7];
    u8 m_bFlag2C7C;          // +0x2c7c
    u8 m_pad2c7d[0x13e3];
    s32 m_nActiveSlot;       // +0x4060
};

extern "C" CHandle g_hLocalPlayer_141732B04;
extern "C" CEntInfo g_EntityList_141F33F58[];
extern "C" IWeaponSwitch g_WeaponSwitch_1422D0710;
extern "C" bool IsBlocked_140867F10(CPlayer* player);
extern "C" u8 GetState_1407D1380(CPlayer* player);

static FORCEINLINE CPlayer* GetLocalPlayer()
{
    if (*reinterpret_cast<u32*>(&g_hLocalPlayer_141732B04) == 0xFFFFFFFFu)
        return nullptr;
    CEntInfo* info = &g_EntityList_141F33F58[g_hLocalPlayer_141732B04.m_Index];
    if (info->m_SerialNumber != g_hLocalPlayer_141732B04.m_Serial)
        return nullptr;
    return static_cast<CPlayer*>(info->m_pEntity);
}

static FORCEINLINE void* ResolveHandle(u32 handle)
{
    if (handle == 0xFFFFFFFFu)
        return nullptr;
    CEntInfo* info = &g_EntityList_141F33F58[handle & 0xFFFFu];
    if (info->m_SerialNumber != static_cast<s32>(handle >> 16))
        return nullptr;
    return info->m_pEntity;
}

template<s32 Slot>
static FORCEINLINE void SwitchToSlot()
{
    CPlayer* player = GetLocalPlayer();
    if (!player)
        return;
    if (IsBlocked_140867F10(player))
        return;
    if (player->m_bFlag2184 == 1)
        return;
    if (!player->m_bFlag2C7C && GetState_1407D1380(player) == 3)
        return;

    u32* slotHandle = (Slot == 0) ? &player->m_hWeaponSlot0
                    : (Slot == 1) ? &player->m_hWeaponSlot1
                                  : &player->m_hWeaponSlot2;
    CHandle weaponHandle = *reinterpret_cast<CHandle*>(slotHandle);
    if (*reinterpret_cast<u32*>(&weaponHandle) == 0xFFFFFFFFu)
        return;
    CEntInfo* info = &g_EntityList_141F33F58[weaponHandle.m_Index];
    if (info->m_SerialNumber != weaponHandle.m_Serial || !info->m_pEntity)
        return;

    g_WeaponSwitch_1422D0710.vtbl->SelectSlot(&g_WeaponSwitch_1422D0710, 0, Slot);
    if (player->m_nActiveSlot != Slot)
        g_WeaponSwitch_1422D0710.vtbl->ConfirmSlot(&g_WeaponSwitch_1422D0710);
}
} // namespace WeaponSlotSwitch

using namespace WeaponSlotSwitch;

// @decomp va=0x14070b070 symbol=SwitchToWeaponSlot0_14070B070 status=cleaned name=SwitchToWeaponSlot0 subsys=client_entities
extern "C" DECOMP_NOINLINE void SwitchToWeaponSlot0_14070B070()
{
    SwitchToSlot<0>();
}

// @decomp va=0x14070b140 symbol=SwitchToWeaponSlot1_14070B140 status=cleaned name=SwitchToWeaponSlot1 subsys=client_entities
extern "C" DECOMP_NOINLINE void SwitchToWeaponSlot1_14070B140()
{
    SwitchToSlot<1>();
}

// @decomp va=0x14070b210 symbol=SwitchToWeaponSlot2_14070B210 status=cleaned name=SwitchToWeaponSlot2 subsys=client_entities
extern "C" DECOMP_NOINLINE void SwitchToWeaponSlot2_14070B210()
{
    SwitchToSlot<2>();
}
