#include "tier0/platform.h"

namespace
{
struct DebugOverlay
{
    using Forward = void (*)(DebugOverlay*, void*, void*, u32, u32, s32, bool, float);
    struct Methods { void* reserved[5]; Forward ForwardOverlay; }* methods;
};
extern "C" DebugOverlay* g_pDebugOverlay_14d4ecc50;
extern "C" void Debug_DrawTail_140b77d90(void*, float, u32, u32, s32, bool, float);

}

// @decomp va=0x140b78df0 symbol=Debug_ForwardOverlay_140B78DF0 status=cleaned name=Debug_ForwardOverlay subsys=particles
extern "C" DECOMP_NOINLINE void Debug_ForwardOverlay_140B78DF0(
    void* start, void* end, float width, u32 flags, u32 fieldE, s32 fieldF, bool fieldG, float time)
{
    DebugOverlay* overlay = g_pDebugOverlay_14d4ecc50;
    if (overlay)
        overlay->methods->ForwardOverlay(overlay, start, end, flags, fieldE, fieldF, fieldG, time);
    Debug_DrawTail_140b77d90(end, width, flags, fieldE, fieldF, fieldG, time);
}
