// @decomp-ltcg
#include "game/shared/weapon_airburst.h"

using MissileAirBurst::Vector;

static DECOMP_NOINLINE void MissileAirBurst_140A54770(const byte* entity, const Vector& origin, const Vector& direction, int effect, u64 flags)
{
    MissileAirBurst::Dispatch(entity, origin, direction, effect, flags);
}

namespace
{
struct ClientGlobals
{
    uint8_t pad_0000[0x10];
    float curtime;       // 0x10
    uint8_t pad_0014[0x2c];
    int32_t framecount;  // 0x40
};
struct ClientMissile
{
    void** vtbl;
    uint8_t pad_0008[0x1314];
    int32_t m_val131c;   // 0x131c
    uint8_t pad_1320[0xcf1];
    uint8_t m_flag2011;  // 0x2011
    uint8_t pad_2012[0x47e];
    uint8_t m_flag2490;  // 0x2490
    uint8_t pad_2491[0x3b];
    int32_t m_frame24cc; // 0x24cc
};
}

extern "C" ClientGlobals* gpGlobals_Client_14171F448;
extern "C" void FadeEnt_SetTick_1407D7290(void*, float, const char*);
extern "C" void EntUpdate_1406207F0(void*);

// @decomp va=0x1409e5770 size=147 symbol=ClientMissileThink_1409E5770 status=cleaned subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ClientMissileThink_1409E5770(ClientMissile* __restrict self)
{
    int32_t frame = self->m_frame24cc;
    ClientGlobals* globals = gpGlobals_Client_14171F448;
    if (frame <= 0 || globals->framecount < frame)
    {
        FadeEnt_SetTick_1407D7290(self, globals->curtime + 0.016666668f, "LT");
        return;
    }
    if (self->m_flag2490 && self->m_flag2011)
    {
        const Vector* direction = reinterpret_cast<const Vector* (*)(void*)>(self->vtbl[0x48 / 8])(self);
        const Vector* origin = reinterpret_cast<const Vector* (*)(void*)>(self->vtbl[0x40 / 8])(self);
        MissileAirBurst_140A54770(reinterpret_cast<byte*>(self), *origin, *direction, self->m_val131c, 0);
    }
    EntUpdate_1406207F0(self);
}
