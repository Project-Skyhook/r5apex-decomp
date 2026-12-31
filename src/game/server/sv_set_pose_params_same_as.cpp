// @decomp va=0x140cc8c50 symbol=CBaseAnimating_SetPoseParametersSameAs_140CC8C50 status=cleaned subsys=server_and_world
// @decomp-ltcg
// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <intrin.h>
#include <string.h>

namespace
{
struct CGlobalVarsBase
{
    u8 pad00[0x10];
    float m_flCurTime;  // +0x10
    u8 pad14[0x64];
    u8* m_pEdicts;      // +0x78
};

extern "C" CGlobalVarsBase* gpGlobals_14D4EC368;
extern "C" bool g_bUseFixedTime_169582EEC;
extern "C" float g_flFixedTime_169582EE8;
extern "C" float g_flOverrideTime_14D4ED1E8;
extern "C" void LogError_1408DDB70(const char* fmt, ...);
} // namespace

extern "C" DECOMP_NOINLINE void CBaseAnimating_SetPoseParametersSameAs_140CC8C50(u8* self, u8* other)
{
    if (!other)
    {
        LogError_1408DDB70("CBaseAnimating::SetPoseParametersSameAs(): no entity given.\n");
        return;
    }
    u8* anim = (*reinterpret_cast<u8* (**)(u8*)>(*reinterpret_cast<u8**>(other) + 0x188))(other);
    if (!anim)
    {
        LogError_1408DDB70("CBaseAnimating::SetPoseParametersSameAs(): other entity given is not a base animating.\n");
        return;
    }
    s16 idx = *reinterpret_cast<s16*>(self + 0x58);
    if (idx != -1)
    {
        u16* pFlags = reinterpret_cast<u16*>(gpGlobals_14D4EC368->m_pEdicts + static_cast<s64>(idx) * 2 + 0x40);
        _InterlockedOr16(reinterpret_cast<short*>(pFlags), 0x200);
    }
    memcpy(self + 0xd08, anim + 0xd08, 0x30);
    float t;
    if (g_bUseFixedTime_169582EEC)
        t = g_flFixedTime_169582EE8;
    else
    {
        t = g_flOverrideTime_14D4ED1E8;
        if (t == 0.0f)
            t = gpGlobals_14D4EC368->m_flCurTime;
    }
    *reinterpret_cast<float*>(self + 0xd9c) = t;
}
