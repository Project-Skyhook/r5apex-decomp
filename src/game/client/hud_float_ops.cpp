#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client HUD float setters.
// ---------------------------------------------------------------------------

// @decomp va=0x140967c10 symbol=SetFloatField_140967C10 status=cleaned name=SetFloatField_140967C10 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void SetFloatField_140967C10(u8* self, float value)
{
    *reinterpret_cast<float*>(self + 0x1384) = value;
}

// @decomp va=0x14097ee90 symbol=SetFloatField_14097EE90 status=cleaned name=SetFloatField_14097EE90 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void SetFloatField_14097EE90(u8* self, float value)
{
    *reinterpret_cast<float*>(self + 0x160) = value;
}
