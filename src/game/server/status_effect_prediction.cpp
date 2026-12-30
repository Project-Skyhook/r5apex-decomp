// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct CBaseEntity
{
    void** vftable;
};

struct StatusEffectArgs
{
    int mode;
    byte reserved[4];
    int effectType;
    float severity;
    float duration;
    float fadeOut;
};

static FORCEINLINE const char* DurationWarningFormat()
{
    const char* format = "Duration of %g must be in (0, 64]";
    return reinterpret_cast<const char*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<s64>(format))));
}

extern "C"
{
    extern int g_NumStatusEffects_14D4EB698;
    void DevWarning_8ddb70(const char* fmt, ...);
    const char* EntGetClassname_140B61E30(void* ent);
    void StatusEffectApply_140DDAFA0(void* player, const StatusEffectArgs* args);
}
}

// @decomp va=0x140c338d0 size=319 symbol=Script_StatusEffect_AddTimed_PredictionFriendly_140C338D0 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void Script_StatusEffect_AddTimed_PredictionFriendly_140C338D0(
    CBaseEntity* ent, s32 effectType, float severity, float duration, float fadeOut)
{
    if (!ent)
    {
        DevWarning_8ddb70("%s passed null ent", "StatusEffect_AddTimed_PredictionFriendly");
        return;
    }
    if (!(*reinterpret_cast<bool (**)(CBaseEntity*)>(reinterpret_cast<u8*>(ent->vftable) + 0x2e8))(ent))
    {
        DevWarning_8ddb70("Script_StatusEffect_AddTimed_PredictionFriendly is only valid for player entities (called on %s)",
            EntGetClassname_140B61E30(ent));
        return;
    }
    if (effectType < 0 || effectType >= g_NumStatusEffects_14D4EB698)
    {
        DevWarning_8ddb70("Effect type #%d is not a valid index. Only values from script enum '%s' are valid.\n",
            effectType, "eStatusEffect");
        return;
    }
    if (severity <= 0.0f || severity > 1.0f)
    {
        DevWarning_8ddb70("Severity of %g must be in (0, 1]", static_cast<double>(severity));
        return;
    }
    if (duration <= 0.0f || duration > 64.0f)
    {
        const double value = static_cast<double>(duration);
        DevWarning_8ddb70(DurationWarningFormat(), value);
        return;
    }
    if (fadeOut <= 0.0f || fadeOut > 64.0f)
    {
        const double value = static_cast<double>(fadeOut);
        DevWarning_8ddb70(DurationWarningFormat(), value);
        return;
    }
    StatusEffectArgs args;
    args.mode = 2;
    args.effectType = effectType;
    args.severity = severity;
    args.duration = duration;
    args.fadeOut = fadeOut;
    StatusEffectApply_140DDAFA0(ent, &args);
}
