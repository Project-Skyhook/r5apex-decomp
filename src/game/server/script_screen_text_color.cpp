// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include "mathlib/vector.h"

extern "C" void ScriptScreenText_140C61AA0(float, float, const char*, int, int, int);

// @decomp va=0x140c61c70 size=130 symbol=ScriptScreenTextColor_140C61C70 status=cleaned name=sub_140c61c70 subsys=server_and_world
extern "C" DECOMP_NOINLINE void ScriptScreenTextColor_140C61C70(float x, float y, const char* text, const Vector* color)
{
    s32 r = (color->x <= 1.0f) ? static_cast<s32>(color->x * 255.0) : static_cast<s32>(color->x);
    s32 g = (color->y <= 1.0f) ? static_cast<s32>(color->y * 255.0) : static_cast<s32>(color->y);
    s32 b = (color->z <= 1.0f) ? static_cast<s32>(color->z * 255.0) : static_cast<s32>(color->z);
    ScriptScreenText_140C61AA0(x, y, text, r, g, b);
}
