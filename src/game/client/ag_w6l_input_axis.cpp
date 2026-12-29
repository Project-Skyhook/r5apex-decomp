// @decomp-flags /fp:precise
// Client controller axis query with clamping and override handling.
#include "tier0/platform.h"

namespace AgW6lInputAxis
{

struct EngAxisVtbl
{
    u8 pad00[0x798];
    bool (*IsOverrideActive)(void*);
    u8 pad7A0[0x1f8];
    bool (*IsMenuBlocking)(void*);
};

struct EngAxis
{
    EngAxisVtbl* vtbl;
};

struct ConVarInt
{
    u8 pad00[0x6c];
    s32 value;
};

struct InputAxisVtbl
{
    u8 pad00[0x70];
    s32 (*GetRawAxis)(void*, s32);
};

struct InputAxis
{
    InputAxisVtbl* vtbl;
};

struct AxisInfo
{
    s32 id;
    u8 pad04[0x20];
};
static_assert(sizeof(AxisInfo) == 0x24, "AxisInfo size");

extern "C"
{
    extern EngAxis* g_pEngAxis_14d415040;
    extern f32 g_AxisOverride_14d47537c[];
    extern ConVarInt* g_pCVAxis_1422c1858;
    extern InputAxis* g_pInputAxis_14d413e30;
    extern AxisInfo g_AxisTable_1417206a0[];
    extern f32 g_DivBig_1415bc290;
    extern f32 g_DivSmall_1415bc0f4;
    void Warning_1408DDB70(const char*, ...);
}

static FORCEINLINE f32 fmin_s(f32 a, f32 b) { return a < b ? a : b; }
static FORCEINLINE f32 fmax_s(f32 a, f32 b) { return a > b ? a : b; }

static FORCEINLINE f32 RawAxisScaled(s32 axis)
{
    s32 id = g_AxisTable_1417206a0[axis].id;
    s32 raw = g_pInputAxis_14d413e30->vtbl->GetRawAxis(g_pInputAxis_14d413e30, id + 2);
    id = g_AxisTable_1417206a0[axis].id;
    return (id == 2 || id == 5)
        ? static_cast<f32>(raw) / g_DivSmall_1415bc0f4
        : static_cast<f32>(raw) / g_DivBig_1415bc290;
}

} // namespace AgW6lInputAxis

using namespace AgW6lInputAxis;

extern "C" {

// @decomp va=0x1407833a0 symbol=GetScaledInputAxis_1407833A0 status=cleaned name=sub_1407833a0 subsys=client_entities
DECOMP_NOINLINE f32 GetScaledInputAxis_1407833A0(s32 axis)
{
    if (axis >= 0 && axis <= 5)
    {
        if (g_pEngAxis_14d415040->vtbl->IsOverrideActive(g_pEngAxis_14d415040))
            return g_AxisOverride_14d47537c[axis];
        if (!g_pEngAxis_14d415040->vtbl->IsMenuBlocking(g_pEngAxis_14d415040) && g_pCVAxis_1422c1858->value)
            return 0.0f;
        return fmax_s(-1.0f, fmin_s(1.0f, RawAxisScaled(axis)));
    }
    Warning_1408DDB70("Invalid axis ID: %d", axis);
    return 0.0f;
}

} // extern "C"
