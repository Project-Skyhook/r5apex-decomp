// @decomp-flags /fp:precise
// Source Engine: Weapon owner-based state validity check and auto-reset (client and server).
#include "tier0/platform.h"

namespace
{
struct GlobalVarsBase
{
    uint8_t pad_0000[0x28];
    float curtime; // 0x28
};

struct ClientOwnerEntity
{
    uint8_t pad_0000[0x2c90];
    int32_t m_ownerState; // 0x2c90
};

struct ServerOwnerEntity
{
    uint8_t pad_0000[0x6ee0];
    int32_t m_ownerState; // 0x6ee0
};

struct ClientWeaponEntityCheck
{
    uint8_t pad_0000[0x1328];
    int32_t m_weaponType;  // 0x1328
    uint8_t pad_132c[0x14];
    float m_nextTime;      // 0x1340
    int32_t m_state;       // 0x1344
    uint8_t pad_1348[0x1];
    uint8_t m_bBlocked;    // 0x1349
    uint8_t pad_134a[0x1676];
    uint32_t m_ownerFlags; // 0x29c0
};

struct ServerWeaponEntityCheck
{
    uint8_t pad_0000[0x1218];
    int32_t m_weaponType;  // 0x1218
    uint8_t pad_121c[0x14];
    float m_nextTime;      // 0x1230
    int32_t m_state;       // 0x1234
    uint8_t pad_1238[0x1];
    uint8_t m_bBlocked;    // 0x1239
    uint8_t pad_123a[0x16f6];
    uint32_t m_ownerFlags; // 0x2930
};
} // namespace

extern "C" GlobalVarsBase* gpGlobals_Client_14171F448;
extern "C" GlobalVarsBase* g_Globals_14D4EC368;
extern "C" bool OwnerCheck_Client_1407D12C0(ClientOwnerEntity* owner, uint32_t flags);
extern "C" bool Weapon_ShouldReset_Client_140A50FE0(ClientWeaponEntityCheck* self);
extern "C" void Weapon_ResetState_Client_140A50ED0(ClientWeaponEntityCheck* self, bool flag);
extern "C" bool OwnerCheck_Server_140B55030(ServerOwnerEntity* owner, uint32_t flags);
extern "C" bool Weapon_ShouldReset_Server_141013C30(ServerWeaponEntityCheck* self);
extern "C" void Weapon_ResetState_Server_141013A90(ServerWeaponEntityCheck* self, bool flag);

// @decomp va=0x140a3f890 symbol=Weapon_ValidateOwnerAction_Client_140A3F890 status=cleaned name=Weapon_ValidateOwnerAction_Client subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool Weapon_ValidateOwnerAction_Client_140A3F890(
    ClientWeaponEntityCheck* self,
    ClientOwnerEntity* owner)
{
    if (!OwnerCheck_Client_1407D12C0(owner, self->m_ownerFlags))
        return false;
    if (self->m_bBlocked)
        return false;

    int32_t state = self->m_state;
    if ((state == 2 || state == 4 || state == 11) && owner->m_ownerState != 4)
    {
        if (self->m_nextTime > gpGlobals_Client_14171F448->curtime)
            return true;
    }

    if (self->m_weaponType != 0x21d && Weapon_ShouldReset_Client_140A50FE0(self))
        Weapon_ResetState_Client_140A50ED0(self, false);

    return true;
}

// @decomp va=0x141004770 symbol=Weapon_ValidateOwnerAction_Server_141004770 status=cleaned name=Weapon_ValidateOwnerAction_Server subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool Weapon_ValidateOwnerAction_Server_141004770(
    ServerWeaponEntityCheck* self,
    ServerOwnerEntity* owner)
{
    if (!OwnerCheck_Server_140B55030(owner, self->m_ownerFlags))
        return false;
    if (self->m_bBlocked)
        return false;

    int32_t state = self->m_state;
    if ((state == 2 || state == 4 || state == 11) && owner->m_ownerState != 4)
    {
        if (self->m_nextTime > g_Globals_14D4EC368->curtime)
            return true;
    }

    if (self->m_weaponType != 0x21d && Weapon_ShouldReset_Server_141013C30(self))
        Weapon_ResetState_Server_141013A90(self, false);

    return true;
}
