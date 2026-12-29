// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: Script_SetBlurAmount.
// ---------------------------------------------------------------------------

namespace
{
struct BlurMode
{
    int active;
    int interpolation;
};

struct ClientGlobals
{
    byte reserved[0x10];
    float time;
};

extern "C" int g_BlurEasing_16859AC30;
extern "C" BlurMode g_BlurMode_16859AC34;
extern "C" float g_BlurDuration_16859AC3C;
extern "C" float g_BlurInitialAmount_16859AC40;
extern "C" float g_BlurTargetChange_16859AC44;
extern "C" float g_BlurAmount_14D4152B8;
extern "C" float g_BlurStart_14D474E04;
extern "C" ClientGlobals* g_ClientGlobals_14171F448;
extern "C" void Script_Error_1408DDB70(const char*, ...);
}

// @decomp va=0x140771c60 symbol=Script_SetBlurAmount_140771C60 status=cleaned name=Script_SetBlurAmount subsys=client_entities
extern "C" DECOMP_NOINLINE void Script_SetBlurAmount_140771C60(float amount, float duration, int easing)
{
    if (0.0f > amount || amount > 1.0f)
    {
        Script_Error_1408DDB70("Blur amount must be between 0 and 1. Value is %f\n", double(amount));
        return;
    }

    const float initialAmount = g_BlurAmount_14D4152B8;
    const ClientGlobals* globals = g_ClientGlobals_14171F448;
    g_BlurInitialAmount_16859AC40 = initialAmount;
    g_BlurDuration_16859AC3C = duration;
    g_BlurMode_16859AC34.active = 1;
    g_BlurMode_16859AC34.interpolation = 0;
    g_BlurEasing_16859AC30 = easing;
    g_BlurTargetChange_16859AC44 = amount - initialAmount;
    g_BlurStart_14D474E04 = globals->time;
}

