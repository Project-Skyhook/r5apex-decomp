// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct ServerGlobals
{
    uint8_t pad_0000[0x10];
    float curtime;       // 0x10
    uint8_t pad_0014[0x14];
    float realTime;      // 0x28
    uint8_t pad_002c[0x4c];
    int16_t* edictFlags; // 0x78
};

extern "C" ServerGlobals* g_Globals_14D4EC368;

struct ServerNetVarBase
{
    void** vtbl;
};

struct ServerCooldownMilestone
{
    uint8_t pad_0000[0x58];
    int16_t m_edictIndex;      // 0x58
    uint8_t pad_005a[0x11fe];
    ServerNetVarBase m_netVar; // 0x1258
    uint8_t pad_1260[0x94];
    uint32_t m_milestone;      // 0x12f4
    uint8_t pad_12f8[0x24c];
    float m_val1544;           // 0x1544
    uint8_t pad_1548[0x4];
    float m_val154c;           // 0x154c
    uint8_t pad_1550[0x758];
    float m_cooldownTime;      // 0x1ca8
    uint8_t pad_1cac[0x22];
    uint8_t m_bOverheats;      // 0x1cce
};

static FORCEINLINE void ServerNetworkStateChanged(void* ent)
{
    int16_t idx = *reinterpret_cast<int16_t*>(reinterpret_cast<uint8_t*>(ent) + 0x58);
    if (idx != -1)
    {
        _InterlockedOr16(g_Globals_14D4EC368->edictFlags + idx + 32, 0x200);
    }
}

static FORCEINLINE void NetVarNotify(ServerNetVarBase* base, void* pVar)
{
    typedef void (*Fn)(void*, void*);
    reinterpret_cast<Fn>(base->vtbl[0])(base, pVar);
}
}

extern "C" void Error_1408DDB70(const char* fmt, ...);
extern "C" const char* ServerWeaponGetName_140B61E30(void* self);

// @decomp va=0x141013310 symbol=ServerWeapon_ForceCooldownMilestone_141013310 status=cleaned name=ServerWeapon::ForceCooldownMilestone subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ServerWeapon_ForceCooldownMilestone_141013310(ServerCooldownMilestone* self, int32_t milestone)
{
    if (!self->m_bOverheats)
    {
        Error_1408DDB70(
            "ForceCooldownMilestone: Cannot force a cooldown on weapon '%s' that does not overheat.",
            ServerWeaponGetName_140B61E30(self));
        return;
    }
    if (self->m_cooldownTime <= 0.0f)
    {
        Error_1408DDB70(
            "ForceCooldownMilestone: Cannot force a cooldown on weapon '%s' that does not have cooldown time set.",
            ServerWeaponGetName_140B61E30(self));
        return;
    }
    if (static_cast<uint32_t>(milestone) >= 4)
    {
        Error_1408DDB70(
            "ForceCooldownMilestone: Cooldown milestone %i out of range ( 0 to %i ) on weapon '%s'.",
            milestone,
            4,
            ServerWeaponGetName_140B61E30(self));
        return;
    }
    if (self->m_val1544 != 1.0f)
    {
        ServerNetworkStateChanged(self);
        self->m_val1544 = 1.0f;
    }
    if (self->m_val154c != -1.0f)
    {
        ServerNetworkStateChanged(self);
        self->m_val154c = -1.0f;
    }
    auto* field = &self->m_milestone;
    if (*field != static_cast<uint32_t>(milestone))
    {
        NetVarNotify(reinterpret_cast<decltype(&self->m_netVar)>(reinterpret_cast<byte*>(field) - 0x9c), field);
        *field = milestone;
    }
}
