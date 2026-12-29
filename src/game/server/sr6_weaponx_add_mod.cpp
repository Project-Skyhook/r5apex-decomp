#include "tier0/platform.h"
#include <intrin.h>

struct DirtyTable
{
    u8 pad_00[0x40];
    s16 m_Flags[1];
};

struct CGlobalVarsBase
{
    u8 pad_00[0x78];
    DirtyTable* m_pDirtyTbl;
};

extern "C" CGlobalVarsBase* gpGlobals_14D4EC368;

extern "C" s32 SQVM_ScriptError_1408DDB70(const char* fmt, ...);
extern "C" void Weapon_ApplyModBodygroups_140B69A90(void* vm, void* weapon, u64 weaponInfo, void* a4);
extern "C" bool WeaponInfo_FindMod_140C77910(const char* modName, u64 weaponInfo, s32* outIndex);
extern "C" void* CWeaponX_GetWeaponViewmodel_140FFC8E0(void* self);
extern "C" bool Sub_14101B6B0(void* self);
extern "C" void Sub_14101B780(void* self);

// @decomp va=0x14101b830 symbol=CWeaponX_AddMod_14101B830 status=cleaned name=CWeaponX::AddMod subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void CWeaponX_AddMod_14101B830(u8* self, const char* modName)
{
    if (modName && *modName)
    {
        u64 weaponInfo = *reinterpret_cast<u64*>(self + 0x15A8);
        s32 modIndex;
        if (!WeaponInfo_FindMod_140C77910(modName, weaponInfo, &modIndex))
            return;

        s32 oldBitfield = *reinterpret_cast<s32*>(self + 0x157C);
        s32 bitsWithMod = oldBitfield | static_cast<s32>(1u << modIndex);
        s32 combinedBits = bitsWithMod | *reinterpret_cast<s32*>(self + 0x1574);
        if (oldBitfield != combinedBits)
        {
            s16 slotA = *reinterpret_cast<s16*>(self + 0x58);
            if (slotA != -1)
                _InterlockedOr16(&gpGlobals_14D4EC368->m_pDirtyTbl->m_Flags[slotA], 0x200);
            *reinterpret_cast<s32*>(self + 0x157C) = combinedBits;
        }

        if (!Sub_14101B6B0(self))
        {
            SQVM_ScriptError_1408DDB70("Error setting mods on weapon '%s'. See console log for details.", reinterpret_cast<const char*>(self + 5552));
            return;
        }

        if (*reinterpret_cast<s32*>(self + 0x1578) != bitsWithMod)
        {
            s16 slotB = *reinterpret_cast<s16*>(self + 0x58);
            if (slotB != -1)
                _InterlockedOr16(&gpGlobals_14D4EC368->m_pDirtyTbl->m_Flags[slotB], 0x200);
            *reinterpret_cast<s32*>(self + 0x1578) = bitsWithMod;
        }
        void* viewmodel = CWeaponX_GetWeaponViewmodel_140FFC8E0(self);
        Weapon_ApplyModBodygroups_140B69A90(viewmodel, self, weaponInfo, self + 6112);
        Sub_14101B780(self);
    }
    else
    {
        SQVM_ScriptError_1408DDB70("Null string for modname");
    }
}
