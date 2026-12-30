#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct DrawState
{
    byte data[0x23580];
    byte generation[13];
    byte ready[13];
    byte reserved[13];
    byte submitted[13];
};
extern "C" DrawState g_DrawState_14C01BB80;
extern "C" byte g_DrawReady_14C03F10D[];
extern "C" byte g_DrawCompleted_14C03F134[];
}

// @decomp va=0x1402fd2a0 symbol=Draw_IsComplete_1402FD2A0 status=cleaned name=Draw_IsComplete subsys=network
extern "C" DECOMP_NOINLINE bool Draw_IsComplete_1402FD2A0(u64 handle)
{
    u16 index = u16(handle >> 8);
    byte done = g_DrawCompleted_14C03F134[index];
    _ReadBarrier();
    return s8(u8(handle) - done) <= 0;
}

// @decomp va=0x1402fd2e0 symbol=Draw_IsReady_1402FD2E0 status=cleaned name=Draw_IsReady subsys=network
extern "C" DECOMP_NOINLINE bool Draw_IsReady_1402FD2E0(u64 handle)
{
    u16 index = u16(handle >> 8);
    byte done = g_DrawReady_14C03F10D[index];
    _ReadBarrier();
    return s8(u8(handle) - done) <= 0;
}

// @decomp va=0x1402fd950 symbol=Draw_Submit_1402FD950 status=cleaned name=Draw_Submit subsys=network
extern "C" DECOMP_NOINLINE u8 Draw_Submit_1402FD950(u16 index)
{
    ++g_DrawState_14C01BB80.submitted[index];
    return g_DrawState_14C01BB80.generation[index];
}
