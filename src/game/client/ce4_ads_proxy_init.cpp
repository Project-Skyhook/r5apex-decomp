#include "tier0/platform.h"
#include <intrin.h>

// ---------------------------------------------------------------------------
// Source Engine client entities: ADSFractionProxy::vfunc_0 (InitializeADSFractionProxy).
// ---------------------------------------------------------------------------

namespace
{
struct KeyValues
{
    void* reserved0;
    const char* text;
    const wchar_t* wideText;
    union
    {
        int integer;
        float number;
    };
    byte reserved1[12];
    s8 type;
};

struct ADSFractionProxy
{
    byte reserved[0x20];
    float startFraction;
    float endFraction;
    bool useWeaponSettings;
    bool invert;
    bool spline;
    float scale;
};

extern "C" bool InitializeFloatProxy_1406E7910(ADSFractionProxy*, void*, KeyValues*);
extern "C" float GetFloat_140474A20(KeyValues*, const char*, float);
extern "C" KeyValues* FindKey_1404744E0(KeyValues*, const char*, bool);
extern "C" int ToInt_1411ADD80(const char*);
extern "C" int WideToInt_1411ADD54(const wchar_t*);

FORCEINLINE int KeyInt(const KeyValues* value, int fallback)
{
    if (value)
    {
        switch (value->type)
        {
        case 1: return ToInt_1411ADD80(value->text);
        case 3: return static_cast<int>(value->number);
        case 5: return WideToInt_1411ADD54(value->wideText);
        case 7: return fallback;
        default: return value->integer;
        }
    }
    return fallback;
}
}

// @decomp va=0x14073c8f0 symbol=InitializeADSFractionProxy_14073C8F0 status=cleaned name=ADSFractionProxy::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE bool InitializeADSFractionProxy_14073C8F0(
    ADSFractionProxy* proxy, void* material, KeyValues* settings)
{
    const bool initialized = InitializeFloatProxy_1406E7910(proxy, material, settings);
    if (!initialized)
        return initialized;

    proxy->startFraction = GetFloat_140474A20(settings, "startFrac", 0.0f);
    proxy->endFraction = GetFloat_140474A20(settings, "endFrac", 1.0f);

    const auto* weapon = FindKey_1404744E0(settings, "use_weapon_settings", false);
    unsigned zero;
    _addcarry_u32(0, 0, 0, &zero);
    proxy->useWeaponSettings = KeyInt(weapon, zero) != 0;
    proxy->invert = KeyInt(FindKey_1404744E0(settings, "invert", false), zero) != 0;
    proxy->spline = KeyInt(FindKey_1404744E0(settings, "spline", false), zero) != 0;
    proxy->scale = GetFloat_140474A20(settings, "scale", 1.0f);
    return true;
}
