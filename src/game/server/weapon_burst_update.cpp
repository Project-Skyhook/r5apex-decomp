// @decomp-flags /d2SSAOptimizer-
// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct ServerGlobals
{
    u8 reserved[0x28];
    float realTime;
    u8 gap[0x4c];
    short* edictFlags;
};

struct ServerWeaponBurst
{
    uint8_t pad_0000[0x58];
    int16_t m_edictIndex;  // 0x58
    uint8_t pad_005a[0x119e];
    float m_time11f8;      // 0x11f8
    float m_time11fc;      // 0x11fc
    uint8_t pad_1200[0x34];
    int32_t m_state;       // 0x1234
    uint8_t pad_1238[0x2f8];
    uint8_t m_flag1530;    // 0x1530
    uint8_t m_flag1531;    // 0x1531
    uint8_t pad_1532[0x2a];
    int32_t m_burstCount;  // 0x155c
    int32_t m_burstShot;   // 0x1560
    uint8_t pad_1564[0x419];
    uint8_t m_flag197d;    // 0x197d
};
extern "C" ServerGlobals* g_Globals_14D4EC368;
extern "C" bool ServerWeaponCanBurst_14101E070(ServerWeaponBurst*);
extern "C" void Weapon_ResetBurstTime_141004970(ServerWeaponBurst*);
extern "C" bool ServerWeaponFireBurstShot_141009AB0(ServerWeaponBurst*);

static FORCEINLINE void ServerNetworkStateChanged(ServerWeaponBurst* self)
{
    short idx = self->m_edictIndex;
    if (idx != -1)
        _InterlockedOr16(g_Globals_14D4EC368->edictFlags + idx + 32, 0x200);
}
}

// @decomp va=0x141004810 size=343 symbol=ServerWeapon_UpdateBurst_141004810 status=cleaned name=sub_141004810 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool ServerWeapon_UpdateBurst_141004810(ServerWeaponBurst* self)
{
    if (self->m_burstCount > 0 && self->m_burstShot >= 1)
    {
        if (self->m_state != 9)
        {
            if (self->m_burstShot != 0)
            {
                ServerNetworkStateChanged(self);
                self->m_burstShot = 0;
            }
            return false;
        }
        _ReadBarrier();
        if (!self->m_flag197d && !ServerWeaponCanBurst_14101E070(self))
        {
            if (self->m_flag1530 != 1)
            {
                ServerNetworkStateChanged(self);
                self->m_flag1530 = 1;
            }
            if (self->m_flag1531 != 1)
            {
                ServerNetworkStateChanged(self);
                self->m_flag1531 = 1;
            }
            Weapon_ResetBurstTime_141004970(self);
            return false;
        }
        float nextTime = _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(self->m_time11f8), _mm_set_ss(self->m_time11fc)));
        if (g_Globals_14D4EC368->realTime >= nextTime)
        {
            if (self->m_burstShot < self->m_burstCount && !ServerWeaponFireBurstShot_141009AB0(self))
            {
                Weapon_ResetBurstTime_141004970(self);
                return false;
            }
            if (self->m_burstShot >= self->m_burstCount)
                Weapon_ResetBurstTime_141004970(self);
            return true;
        }
        return false;
    }
    if (self->m_burstShot != 0)
    {
        ServerNetworkStateChanged(self);
        self->m_burstShot = 0;
    }
    return false;
}
