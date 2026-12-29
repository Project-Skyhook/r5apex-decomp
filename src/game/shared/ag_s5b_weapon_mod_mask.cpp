// Source Engine: Client predicted weapon mod mask updater.
#include "tier0/platform.h"

namespace
{
struct ClientWeaponModMask
{
    uint8_t pad_0000[0x7fc];
    uint8_t m_bPredicted;  // 0x7fc
    uint8_t pad_07fd[0xe87];
    uint32_t m_baseMask;   // 0x1684
    uint32_t m_activeMask; // 0x1688
    uint32_t m_mergedMask; // 0x168c
};
} // namespace

extern "C" uint8_t g_bPredicting_1423312E8;
extern "C" void ScriptError_1408DDB70(const char* fmt, ...);
extern "C" void Weapon_RebuildModState_Client_140A58780(ClientWeaponModMask* self);

// @decomp va=0x140a58a70 symbol=Weapon_SetModMask_Client_140A58A70 status=cleaned name=Weapon_SetModMask_Client subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Weapon_SetModMask_Client_140A58A70(
    ClientWeaponModMask* self,
    uint32_t mask)
{
    if (!g_bPredicting_1423312E8)
    {
        ScriptError_1408DDB70("Cannot be called from non-predicted client script");
        return;
    }
    if (!self->m_bPredicted)
    {
        ScriptError_1408DDB70("Cannot be called on nonpredicted weapons from client script");
        return;
    }

    uint32_t merged = self->m_baseMask | mask;
    self->m_activeMask = mask;
    self->m_mergedMask = merged;
    Weapon_RebuildModState_Client_140A58780(self);
}
