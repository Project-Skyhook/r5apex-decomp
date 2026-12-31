// @decomp-flags /fp:precise
#include "game/shared/player_recovery_scale.h"

using namespace PlayerRecovery;
extern "C" GlobalVars* g_pGlobals_14171F448;

// @decomp va=0x140869a80 symbol=Player_GetRecoveryScale_140869A80 status=cleaned name=Player_GetRecoveryScale subsys=client_entities
extern "C" DECOMP_NOINLINE float Player_GetRecoveryScale_140869A80(u8* self)
{
    u8* base = *reinterpret_cast<u8**>(self + 0x2240);
    float elapsed = g_pGlobals_14171F448->time - *reinterpret_cast<float*>(self + 0x30c4);
    float duration = *reinterpret_cast<float*>(base + g_OffTime_1423878d0);
    if (elapsed >= duration)
        return 1.0f;
    float amount = *reinterpret_cast<float*>(self + 0x30c8);
    float minimum = *reinterpret_cast<float*>(base + g_OffMin_142386250);
    if (minimum >= amount)
        return 1.0f;
    float maximum = *reinterpret_cast<float*>(base + g_OffMax_142386698);
    return Scale(base, elapsed, duration, amount, minimum, maximum);
}
