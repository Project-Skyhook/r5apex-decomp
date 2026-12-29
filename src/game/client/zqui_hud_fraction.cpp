// HUD panels: updates a fraction value with panel index validation.
#include "tier0/platform.h"
#include <xmmintrin.h>
extern "C" void Warning_1408DDB70(const char*, ...);

namespace
{
struct PanelValues
{
    float values[5];
    bool dirty[5];
};

template<int offset>
FORCEINLINE void SetFraction(byte* self, int index, float value)
{
    if (unsigned(index) <= 4)
    {
        auto panels = reinterpret_cast<PanelValues*>(self + offset);
        auto low = _mm_max_ss(_mm_set_ss(value), _mm_setzero_ps());
        panels->values[index] = _mm_cvtss_f32(_mm_min_ss(low, _mm_set_ss(1.0f)));
        panels->dirty[index] = true;
    }
    else
        Warning_1408DDB70("Invalid panel index %d\n", index);
}
}

// @decomp va=0x14096c040 symbol=Hud_SetFraction_14096C040 status=cleaned name=Hud_SetFraction_96C040 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void Hud_SetFraction_14096C040(byte* self, int index, float value)
{
    SetFraction<0x14a4>(self, index, value);
}

// @decomp va=0x14096c0a0 symbol=Hud_SetFraction_14096C0A0 status=cleaned name=Hud_SetFraction_96C0A0 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void Hud_SetFraction_14096C0A0(byte* self, int index, float value)
{
    SetFraction<0x14c0>(self, index, value);
}
