// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
// Source Engine game/shared: C_INIT_RemapScalar::ValidateScalarRemap and C_INIT_RemapCPtoScalar::ValidateComponentRemap helpers.

#include "tier0/platform.h"

namespace
{
struct ScalarRemap
{
    u8 pad_00[0x7c];
    u32 outputAttribute;
    u8 pad_80[8];
    f32 minimum;
    f32 maximum;
};

struct ComponentRemap
{
    u8 pad_00[0x7c];
    u32 outputAttribute;
    s32 component;
    u8 pad_84[8];
    f32 minimum;
    f32 maximum;
};

FORCEINLINE f32 ClampNormalized(f32 value)
{
    if (value < 0.0f)
        return 0.0f;
    return 1.0f < value ? 1.0f : value;
}

template <typename Remap>
FORCEINLINE void ClampNormalizedRange(volatile Remap* remap)
{
    constexpr u32 kNormalizedAttributes = 0x10080;
    if ((1u << remap->outputAttribute) & kNormalizedAttributes)
    {
        remap->minimum = ClampNormalized(remap->minimum);
        remap->maximum = ClampNormalized(remap->maximum);
    }
}
}

// @decomp va=0x140ab8d50 symbol=ValidateScalarRemap_140AB8D50 status=cleaned name=C_INIT_RemapScalar::ValidateScalarRemap subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ValidateScalarRemap_140AB8D50(ScalarRemap* remap)
{
    ClampNormalizedRange(remap);
}

// @decomp va=0x140abbb60 symbol=ValidateComponentRemap_140ABBB60 status=cleaned name=C_INIT_RemapCPtoScalar::ValidateComponentRemap subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ValidateComponentRemap_140ABBB60(volatile ComponentRemap* remap)
{
    s32 component = remap->component;
    if (component < 0)
        component = 0;
    else if (component > 2)
        component = 2;
    remap->component = component;
    ClampNormalizedRange(remap);
}
