#include <intrin.h>
#include "tier0/platform.h"

// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast

// ---------------------------------------------------------------------------
// Source Engine client entities: CCvarSlider::vfunc_269 (CvarSlider_ApplyChanges).
// ---------------------------------------------------------------------------

namespace
{
struct ConVarBase
{
    byte data[0x40];
};

struct IConVar
{
    struct Methods
    {
        void* reserved[2];
        void (*SetFloat)(IConVar*, float);
    }* methods;
};

struct ConVar : ConVarBase, IConVar {};

struct CvarSystem
{
    using Find = ConVar* (*)(CvarSystem*, const char*);
    Find* methods;
};

extern "C" CvarSystem* g_Cvars_14D40B348;
extern "C" ConVar g_EmptyCvar_141F0A360;
extern "C" bool g_WarnMissing_1427D7D3F;

struct Slider
{
    struct Methods
    {
        void* reserved[240];
        int (*GetValue)(Slider*);
    }* methods;
    byte pad[0x2f5];
    bool useStoredValue;
    bool updateEnabled;
    byte reserved;
    float current;
    int rawValue;
    int padding;
    float storedValue;
    char cvarName[64];
    bool modified;
};
}

// @decomp va=0x1409230f0 symbol=CvarSlider_ApplyChanges status=cleaned name=CCvarSlider::vfunc_269 subsys=client_entities
extern "C" DECOMP_NOINLINE void CvarSlider_ApplyChanges(Slider* slider)
{
    if (slider->modified || !slider->updateEnabled)
        return;
    const int raw = slider->methods->GetValue(slider);
    slider->rawValue = raw;
    slider->current = slider->useStoredValue ? slider->storedValue
        : _mm_cvtss_f32(_mm_cvtepi32_ps(_mm_cvtsi32_si128(raw))) / 100.0f;

    ConVar* found = g_Cvars_14D40B348
        ? g_Cvars_14D40B348->methods[16](g_Cvars_14D40B348, slider->cvarName)
        : &g_EmptyCvar_141F0A360;
    IConVar* var = found;
    if (!var)
        var = &g_EmptyCvar_141F0A360;
    if (var == static_cast<IConVar*>(&g_EmptyCvar_141F0A360) && (g_Cvars_14D40B348 || g_WarnMissing_1427D7D3F))
        g_WarnMissing_1427D7D3F = false;
    var->methods->SetFloat(var, slider->current);
}
