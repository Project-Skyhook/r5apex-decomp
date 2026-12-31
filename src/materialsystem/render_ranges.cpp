#include <intrin.h>
// @decomp-remove-flag /fp:fast
// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include "mathlib/vector.h"

extern "C" bool g_Active_14D3F143F;
extern "C" Vector2D g_Current_167208A80;
extern "C" Vector2D g_Previous_167208A40;
extern "C" Vector2D g_Target_167208A90;
extern "C" float g_Scale_14D403978;
extern "C" volatile u32 g_Counter_14D4038AC;

extern "C" bool g_Active_14D403A28;
extern "C" Vector2D g_Current_167208A88;
extern "C" Vector2D g_Previous_167208A48;
extern "C" Vector2D g_Target_167208A98;
extern "C" float g_Scale_14D403A2C;
extern "C" volatile u32 g_Counter_14D403A20;


static FORCEINLINE void SetRange(float low, float high, float scale, bool& active, const Vector2D& current,
    Vector2D& oldRange, Vector2D& target, float& storedScale, volatile u32& counter)
{
    if (high == low)
        active = false;
    else
    {
        oldRange.x = current.x;
        oldRange.y = current.y;
        active = true;
        _ReadWriteBarrier();
    }
    const float value = *static_cast<const volatile float*>(&storedScale);
    const auto previous = _mm_set_ss(value);
    target.x = low;
    target.y = high;
    storedScale = scale;
    if (_mm_comigt_ss(previous, _mm_set_ss(0.0f)))
        counter = 0;
}

// @decomp va=0x14041e3d0 symbol=SetRenderRange_14041E3D0 status=cleaned name=SetRenderRange0 subsys=rendering
extern "C" DECOMP_NOINLINE void SetRenderRange_14041E3D0(float low, float high, float scale)
{
    SetRange(low, high, scale, g_Active_14D3F143F, g_Current_167208A80, g_Previous_167208A40,
        g_Target_167208A90, g_Scale_14D403978, g_Counter_14D4038AC);
}

// @decomp va=0x14041e440 symbol=SetRenderRange_14041E440 status=cleaned name=SetRenderRange1 subsys=rendering
extern "C" DECOMP_NOINLINE void SetRenderRange_14041E440(float low, float high, float scale)
{
    SetRange(low, high, scale, g_Active_14D403A28, g_Current_167208A88, g_Previous_167208A48,
        g_Target_167208A98, g_Scale_14D403A2C, g_Counter_14D403A20);
}
