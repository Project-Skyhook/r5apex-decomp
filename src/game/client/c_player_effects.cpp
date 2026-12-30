// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include "mathlib/vector.h"

namespace
{
struct HandEffect;
struct Player
{
    byte pad[0x19d8];
    HandEffect* effect;
    byte pad19e0[0x40];
    int effectCount;
    byte pad1a24[0x81c];
    byte* settings;
    byte pad2248[0x824];
    byte pad2a6c[8];
    float valueB;
};

extern "C" void SetControl_1405A8B20(HandEffect*, int, const Vector*);
extern "C" void DevWarning_8ddb70(const char*, ...);
extern "C" u32 g_ScaleOffset_142387E08;
}

// @decomp va=0x140683cf0 symbol=SetHandEffectControl_140683CF0 status=cleaned name=SetHandEffectControl subsys=client_entities
extern "C" DECOMP_NOINLINE void SetHandEffectControl_140683CF0(Player* self, int point, const Vector* value)
{
    if (self->effectCount > 0)
        SetControl_1405A8B20(self->effect, point, value);
    else
        DevWarning_8ddb70("No effect on the player hands to set a value for. With cpoint %i\n", point);
}

// @decomp va=0x140683d60 symbol=GetPlayerRatio_140683D60 status=cleaned name=GetPlayerRatio_140683D60 subsys=client_entities
extern "C" DECOMP_NOINLINE float GetPlayerRatio_140683D60(Player* self)
{
    float scale = *reinterpret_cast<float*>(self->settings + g_ScaleOffset_142387E08);
    if (scale < 0.001f)
        return 0.0f;
    return self->valueB / scale;
}
