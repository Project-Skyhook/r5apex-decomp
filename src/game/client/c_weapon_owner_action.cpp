#include "game/client/entity_handle_lookup.h"
#include "tier0/index_bits.h"

using namespace ClientHandles;

extern "C" bool Weapon_ValidateOwnerAction_Client_140A3F890(u8*, u8*);

static FORCEINLINE u8* ResolveWeaponOwner(u32 handle)
{
    if (IndexOps::ThroughSimd(handle) == ~0u)
        return nullptr;
    const Entry& entry = g_ClientEntList_141F33F58[u16(IndexOps::ThroughSimd(handle))];
    if (entry.serial != IndexOps::ThroughCarry(handle) >> 16)
        return nullptr;

    return entry.entity;
}

// @decomp va=0x140a61710 status=cleaned subsys=weapons_and_combat symbol=CheckWeaponOwnerAction_140A61710
extern "C" DECOMP_NOINLINE bool CheckWeaponOwnerAction_140A61710(u8* obj)
{
    if (obj)
    {
        void** vt = *reinterpret_cast<void***>(obj);
        u8* wep = reinterpret_cast<u8* (__fastcall*)(u8*)>(vt[0x608 / 8])(obj);
        if (wep)
        {
            u8* owner = ResolveWeaponOwner(*reinterpret_cast<u32*>(wep + 0x1300));
            if (owner)
            {
                void** ovt = *reinterpret_cast<void***>(owner);
                u8* sub = reinterpret_cast<u8* (__fastcall*)(u8*)>(ovt[0x550 / 8])(owner);
                if (sub)
                {
                    return Weapon_ValidateOwnerAction_Client_140A3F890(wep, sub);
                }
            }
        }
    }
    return true;
}
