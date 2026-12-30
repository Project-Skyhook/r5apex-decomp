// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct ClientGlobals
{
    uint8_t pad_0000[0x28];
    float curtime; // 0x28
};
struct BurstWeapon
{
    uint8_t pad_0000[0x1308];
    float m_time1308;    // 0x1308
    float m_time130c;    // 0x130c
    uint8_t pad_1310[0x34];
    int32_t m_state1344; // 0x1344
    uint8_t pad_1348[0x2f8];
    uint8_t m_flag1640;  // 0x1640
    uint8_t m_flag1641;  // 0x1641
    uint8_t pad_1642[0x2a];
    int32_t m_count166c; // 0x166c
    int32_t m_cur1670;   // 0x1670
    uint8_t pad_1674[0x399];
    uint8_t m_flag1a0d;  // 0x1a0d
};
extern "C" ClientGlobals* gpGlobals_Client_14171F448;
extern "C" bool CanSpendWeaponAmmo_140A5AC80(void*);
extern "C" void ClientWeapon_AdvanceTiming_140A3FA00(void*);
extern "C" bool WeaponStep_140A45380(void*);
}

// @decomp va=0x140a3f930 size=198 symbol=ClientWeapon_UpdateBurst_140A3F930 status=cleaned name=sub_140a3f930 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool ClientWeapon_UpdateBurst_140A3F930(BurstWeapon* self)
{
    if (self->m_count166c <= 0 || self->m_cur1670 < 1 || self->m_state1344 != 9)
    {
        self->m_cur1670 = 0;
        return false;
    }
    if (!self->m_flag1a0d && !CanSpendWeaponAmmo_140A5AC80(self))
    {
        self->m_flag1640 = 1;
        self->m_flag1641 = 1;
        ClientWeapon_AdvanceTiming_140A3FA00(self);
        return false;
    }
    float endTime = _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(self->m_time1308), _mm_set_ss(self->m_time130c)));
    if (!(gpGlobals_Client_14171F448->curtime >= endTime))
        return false;
    if (self->m_cur1670 < self->m_count166c && !WeaponStep_140A45380(self))
    {
        ClientWeapon_AdvanceTiming_140A3FA00(self);
        return false;
    }
    if (self->m_cur1670 >= self->m_count166c)
        ClientWeapon_AdvanceTiming_140A3FA00(self);
    return true;
}
