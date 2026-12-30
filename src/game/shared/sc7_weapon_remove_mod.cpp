#include "tier0/platform.h"
#include "tier0/memalloc.h"
#include "tier1/utlvector.h"
#include "mathlib/vector.h"
#include <intrin.h>

struct CDirtyTbl_SC7
{
    u8 pad_00[0x40];
    volatile short m_Flags[1];
};

struct CGlobalVars_SC7
{
    u8 pad_00[0x78];
    CDirtyTbl_SC7* m_pDirtyTbl;
};

extern "C" CGlobalVars_SC7* g_Global_14D4EC368;
extern "C" bool sub_140C77910(const char* modName, u64 weaponInfo, s32* outIndex);
extern "C" bool sub_14101B6B0(void* self);
extern "C" int sub_1408DDB70(const char* fmt, ...);
extern "C" void* sub_140FFC8E0(void* self);
extern "C" void sub_140B69A90(void* viewmodel, void* weapon, u64 weaponInfo, void* arg);
extern "C" void sub_14101B780(void* self);

// @decomp va=0x14101b970 symbol=CWeaponX_RemoveMod_14101B970 status=cleaned name=sub_14101b970 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void CWeaponX_RemoveMod_14101B970(u8* self, const char* modName)
{
    if (modName && *modName)
    {
        u64 weaponInfo = *reinterpret_cast<u64*>(self + 0x15A8);
        s32 modIndex;
        if (!sub_140C77910(modName, weaponInfo, &modIndex))
            return;

        s32 oldBitfield = *reinterpret_cast<s32*>(self + 0x157C);
        s32 bitsWithoutMod = oldBitfield & ~static_cast<s32>(1u << modIndex);
        s32 combinedBits = bitsWithoutMod | *reinterpret_cast<s32*>(self + 0x1574);
        if (oldBitfield != combinedBits)
        {
            s16 slotA = *reinterpret_cast<s16*>(self + 0x58);
            if (slotA != -1)
                _InterlockedOr16(&g_Global_14D4EC368->m_pDirtyTbl->m_Flags[slotA], 0x200);
            *reinterpret_cast<s32*>(self + 0x157C) = combinedBits;
        }

        if (!sub_14101B6B0(self))
        {
            sub_1408DDB70("Error setting mods on weapon '%s'. See console log for details.", reinterpret_cast<const char*>(self + 5552));
            return;
        }

        if (*reinterpret_cast<s32*>(self + 0x1578) != bitsWithoutMod)
        {
            s16 slotB = *reinterpret_cast<s16*>(self + 0x58);
            if (slotB != -1)
                _InterlockedOr16(&g_Global_14D4EC368->m_pDirtyTbl->m_Flags[slotB], 0x200);
            *reinterpret_cast<s32*>(self + 0x1578) = bitsWithoutMod;
        }
        void* viewmodel = sub_140FFC8E0(self);
        sub_140B69A90(viewmodel, self, weaponInfo, self + 6112);
        sub_14101B780(self);
    }
    else
    {
        sub_1408DDB70("Null string for modname");
    }
}
