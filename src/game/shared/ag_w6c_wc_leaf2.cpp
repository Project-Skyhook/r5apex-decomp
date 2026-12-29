// Source Engine: Compact weapons_and_combat exact helpers (batch 2).
#include "tier0/platform.h"

struct ClientEntInfo_wl3 { void* ent; s32 serial; u8 pad[0x14]; };
struct ServerEntInfo_wl3 { void* ent; s32 serial; u8 pad[0x24]; };

struct WepCliSlots3_wl3
{
    u8 pad00[0x16dc];
    u32 handles[6];  // +0x16dc
    u8 pad16f4[0xef0];
    u32 mask25e4;    // +0x25e4
};

struct WepSrvSlots3_wl3
{
    u8 pad00[0x16b4];
    u32 handles[6];  // +0x16b4
    u8 pad16cc[0x4a10];
    u32 mask60dc;    // +0x60dc
};

struct WepCliSlotMap_wl3
{
    u8 pad00[0x16dc];
    u32 slots[5];    // +0x16dc
    u32 special18;   // +0x16f0
    u32 special0;    // +0x16f4
};

struct RingErase_wl3
{
    u8 pad00[0x4b];
    s8 items[8];     // +0x4b
    u8 head;         // +0x53
    u8 count;        // +0x54
};

extern "C" {
    extern ClientEntInfo_wl3 g_ClientEntList_wl3[];
    extern ServerEntInfo_wl3 g_ServerEntList_wl3[];
}

static FORCEINLINE void* GetCliSlot_wl3(WepCliSlots3_wl3* self, u32 idx)
{
    if (idx >= 6)
        return nullptr;
    u32 h = self->handles[idx];
    if (h == ~0u)
        return nullptr;
    ClientEntInfo_wl3* info = &g_ClientEntList_wl3[static_cast<u16>(h)];
    return (info->serial == static_cast<s32>(h >> 16)) ? info->ent : nullptr;
}

static FORCEINLINE void* GetSrvSlot_wl3(WepSrvSlots3_wl3* self, u32 idx)
{
    if (idx >= 6)
        return nullptr;
    u32 h = self->handles[idx];
    if (h == ~0u)
        return nullptr;
    ServerEntInfo_wl3* info = &g_ServerEntList_wl3[static_cast<u16>(h)];
    return (info->serial == static_cast<s32>(h >> 16)) ? info->ent : nullptr;
}

// @decomp va=0x140a426b0 symbol=ClientWep_IsSlotMaskSet_a426b0 status=cleaned name=sub_140a426b0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool ClientWep_IsSlotMaskSet_a426b0(WepCliSlots3_wl3* self, void* target)
{
    for (s32 i = 0; i < 5; ++i)
    {
        if (target == GetCliSlot_wl3(self, i))
            return (self->mask25e4 & (0x100000u << i)) != 0;
    }
    return false;
}

// @decomp va=0x141006530 symbol=ServerWep_IsSlotMaskSet_1006530 status=cleaned name=sub_141006530 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool ServerWep_IsSlotMaskSet_1006530(WepSrvSlots3_wl3* self, void* target)
{
    for (s32 i = 0; i < 5; ++i)
    {
        if (target == GetSrvSlot_wl3(self, i))
            return (self->mask60dc & (0x100000u << i)) != 0;
    }
    return false;
}

// @decomp va=0x140a3ce20 symbol=RingBuf_Erase_a3ce20 status=cleaned name=sub_140a3ce20 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool RingBuf_Erase_a3ce20(RingErase_wl3* self, s32 val)
{
    u64 start = self->head;
    u64 end = start + self->count;
    for (u64 i = start; i < end; ++i)
    {
        if (self->items[i & 7] == val)
        {
            for (u64 j = i; j < end - 1; ++j)
                self->items[j & 7] = self->items[(j + 1) & 7];
            --self->count;
            return true;
        }
    }
    return false;
}

// @decomp va=0x1409dd800 symbol=ClientWep_GetSlotByBit_9dd800 status=cleaned name=sub_1409dd800 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* ClientWep_GetSlotByBit_9dd800(WepCliSlotMap_wl3* self, s32 bit)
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
        {
            u32 hs = self->slots[bit - 20];
            if (hs == ~0u)
                return nullptr;
            ClientEntInfo_wl3* info = &g_ClientEntList_wl3[static_cast<u16>(hs)];
            return (info->serial == static_cast<s32>(hs >> 16)) ? info->ent : nullptr;
        }
    }
    if (h != ~0u && g_ClientEntList_wl3[static_cast<u16>(h)].serial == static_cast<s32>(h >> 16))
        return g_ClientEntList_wl3[static_cast<u16>(h)].ent;
    return nullptr;
}
