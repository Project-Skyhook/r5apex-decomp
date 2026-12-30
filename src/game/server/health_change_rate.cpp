// @decomp-flags /fp:precise
#include "tier0/platform.h"


struct CGlobalVars_Rate
{
    u8 _pad00[0x10];
    float curtime;
};

extern "C" CGlobalVars_Rate* g_pGlobals_14D4EC368;

struct HealthTracker
{
    u8 _pad00[0x48C];
    s32 m_iHealth;     // 0x48C
    u8 _pad490[0x11A4];
    s32 m_prevHealth;    // 0x1634
    float m_healthChangeRate;       // 0x1638
    float m_healthChangeAmount;      // 0x163C
    float m_healthChangeStartTime;  // 0x1640
    float m_lastHealthChangeTime;   // 0x1644
};

// @decomp va=0x140cd7b90 size=211 symbol=UpdateHealthChangeRate_140CD7B90 status=cleaned name=sub_140cd7b90 subsys=server_and_world
extern "C" DECOMP_NOINLINE void UpdateHealthChangeRate_140CD7B90(HealthTracker* self)
{
    s32 prev = self->m_prevHealth;
    s32 cur = self->m_iHealth;
    CGlobalVars_Rate* gpGlobals = g_pGlobals_14D4EC368;
    float delta = static_cast<float>(cur - prev);

    if (prev != 0 && delta != 0.0f)
    {
        if (self->m_healthChangeStartTime == 0.0f)
            self->m_healthChangeStartTime = gpGlobals->curtime - 3.0f;

        self->m_lastHealthChangeTime = gpGlobals->curtime;
        self->m_healthChangeAmount = delta + self->m_healthChangeAmount;
    }

    float startTime = self->m_healthChangeStartTime;
    if (startTime != 0.0f)
    {
        if (delta == 0.0f && (gpGlobals->curtime - self->m_lastHealthChangeTime) > 8.0f)
        {
            self->m_healthChangeAmount = 0.0f;
            self->m_healthChangeStartTime = 0.0f;
            self->m_healthChangeRate = 0.0f;
            return;
        }
        self->m_healthChangeRate = self->m_healthChangeAmount / (gpGlobals->curtime - startTime);
    }

    self->m_prevHealth = cur;
}
