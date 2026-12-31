#include "tier0/index_bits.h"
#include "tier0/pointer_bits.h"
#include "tier0/platform.h"

namespace
{
using StageCallback = void (*)(byte);
extern "C" byte g_StageCount_14C03F146;
extern "C" StageCallback g_StageCallbacks_14C03F148[];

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

// @decomp va=0x1402fd2c0 symbol=Draw_HasCompleted_1402FD2C0 status=cleaned name=Draw_HasCompleted subsys=network
extern "C" DECOMP_NOINLINE bool Draw_HasCompleted_1402FD2C0(u16 index, u8 generation)
{
    const byte done = IndexOps::ThroughSimd(g_DrawCompleted_14C03F134[index]);
    _ReadBarrier();
    return s8(generation - done) <= 0;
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

using StageReadyTest = bool (*)(u64);
extern "C" bool Help_14045BAC0(StageReadyTest, u64, u64, u64);
extern "C" void HelpOrSleep_14045A1D0(StageReadyTest, u64, u64, u64, void*, bool);

// @decomp va=0x1402fd9a0 symbol=SyncSlot_Prepare_1402FD9A0 status=cleaned name=sub_1402fd9a0 subsys=network
extern "C" DECOMP_NOINLINE void SyncSlot_Prepare_1402FD9A0(u16 index, u8 generation)
{
    const volatile byte& ready = g_DrawReady_14C03F10D[index];

    if (s8(generation - ready) > 0)
    {
        u64 handle = (u64(index) << 8) | generation;
        if (!Help_14045BAC0(Draw_IsReady_1402FD2E0, handle, ~0ull, 0))
            HelpOrSleep_14045A1D0(Draw_IsReady_1402FD2E0, handle, ~0ull, 0, nullptr, true);
    }
}

// @decomp va=0x1402fe3a0 symbol=Draw_Register_1402FE3A0 status=cleaned name=Draw_Register subsys=network
extern "C" DECOMP_NOINLINE u8 Draw_Register_1402FE3A0(StageCallback callback)
{
    // Each registered callback occupies one bit in the byte-sized stage mask.
    PointerOps::ThroughSimd(g_StageCallbacks_14C03F148)[g_StageCount_14C03F146] = callback;
    return u8(1u << g_StageCount_14C03F146++);
}
