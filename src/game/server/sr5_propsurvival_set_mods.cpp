#include "tier0/platform.h"
#include <intrin.h>

struct WeaponNameEntry_PS;
extern "C" void sub_1408DDB70(const char* fmt, ...);
extern "C" const char* sub_140C0FC20(void* self);
extern "C" u8 sub_140C77A30(void* vm, s32 argIdx, void* table, u32* outBits);

extern "C" WeaponNameEntry_PS* g_Global_142391238;
extern "C" u8 g_Global_14D4EC368[];

struct WeaponNameEntry_PS
{
    u8 _pad00[0x10];
    void* m_pModTable;
};

struct CDirtyTable_PS
{
    u8 _pad00[0x40];
    s16 flags[1];
};

struct CGlobalVars_PS
{
    u8 _pad00[0x78];
    CDirtyTable_PS* m_pDirty;
};

struct SQVM_PS
{
    u8 _pad00[0x58];
    u8* _stackbase;
};

struct CPropSurvival_PS
{
    u8 _pad00[0x58];
    s16 m_nEdictIndex;      // 0x58
    u8 _pad5A[0x11A2];
    s32 m_weaponNameIndex;  // 0x11FC
    u32 m_modBitField;      // 0x1200
    u16 m_weaponTableIndex; // 0x1204
};

// @decomp-ltcg
// @decomp va=0x140c0fec0 symbol=CPropSurvival_SetMods status=cleaned name=CPropSurvival::SetMods subsys=server_and_world
extern "C" DECOMP_NOINLINE u64 CPropSurvival_SetMods(CPropSurvival_PS* self, SQVM_PS* v)
{
    if (self->m_weaponNameIndex == 0xFF)
    {
        sub_1408DDB70("Attempted to perform SetMods on a survival prop with no weapon name. Make sure to call SetWeaponName on the prop");
        return 0;
    }

    if (*reinterpret_cast<const u32*>(v->_stackbase + 0x10) != 0x08000040u)
    {
        sub_1408DDB70("Argument must be array of mod names.");
        return 0;
    }

    u32 weaponIdx = self->m_weaponTableIndex;
    u32 computedMods = 0;
    s32 argSlot = 2;
    void* modTable = g_Global_142391238[weaponIdx].m_pModTable;
    if (!sub_140C77A30(v, argSlot, modTable, &computedMods))
    {
        const char* weaponName = sub_140C0FC20(self);
        sub_1408DDB70(
            "Error calculating bitfield for mods on survival pickup weapon '%s'. See console log for details.",
            weaponName);
        return 0;
    }

    if (self->m_modBitField != computedMods)
    {
        s16 edictIdx = self->m_nEdictIndex;
        if (edictIdx != -1)
        {
            CGlobalVars_PS* gpGlobals = *reinterpret_cast<CGlobalVars_PS**>(g_Global_14D4EC368);
            _InterlockedOr16(reinterpret_cast<volatile short*>(&gpGlobals->m_pDirty->flags[edictIdx]), 0x200);
        }
        self->m_modBitField = computedMods;
    }
    return 0;
}
