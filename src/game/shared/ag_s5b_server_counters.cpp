// Source Engine: Server networked bullet and projectile counter mutators.
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct ServerGlobals
{
    uint8_t pad_0000[0x78];
    int16_t* edictFlags; // 0x78
};

struct ServerCounterEntity
{
    uint8_t pad_0000[0x58];
    int16_t m_edictIndex;      // 0x58
    uint8_t pad_005a[0xac6];
    int32_t m_bulletCount;     // 0xb20
    int32_t m_projectileCount; // 0xb24
};
} // namespace

extern "C" ServerGlobals* g_Globals_14D4EC368;
extern "C" void ScriptError_1408DDB70(const char* fmt, ...);

static FORCEINLINE void SetCounter(ServerCounterEntity* self, int32_t& field, int32_t value)
{
    if (field != value)
    {
        int16_t idx = self->m_edictIndex;
        if (idx != -1)
            _InterlockedOr16(g_Globals_14D4EC368->edictFlags + idx + 32, 0x200);
        field = value;
    }
}

// @decomp va=0x140fc19f0 symbol=WeaponCounter_AddBullet_140FC19F0 status=cleaned name=WeaponCounter_AddBullet subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void WeaponCounter_AddBullet_140FC19F0(ServerCounterEntity* self)
{
    int32_t count = self->m_bulletCount;
    if (count == 31)
    {
        ScriptError_1408DDB70("Max number of bullets added!");
        return;
    }
    SetCounter(self, self->m_bulletCount, count + 1);
}

// @decomp va=0x140fc1a50 symbol=WeaponCounter_AddProjectile_140FC1A50 status=cleaned name=WeaponCounter_AddProjectile subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void WeaponCounter_AddProjectile_140FC1A50(ServerCounterEntity* self)
{
    int32_t count = self->m_projectileCount;
    if (count == 31)
    {
        ScriptError_1408DDB70("Max number of projectiles added!");
        return;
    }
    SetCounter(self, self->m_projectileCount, count + 1);
}

// @decomp va=0x140fc1ab0 symbol=WeaponCounter_RemoveBullet_140FC1AB0 status=cleaned name=WeaponCounter_RemoveBullet subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void WeaponCounter_RemoveBullet_140FC1AB0(ServerCounterEntity* self)
{
    int32_t count = self->m_bulletCount;
    if (count == 0)
    {
        ScriptError_1408DDB70("Cannot remove a bullet when none exist!");
        return;
    }
    SetCounter(self, self->m_bulletCount, count - 1);
}

// @decomp va=0x140fc1b00 symbol=WeaponCounter_RemoveProjectile_140FC1B00 status=cleaned name=WeaponCounter_RemoveProjectile subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void WeaponCounter_RemoveProjectile_140FC1B00(ServerCounterEntity* self)
{
    int32_t count = self->m_projectileCount;
    if (count == 0)
    {
        ScriptError_1408DDB70("Cannot remove a projectile when none exist!");
        return;
    }
    SetCounter(self, self->m_projectileCount, count - 1);
}
