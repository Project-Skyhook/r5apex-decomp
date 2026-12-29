// Source Engine: Compact weapons_and_combat exact helpers.
#include "tier0/platform.h"
#include <intrin.h>

struct ClientEntInfo_we { void* ent; s32 serial; u8 pad[0x14]; };
struct ServerEntInfo_we { void* ent; s32 serial; u8 pad[0x24]; };
struct ServerGlobals_we { u8 pad[0x78]; s16* edictFlags; };

struct WepCliAmmo_we
{
    u8 pad00[0x1300];
    u32 hOwner;   // +0x1300
    u8 pad1304[0x858];
    s32 reserve;  // +0x1b5c
};

struct WepForceRel_we
{
    u8 pad00[0x58];
    s16 edictIndex; // +0x58
    u8 pad5a[0x11e6];
    u8 forceRel;    // +0x1240
    u8 pad1241[0x150f];
    s32 state;      // +0x2750
};

struct WepCliSlots_we
{
    u8 pad00[0x16dc];
    u32 handles[6]; // +0x16dc
};

struct WepOwner139_we
{
    u8 pad00[0x11f0];
    u32 hOwner;   // +0x11f0
    u8 pad11f4[0x130];
    s32 modIdx;   // +0x1324
    u8 pad1328[0x280];
    u8* settings; // +0x15a8
    u8 pad15b0[0x11c6];
    u16 flag2776; // +0x2776
};

struct DualOwner_unused_we {};
struct WepSlotMap_we
{
    u8 pad00[0x16b4];
    u32 slots[5];    // +0x16b4
    u32 special18;   // +0x16c8
    u32 special0;    // +0x16cc
};

extern "C" {
    extern ClientEntInfo_we g_ClientEntList_we[];
    extern ServerEntInfo_we g_ServerEntList_we[];
    extern ServerGlobals_we* g_Globals_we;
    void Warning_8ddb70(const char* msg);
}

static FORCEINLINE void* GetCliSlot_we(WepCliSlots_we* self, u32 idx)
{
    if (idx >= 6)
        return nullptr;
    u32 h = self->handles[idx];
    if (h == ~0u)
        return nullptr;
    ClientEntInfo_we* info = &g_ClientEntList_we[static_cast<u16>(h)];
    return (info->serial == static_cast<s32>(h >> 16)) ? info->ent : nullptr;
}

// @decomp va=0x140a5a880 symbol=ClientWep_GetAmmo_a5a880 status=cleaned name=sub_140a5a880 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 ClientWep_GetAmmo_a5a880(WepCliAmmo_we* self, s32 mode)
{
    if (mode == 0)
        return self->reserve > 0 ? self->reserve : 0;
    u32 h = self->hOwner;
    u8* owner = (h != ~0u && g_ClientEntList_we[static_cast<u16>(h)].serial == static_cast<s32>(h >> 16))
        ? static_cast<u8*>(g_ClientEntList_we[static_cast<u16>(h)].ent)
        : nullptr;
    return *reinterpret_cast<s32*>(owner + 0x219c);
}

// @decomp va=0x14101aa70 symbol=ServerWep_ForceRelease_101aa70 status=cleaned name=sub_14101aa70 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ServerWep_ForceRelease_101aa70(WepForceRel_we* self)
{
    if (static_cast<u32>(self->state - 1) > 4u)
        return Warning_8ddb70("Calling ForceRelease() only makes sense for offhand weapons right now.");
    if (self->forceRel != 1)
    {
        if (self->edictIndex != -1)
            _InterlockedOr16(g_Globals_we->edictFlags + 32 + self->edictIndex, 0x200);
        self->forceRel = 1;
    }
}

// @decomp va=0x140a5e580 symbol=ClientWep_FindFlaggedSlot_a5e580 status=cleaned name=sub_140a5e580 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* ClientWep_FindFlaggedSlot_a5e580(WepCliSlots_we* self)
{
    for (s32 i = 0; i < 6; ++i)
    {
        u8* wep = static_cast<u8*>(GetCliSlot_we(self, i));
        if (wep && wep[0x27c0])
            return wep;
    }
    return nullptr;
}

// @decomp va=0x140ff8ba0 symbol=CWeaponX_GetEffectiveOwner_ff8ba0 status=cleaned name=CWeaponX::vfunc_139 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* CWeaponX_GetEffectiveOwner_ff8ba0(WepOwner139_we* self)
{
    s32 idx = self->modIdx;
    if ((idx >= 0 && self->settings[static_cast<s64>(idx) * 256 + 0x578a4]) || self->flag2776)
        return self;
    u32 h = self->hOwner;
    if (h != ~0u && g_ServerEntList_we[static_cast<u16>(h)].serial == static_cast<s32>(h >> 16))
        return g_ServerEntList_we[static_cast<u16>(h)].ent;
    return nullptr;
}

// @decomp va=0x140fa5cb0 symbol=ServerWep_GetSlotByBit_fa5cb0 status=cleaned name=sub_140fa5cb0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* ServerWep_GetSlotByBit_fa5cb0(WepSlotMap_we* self, s32 bit)
{
    u32 h;
    switch (1u << bit)
    {
    case 1u:
        h = self->special0;
        break;
    case 0x40000u:
        h = self->special18;
        break;
    default:
        if (static_cast<u32>(bit - 20) >= 6u)
            return nullptr;
        h = self->slots[bit - 20];
        break;
    }
    if (h != ~0u && g_ServerEntList_we[static_cast<u16>(h)].serial == static_cast<s32>(h >> 16))
        return g_ServerEntList_we[static_cast<u16>(h)].ent;
    return nullptr;
}
