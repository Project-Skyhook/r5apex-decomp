#include "tier0/platform.h"

struct DebugVertex;
extern "C" void DrawOverlay_140207B90(const DebugVertex*, const DebugVertex*, s32, s32, s32, s32, u8, float);
extern "C" void DrawOverlay_140207CE0(const DebugVertex*, s32, s32, s32, s32, s32, u8, float, u8);

// @decomp va=0x140208b20 symbol=ForwardDraw_140208B20 status=cleaned subsys=engine_core
extern "C" DECOMP_NOINLINE void ForwardDraw_140208B20(void*, const DebugVertex* a, const DebugVertex* b,
    s32 c, s32 d, s32 e, u8 flag, float duration)
{
    DrawOverlay_140207B90(a, b, c, d, e, 0xff, flag, duration);
}

// @decomp va=0x140208d50 symbol=ForwardDraw2_140208D50 status=cleaned subsys=engine_core
extern "C" DECOMP_NOINLINE void ForwardDraw2_140208D50(void*, const DebugVertex* a,
    s32 b, s32 c, s32 d, s32 e, u8 flag, float duration, u8 append)
{
    DrawOverlay_140207CE0(a, b, c, d, e, e, flag, duration, append);
}
