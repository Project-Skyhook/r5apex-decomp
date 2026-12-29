// Script binding: sets active weapon mods from a Squirrel array of mod names.
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct CGlobalVars
{
    u8 pad_00[0x78];
    u8* m_pEdicts;
};

struct CEntInfo
{
    u8* m_pEntity;
    int m_SerialNumber;
    CEntInfo* m_pPrev;
    CEntInfo* m_pNext;
    u8 pad[0x10];
};

struct SQObject
{
    u8 pad_00[0x10];
    u32 m_type;
};

struct HSQUIRRELVM_Fake
{
    u8 pad_00[0x58];
    SQObject* m_pStackArg; // +0x58 (index 0xB)
};

struct ModBitfield
{
    u32 m_bits;
    u8 pad_04[0x14];
};

struct CWeapon
{
    u8 pad_00[0x58];
    short m_nEdictIndex;  // +0x58
    u8 pad_5A[0x1196];
    u32 m_hOwner;         // +0x11F0 (0x47c * 4)
    u8 pad_11F4[0x380];
    u32 m_nBaseMods;      // +0x1574 (0x55d * 4)
    u32 m_nActiveMods;    // +0x1578 (0x55e * 4)
    u32 m_nCombinedMods;  // +0x157C (0x55f * 4)
    u8 pad_1580[0x28];
    void* m_pWeaponInfo;  // +0x15A8 (0x56a * 4)
    char m_szName[0x230]; // +0x15B0 (0x56c * 4)
    u8 m_extra17E0[1];    // +0x17E0 (0x5f8 * 4)
};
} // namespace

extern "C" CGlobalVars* g_Global_14D4EC368;
extern "C" CEntInfo g_Global_14241F1A8[];

extern "C" void sub_1408DDB70(const char* fmt, ...);
extern "C" bool sub_140C77A30(HSQUIRRELVM_Fake* vm, int idx, void* weaponInfo, u32* out);
extern "C" bool sub_14101B6B0(CWeapon* w);
extern "C" void sub_14101B780(CWeapon* w);
extern "C" void sub_14101E1E0(CWeapon* w);
extern "C" void sub_140B69A90(int zero, CWeapon* w, void* weaponInfo, void* extra);

static FORCEINLINE void MarkDirty(CWeapon* w)
{
    if (w->m_nEdictIndex != -1)
    {
        short* pFlags = reinterpret_cast<short*>(g_Global_14D4EC368->m_pEdicts + 0x40) + w->m_nEdictIndex;
        _InterlockedOr16(pFlags, 0x200);
    }
}

static FORCEINLINE u8* LookupEnt(u32 handle)
{
    if (handle == 0xFFFFFFFFu)
        return nullptr;
    const CEntInfo* info = &g_Global_14241F1A8[handle & 0xFFFF];
    if (info->m_SerialNumber != static_cast<int>(handle >> 16))
        return nullptr;
    return info->m_pEntity;
}

// @decomp va=0x1410204b0 symbol=Func_1410204B0 status=cleaned name=sub_1410204b0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int Func_1410204B0(CWeapon* self, HSQUIRRELVM_Fake* vm)
{
    if (vm->m_pStackArg->m_type != 0x8000040u)
    {
        sub_1408DDB70("Argument must be array of mod names.");
        return 0;
    }

    u32 mods;
    if (!sub_140C77A30(vm, 2, self->m_pWeaponInfo, &mods))
    {
        sub_1408DDB70("Error calculating bitfield for mods on weapon '%s'. See console log for details.", self->m_szName);
        return 0;
    }

    u32 combined = self->m_nBaseMods | mods;
    if (self->m_nCombinedMods != combined)
    {
        MarkDirty(self);
        self->m_nCombinedMods = combined;
    }
    u32 mods2 = mods;

    if (!sub_14101B6B0(self))
    {
        sub_1408DDB70("Error setting mods on weapon '%s'. See console log for details.", self->m_szName);
        return 0;
    }

    if (self->m_nActiveMods != mods2)
    {
        if (self->m_nEdictIndex != -1)
        {
            short* pFlags = reinterpret_cast<short*>(g_Global_14D4EC368->m_pEdicts + 0x40) + self->m_nEdictIndex;
            _InterlockedOr16(pFlags, 0x200);
            mods2 = mods;
        }
        self->m_nActiveMods = mods2;
    }

    sub_14101B780(self);

    if (static_cast<u32>(self->m_hOwner) == 0xFFFFFFFFu
        || g_Global_14241F1A8[static_cast<u16>(self->m_hOwner)].m_SerialNumber != static_cast<int>(static_cast<u32>(self->m_hOwner) >> 16)
        || g_Global_14241F1A8[static_cast<u16>(self->m_hOwner)].m_pEntity == nullptr)
    {
        sub_14101B6B0(self);
        sub_14101E1E0(self);
        sub_140B69A90(0, self, self->m_pWeaponInfo, self->m_extra17E0);
    }

    return 0;
}
