// @decomp-remove-flags /fp:fast
// @decomp-flags /fp:precise
// Exact client_entities /fp:precise timestamp helper (wave 6I).
#include "tier0/platform.h"

struct ConVar_8d4_w6ip
{
    u8 pad00[0x68];
    f32 m_val;
};

namespace
{
extern "C" {
    void sub_1411bbd44(s64* out);
    extern ConVar_8d4_w6ip* g_cvar_8d4de0;
}
} // namespace

// @decomp va=0x1408d4de0 size=87 status=cleaned symbol=GetAdjustedTime_8d4de0
extern "C" DECOMP_NOINLINE s64 GetAdjustedTime_8d4de0()
{
    s64 t;
    sub_1411bbd44(&t);
    f32 hrs = g_cvar_8d4de0->m_val;
    if (hrs == 0.0f)
        return static_cast<u32>(t);
    t += static_cast<s64>(hrs * 24.0f * 60.0f * 60.0f);
    return t;
}
