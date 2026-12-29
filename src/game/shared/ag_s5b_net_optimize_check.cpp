// @decomp-remove-flags /GT
// @decomp-flags /GA
// Source Engine: Weapon network optimization eligibility check (client and server).
#include "tier0/platform.h"

namespace
{
struct ConVarBase
{
    uint8_t pad_0000[0x40];
};

struct IConVar
{
    void* methods;
};

struct ConVar : ConVarBase, IConVar
{
    uint8_t pad_0048[0x24];
    int32_t value; // 0x6c
};

struct CvarSystem
{
    using FindFn = ConVar* (*)(CvarSystem*, const char*);
    FindFn* methods;
};

struct WeaponNetInfo
{
    uint8_t pad_0000[0x325];
    uint8_t m_bOptimize; // 0x325
};

struct ClientWeaponNet
{
    uint8_t pad_0000[0x16b8];
    WeaponNetInfo* m_info; // 0x16b8
    uint8_t pad_16c0[0x1318];
    uint16_t m_weaponId;   // 0x29d8
};

struct ServerWeaponNet
{
    uint8_t pad_0000[0x15a8];
    WeaponNetInfo* m_info; // 0x15a8
    uint8_t pad_15b0[0x1398];
    uint16_t m_weaponId;   // 0x2948
};
} // namespace

extern "C" CvarSystem* g_Cvars_14D40B348;
extern "C" ConVar g_EmptyCvar_141F0A360;
extern "C" bool g_WarnMissing_1427D7D3F;
extern "C" uint16_t GetDefaultWeaponId_140C73030();

struct ConVarRef
{
    IConVar* object;
    ConVar* variable;

    explicit ConVarRef(const char* name)
    {
        ConVar* found = g_Cvars_14D40B348
            ? g_Cvars_14D40B348->methods[16](g_Cvars_14D40B348, name)
            : &g_EmptyCvar_141F0A360;
        object = found;
        if (!object)
            object = static_cast<IConVar*>(&g_EmptyCvar_141F0A360);
        variable = static_cast<ConVar*>(object);
        if (object == static_cast<IConVar*>(&g_EmptyCvar_141F0A360) && (g_Cvars_14D40B348 || g_WarnMissing_1427D7D3F))
            g_WarnMissing_1427D7D3F = false;
    }
};

// @decomp va=0x140a39c90 symbol=Weapon_ShouldOptimizeNet_Client_140A39C90 status=cleaned name=Weapon_ShouldOptimizeNet_Client subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool Weapon_ShouldOptimizeNet_Client_140A39C90(
    const ClientWeaponNet* self)
{
    static ConVarRef net_optimize_weapons("net_optimize_weapons");
    if (net_optimize_weapons.variable->value)
    {
        uint16_t id = self->m_weaponId;
        if (id != GetDefaultWeaponId_140C73030() && self->m_info->m_bOptimize)
            return true;
    }
    return false;
}

// @decomp va=0x140ffd790 symbol=Weapon_ShouldOptimizeNet_Server_140FFD790 status=cleaned name=Weapon_ShouldOptimizeNet_Server subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool Weapon_ShouldOptimizeNet_Server_140FFD790(
    const ServerWeaponNet* self)
{
    static ConVarRef net_optimize_weapons("net_optimize_weapons");
    if (net_optimize_weapons.variable->value)
    {
        uint16_t id = self->m_weaponId;
        if (id != GetDefaultWeaponId_140C73030() && self->m_info->m_bOptimize)
            return true;
    }
    return false;
}
