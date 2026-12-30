#include "tier0/platform.h"
#include "tier0/memalloc.h"
#include "tier1/utlvector.h"
#include "mathlib/vector.h"

struct CEntInfo
{
    void* m_pEntity;
    u32 m_SerialNumber;
    u32 m_pad8;
    CEntInfo* m_pPrev;
    CEntInfo* m_pNext;
    u64 m_pad[2];
};

struct ConVarInt
{
    u8 pad0[0x6C];
    int nValue;
};

struct ConVarStr
{
    u8 pad0[0x58];
    const char* pszString;
};

struct PickupWeapon
{
    void** vtable;
    u8 pad8[0x38];
    u8 animBlock[0x4];
    u8 pad44[0x11AC];
    u32 hOwner;           // +0x11F0 (0x47c * 4)
    u8 pad11F4[0x30];
    int state;            // +0x1224 (0x489 * 4)
    u8 pad1228[0x35E];
    u8 bLocked;           // +0x1586
    u8 pad1587[0x21];
    u8* pInfo;            // +0x15A8 (0x56a * 4)
    u8 extraInfo[4];      // +0x15B0 (0x56c * 4)
    u8 pad15B4[0x3EC];
    u32 itemId;           // +0x19A0 (0x668 * 4)
    u8 pad19A4[0x15D];
    u8 bNeedRestore;      // +0x1B01
    u8 pad1B02[0xC4E];
    int category;         // +0x2750 (0x9d4 * 4)
    int subIdx;           // +0x2754 (0x9d5 * 4)
};

struct PickupPlayer
{
    u8 pad0[0x234];
    u32 flags;
    u8 pad238[0x1378];
    u8 bInMenu;           // +0x15B0
    u8 pad15B1[0xD7];
    u8 inventory[8];      // +0x1688
    u8 pad1690[0x3C];
    u32 hSlotWeapon[5];   // +0x16CC
};

extern "C" bool sub_140B52440(PickupPlayer* player, PickupWeapon* wep);
extern "C" u8* sub_140B53400(void* inv, u32 itemId);
extern "C" void* sub_140B544E0(void* inv, u8* pBlock);
extern "C" u8 sub_140CD9C50(PickupWeapon* wep, void* inv);
extern "C" u8 sub_140CD9E80(PickupWeapon* wep, void* inv);
extern "C" int sub_140CDA030(void* inv, PickupWeapon* wep);
extern "C" void sub_140DC4200(PickupPlayer* player, PickupWeapon* wep);
extern "C" void sub_140E37010(u8* block);
extern "C" void sub_140FFD5C0(PickupWeapon* wep, PickupPlayer* player);
extern "C" bool sub_140FFE220(PickupWeapon* wep, PickupPlayer* player, u32 mask, int flags);
extern "C" bool sub_14101DFA0(PickupWeapon* wep);
extern "C" void sub_14103ECD0(PickupPlayer* player, PickupPlayer* player2, const char* msg);

extern "C" u8 g_Global_141324120[];
extern "C" ConVarInt* g_Global_142327B08;
extern "C" ConVarInt* g_Global_14232B748;
extern "C" CEntInfo g_Global_14241F1A8[];
extern "C" ConVarInt* g_Global_1427B1048;
extern "C" u32 g_Global_1427BB0A8;
extern "C" ConVarStr* g_Global_1427BB0B8;

static inline void* LookupEnt(u32 h)
{
    if (h == 0xFFFFFFFFu)
        return nullptr;
    u32 idx = (u16)h;
    if (g_Global_14241F1A8[idx].m_SerialNumber != (h >> 16))
        return nullptr;
    return g_Global_14241F1A8[idx].m_pEntity;
}

// @decomp va=0x140dc36d0 symbol=Func_140DC36D0 status=cleaned name=sub_140dc36d0 subsys=server_and_world
extern "C" DECOMP_NOINLINE int Func_140DC36D0(PickupPlayer* player, PickupWeapon* wep)
{
    if (g_Global_1427B1048->nValue != 0)
        return 0;
    if (player->bInMenu != 0 || LookupEnt(wep->hOwner) != nullptr)
        return 0;
    if (!sub_140FFE220(wep, player, 0x46404033u, 0) && !(player->flags & 0x8000u))
        return 0;
    if (wep->bLocked != 0)
        return 0;
    if (!sub_14101DFA0(wep))
        return 0;

    if (g_Global_142327B08->nValue != 0 && (u32)(wep->category - 1) <= 4)
    {
        if (sub_140B52440(player, wep))
        {
            u8* slotInfo = sub_140B53400(player->inventory, wep->itemId);
            if (!slotInfo || *(u32*)(slotInfo + 0x1224) == 0)
            {
                u8* existing = (u8*)LookupEnt(player->hSlotWeapon[wep->subIdx]);
                if (!existing || (u32)(*(int*)(existing + 0x2750) - 1) > 4)
                {
                    sub_140DC4200(player, wep);
                    return wep->state;
                }
            }
        }
    }

    int result;
    if (g_Global_14232B748->nValue != 0)
    {
        result = sub_140CDA030(player->inventory, wep);
        if (result == 0)
            return 0;
    }
    else
    {
        if (!sub_140B544E0(player->inventory, wep->extraInfo))
            return 0;
        if ((u32)(wep->category - 1) <= 4 || *(u32*)(wep->pInfo + 0x264) == 2)
            result = sub_140CD9E80(wep, player->inventory);
        else
            result = sub_140CD9C50(wep, player->inventory);
        if (result == 0)
            return 0;
    }

    if (wep->bNeedRestore != 0 && !sub_14101DFA0(wep))
    {
        sub_140E37010(wep->animBlock);
        sub_140FFD5C0(wep, player);
    }

    if (g_Global_1427BB0A8 & 0x1000u)
    {
        sub_14103ECD0(player, player, "FCVAR_NEVER_AS_STRING");
    }
    else
    {
        const char* s = g_Global_1427BB0B8->pszString;
        sub_14103ECD0(player, player, s ? s : (const char*)g_Global_141324120);
    }
    return result;
}
