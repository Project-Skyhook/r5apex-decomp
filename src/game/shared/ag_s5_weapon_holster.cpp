// @decomp-flags /fp:fast
// Source Engine: Weapon alt-fire charge step timer and queued cue dispatcher.
#include "tier0/platform.h"

namespace
{
struct GlobalVarsBase
{
    uint8_t pad_0000[0x28];
    float curtime;
};

struct ClientWeaponCharge
{
    uint8_t pad_0000[0x1678];
    float m_chargeEndTime;     // 0x1678
    uint8_t pad_167c[0x76c];
    float m_altChargeRate;     // 0x1de8
    uint8_t pad_1dec[0x4];
    float m_altChargeStep;     // 0x1df0
    uint8_t pad_1df4[0x3];
    uint8_t m_bUseAltCallback; // 0x1df7
    uint8_t pad_1df8[0x248];
    uint8_t m_bHasEffects;     // 0x2040
    uint8_t pad_2041[0xcf];
    const char* m_cueStopB;    // 0x2110
    uint8_t pad_2118[0x10];
    const char* m_cueA;        // 0x2128
    uint8_t pad_2130[0x10];
    const char* m_cueStopA;    // 0x2140
    uint8_t pad_2148[0x8af];
    uint8_t m_bCueA;           // 0x29f7
    uint8_t m_bCueB;           // 0x29f8
    uint8_t m_bCueBMode;       // 0x29f9
    uint8_t pad_29fa[0x2];
    uint32_t m_cueStateA;      // 0x29fc
    uint32_t m_cueStateB;      // 0x2a00
    uint8_t pad_2a04[0x50];
    float m_stepStartTime;     // 0x2a54
    float m_stepNextTime;      // 0x2a58
    uint8_t pad_2a5c[0x8];
    uint8_t m_bStepReset;      // 0x2a64
    uint8_t pad_2a65[0xf04];
    uint8_t m_bStepInit;       // 0x3969
};
} // namespace

extern "C" GlobalVarsBase* gpGlobals_Client_14171F448;
extern "C" uint8_t g_bPredicting_1423312E8;
extern "C" uint8_t g_bFirstTimePredicted_1423312F8;
extern "C" const char g_EmptyString_141324120[];
extern "C" void Weapon_OnAltChargeChanged_140A49D30(ClientWeaponCharge* self);
extern "C" void Weapon_UpdateAltCharge_140A46ED0(ClientWeaponCharge* self);
extern "C" void Weapon_PlaySoundEvent_1408EA320(ClientWeaponCharge* self, uint16_t eventId);
extern "C" void Weapon_DispatchCue_140A4D620(ClientWeaponCharge* self, const char* cueA, const char* cueB);

// @decomp va=0x140a46e00 symbol=Weapon_UpdateAltChargeStep_140A46E00 status=cleaned name=Weapon_UpdateAltChargeStep subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Weapon_UpdateAltChargeStep_140A46E00(
    ClientWeaponCharge* self)
{
    float curtime = gpGlobals_Client_14171F448->curtime;
    if (!self->m_bStepInit)
    {
        float startTime = self->m_chargeEndTime - self->m_altChargeRate;
        self->m_stepNextTime = startTime;
        self->m_stepStartTime = startTime;
        if (self->m_bUseAltCallback)
        {
            self->m_bStepReset = 0;
            Weapon_OnAltChargeChanged_140A49D30(self);
        }
    }

    bool ready = (curtime >= self->m_stepNextTime);
    self->m_bStepInit = 1;
    if (self->m_bUseAltCallback)
        Weapon_UpdateAltCharge_140A46ED0(self);

    if ((!g_bPredicting_1423312E8 || g_bFirstTimePredicted_1423312F8) && ready)
    {
        self->m_stepNextTime += self->m_altChargeStep;
        if (self->m_bUseAltCallback)
            Weapon_OnAltChargeChanged_140A49D30(self);
    }
}

// @decomp va=0x140a4d770 symbol=Weapon_FlushQueuedCues_140A4D770 status=cleaned name=Weapon_FlushQueuedCues subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Weapon_FlushQueuedCues_140A4D770(
    ClientWeaponCharge* self)
{
    if (!self->m_bHasEffects)
        return;

    const char* cueA = g_EmptyString_141324120;
    const char* cueB = g_EmptyString_141324120;
    self->m_cueStateA = 0;
    self->m_cueStateB = 0;

    if (self->m_bCueA)
    {
        Weapon_PlaySoundEvent_1408EA320(self, 0x22cu);
        cueA = self->m_cueA;
        if (!g_bPredicting_1423312E8 || g_bFirstTimePredicted_1423312F8)
            self->m_bCueA = 0;
    }

    if (self->m_bCueB)
    {
        uint16_t eventId = !self->m_bCueBMode ? 0x22fu : 0x229u;
        Weapon_PlaySoundEvent_1408EA320(self, eventId);
        cueB = self->m_bCueBMode ? self->m_cueStopB : self->m_cueStopA;
        if (!g_bPredicting_1423312E8 || g_bFirstTimePredicted_1423312F8)
            self->m_bCueB = 0;
    }

    if (cueA[0] || cueB[0])
        Weapon_DispatchCue_140A4D620(self, cueA, cueB);
}
