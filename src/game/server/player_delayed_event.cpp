// @decomp-flags /fp:precise
#include "tier0/platform.h"

namespace
{
struct CGlobalVarsBase
{
    u8 pad00[0x10];
    float m_flCurTime;  // +0x10
    u8 pad14[0x28];
    s32 m_nGameState;   // +0x3c
    u8 pad40[0x38];
    u8* m_pEdicts;      // +0x78
};
extern "C" CGlobalVarsBase* gpGlobals_14D4EC368;
extern "C" u8* g_pEngineServer_14D4EC388;
extern "C" void DevWarning_8ddb70(const char* fmt, ...);
extern "C" void SetObserverMode_140DBCB00(u8* self, s32 mode);
extern "C" void StopDeathCam_140DD4540(u8* self, s32 a2, bool a3);
}

// @decomp va=0x140dd76c0 size=195 symbol=Player_TriggerDelayedEvent_140DD76C0 status=cleaned name=Player_TriggerDelayedEvent subsys=server_and_world
extern "C" DECOMP_NOINLINE void Player_TriggerDelayedEvent_140DD76C0(u8* self, float delay, bool enabled, u8 flags)
{
    if (gpGlobals_14D4EC368->m_nGameState == 3)
        return;
    if (delay < 0.0f)
    {
        DevWarning_8ddb70("delay (%.2f) can't be negative.", delay);
        return;
    }
    s16 entIdx = *reinterpret_cast<s16*>(self + 0x58);
    s32 arg = (entIdx != -1) ? entIdx : 0;
    float clamped = (10.0f < delay) ? 10.0f : delay;
    (*reinterpret_cast<void (**)(u8*, s32, float, bool, u8)>(*reinterpret_cast<u8**>(g_pEngineServer_14D4EC388) + 0x1a8))(
        g_pEngineServer_14D4EC388, arg, clamped, enabled, flags);
    if (clamped == 0.0f)
    {
        if (*reinterpret_cast<s32*>(self + 0x6280) == 5)
            SetObserverMode_140DBCB00(self, 6);
        StopDeathCam_140DD4540(self, 0, true);
    }
}
