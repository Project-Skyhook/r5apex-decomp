#include "tier0/platform.h"
#include <intrin.h>

// @decomp va=0x140959930 symbol=Client_ClearNumericField status=cleaned subsys=hud_and_rui
extern "C" DECOMP_NOINLINE s32 Client_ClearNumericField(void*, void*, void*, s32* value)
{
    *value = -1;
    return true;
}

// @decomp va=0x140959980 symbol=Client_SetIntegerField status=cleaned subsys=hud_and_rui
extern "C" DECOMP_NOINLINE s32 Client_SetIntegerField(s32* field, void*, float value)
{
    *field = static_cast<s32>(value);
    return 1;
}

// @decomp va=0x140959990 symbol=Client_GetIntegerField status=cleaned subsys=hud_and_rui
extern "C" DECOMP_NOINLINE float Client_GetIntegerField(const s32* field)
{
    return _mm_cvtss_f32(_mm_cvtepi32_ps(_mm_cvtsi32_si128(*field)));
}
