// @decomp-remove-flags /fp:fast
// @decomp-flags /fp:precise
// Client entities (< 200 B): strict floating-point easing, clamping, and angle helpers.
#include "tier0/platform.h"
#include <math.h>

namespace AgW1cFp
{

struct GlobalsFp
{
    u8 pad00[0x10];
    float curtime;
};

struct ConVarFloat
{
    u8 pad00[0x68];
    float value;
};

struct LightEntVtbl
{
    u8 pad00[0x3a0];
    void (*ScheduleUpdate)(void* self, float time);
};

struct LightEnt
{
    LightEntVtbl* vtbl;
    u8 pad08[0xa1c];
    float dist;
};

struct GridButtonPanel
{
    u8 pad00[0x334];
    float axis;
    u8 pad338[0x08];
    float deadzone;
};

extern "C"
{
    extern GlobalsFp* g_pGlobals_14171F448;
    extern ConVarFloat* g_pLightConVar_1422C83B8;
    extern bool g_bGridDisabled_167A10873;

    float Angle_ModSource_14042FE50(float angle);
    void Warning_1408DDB70(const char* fmt, ...);
}

} // namespace AgW1cFp

using namespace AgW1cFp;

// @decomp va=0x14088d040 symbol=ComputeClampedOffset_14088D040 status=cleaned name=sub_14088d040 subsys=client_entities
extern "C" DECOMP_NOINLINE float ComputeClampedOffset_14088D040(s32 count, s32 stride, float base)
{
    s32 d = count * stride - 0x10000;
    s32 ad = (d < 0) ? -d : d;
    float v = (0.0f > base) ? (static_cast<float>(ad) + base) : (base - static_cast<float>(ad));
    if (0.0f > v)
        return 0.0f;
    float maxV = static_cast<float>(count);
    return (v > maxV) ? maxV : v;
}

// @decomp va=0x1406b5b30 symbol=EaseInOutCubic_1406B5B30 status=cleaned name=sub_1406b5b30 subsys=client_entities
extern "C" DECOMP_NOINLINE float EaseInOutCubic_1406B5B30(float b, float c, float t, float d)
{
    const float half = 0.5f;
    float tn = t / (d * half);
    if (1.0f > tn)
        return (tn * tn * tn) * (c * half) + b;
    tn -= 2.0f;
    return (tn * tn * tn + 2.0f) * (c * half) + b;
}

// @decomp va=0x1406b5c00 symbol=EaseInOutBack_1406B5C00 status=cleaned name=C_NPC_SentryTurret::vfunc_18 subsys=client_entities
extern "C" DECOMP_NOINLINE float EaseInOutBack_1406B5C00(float b, float c, float t, float d)
{
    const float s = 2.5949095f;
    t /= (d * 0.5f);
    if (1.0f > t)
        return (c * 0.5f) * (t * t * ((s + 1.0f) * t - s)) + b;
    t -= 2.0f;
    return (c * 0.5f) * (t * t * ((s + 1.0f) * t + s) + 2.0f) + b;
}

// @decomp va=0x1408cceb0 symbol=Angle_Normalize_1408CCEB0 status=cleaned name=sub_1408cceb0 subsys=client_entities
extern "C" DECOMP_NOINLINE float Angle_Normalize_1408CCEB0(float angle)
{
    float norm = fmodf(Angle_ModSource_14042FE50(angle), 360.0f);
    if (norm > 180.0f)
        norm += -360.0f;
    else if (norm < -180.0f)
        norm += 360.0f;
    return norm;
}

// @decomp va=0x1406de130 symbol=LightEnt_SetDistance_1406DE130 status=cleaned name=sub_1406de130 subsys=client_entities
extern "C" DECOMP_NOINLINE void LightEnt_SetDistance_1406DE130(LightEnt* self, float dist)
{
    if (1.0f > dist)
        Warning_1408DDB70("Distance on light is too low! minimum distance is 1.0\n");
    self->dist = dist;
    self->vtbl->ScheduleUpdate(self, g_pGlobals_14171F448->curtime + g_pLightConVar_1422C83B8->value);
}

// @decomp va=0x140930860 symbol=GridButtonListPanel_vfunc114_140930860 status=cleaned name=GridButtonListPanel::vfunc_114 subsys=client_entities
extern "C" DECOMP_NOINLINE void GridButtonListPanel_vfunc114_140930860(GridButtonPanel* self, s32 code, s32 value)
{
    if (code != 3 || g_bGridDisabled_167A10873)
        return;
    float norm = ((static_cast<float>(value) - -32768.0f) * 2.0f) / 65535.0f - 1.0f;
    self->axis = norm;
    if (fabsf(norm) < self->deadzone)
        self->axis = 0.0f;
}
