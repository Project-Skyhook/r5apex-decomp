#include "game/server/entity_handle_lookup.h"

using namespace ServerHandles;

extern "C" void DevWarning_8ddb70(const char* fmt, ...);

extern "C" u8 g_Empty_141324120[];
extern "C" u8 g_PredictionContext_14D4EB6F0[];
extern "C" u8 g_ModelNames_14D4EC3A0[];

struct CWeaponX_Check
{
    u8 _pad00[0x11F0];
    u32 m_hOwner;            // 0x11F0
    u8 _pad11F4[0x398];
    s32 m_bHasProjModel;     // 0x158C
    u32 m_iProjectileModel;  // 0x1590
};

// @decomp va=0x141014920 size=212 symbol=CWeaponX_ValidateProjectileCall status=cleaned name=sub_141014920 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE u8 CWeaponX_ValidateProjectileCall(CWeaponX_Check* weapon, const char* funcName, u8 clientPredicted)
{
    u32 ownerHandle = weapon->m_hOwner;
    if (IsAssigned(ownerHandle) &&
        g_EntInfoList_14241F1A8[static_cast<u16>(ownerHandle)].serial == (ownerHandle >> 16) &&
        g_EntInfoList_14241F1A8[static_cast<u16>(ownerHandle)].entity)
    {
        if (!weapon->m_bHasProjModel)
        {
            u32 projModel = weapon->m_iProjectileModel;
            const char* modelName;
            if (projModel == 0xFFFFu || projModel == 0xFFu)
            {
                modelName = reinterpret_cast<const char*>(g_Empty_141324120);
            }
            else
            {
                void* mgr = *reinterpret_cast<void**>(g_ModelNames_14D4EC3A0);
                typedef const char*(__fastcall* GetNameFn)(void*, u32);
                void** vtbl = *reinterpret_cast<void***>(mgr);
                modelName = reinterpret_cast<GetNameFn>(vtbl[0x50 / sizeof(void*)])(mgr, projModel);
            }
            DevWarning_8ddb70("Called %s() on weapon \"%s\" with no projectile model\n", funcName, modelName);
            return 0;
        }

        if (clientPredicted && !*reinterpret_cast<void**>(g_PredictionContext_14D4EB6F0))
        {
            DevWarning_8ddb70("Called %s() with clientPredicted = true when not in predictable code", funcName);
            return 0;
        }

        return 1;
    }

    DevWarning_8ddb70("Called %s() on a weapon that has no owner", funcName);
    return 0;
}
