#include "tier0/platform.h"
#include "tier0/index_bits.h"

namespace
{
struct Frame
{
    byte pad[0x1d4];
    int flags;
    byte pad2[0x30];
    int job;
    int secondary;
};
struct Context;
struct ContextMethods { void* pad; void (*Release)(Context*); };
struct Context { ContextMethods* methods; };
struct ScopedContext
{
    Context* context;
    ~ScopedContext()
    {
        if (context)
            context->methods->Release(context);
    }
};
struct MaterialSystem;
struct MaterialMethods { void* pad[126]; Context* (*GetContext)(MaterialSystem*); };
struct MaterialSystem { MaterialMethods* methods; };
struct Job { u64 state; byte pad[56]; };
extern "C" Job g_Jobs_167EE3E20[];
extern "C" u32 g_Handles_1655B4774[16];
extern "C" u32 g_HandleCount_1655B47B4;
extern "C" u32 g_FrameJobs_14D414738[2];
extern "C" MaterialSystem* g_Materials_14D40B378;
extern "C" u8 g_Thread_14B383390;
extern "C" void WaitForJob_14045BF20(u32, u64, u64);
extern "C" void FinishFrame_1405CC1E0(Frame*, int);
extern "C" void DrawFrame_14075EBE0(Context*, void*, Frame*, int);
}

// @decomp va=0x14075cfa0 symbol=WaitAndDrawFrame_14075CFA0 status=cleaned name=WaitAndDrawFrame subsys=client_entities
extern "C" DECOMP_NOINLINE void WaitAndDrawFrame_14075CFA0(void* view, Frame* frame, int, int mode)
{
    WaitForJob_14045BF20(frame->job, 0, ~0ull);
    if (frame->flags & 0x800)
    {
        for (size_t i = 0; i < 2; ++i)
        {
            u32 job = g_FrameJobs_14D414738[i];
            u32 generation = u32(g_Jobs_167EE3E20[job & 0xfff].state >> 32);
            generation = _mm_cvtsi128_si32(_mm_cvtsi32_si128(generation & 0xffffc000));
            if (generation == (job & 0xffffc000))
                WaitForJob_14045BF20(job, 0, ~0ull);
        }
        FinishFrame_1405CC1E0(frame, 0);
    }
    else
        WaitForJob_14045BF20(frame->secondary, 1ull << g_Thread_14B383390, ~0ull);
    ScopedContext guard = { g_Materials_14D40B378->methods->GetContext(g_Materials_14D40B378) };
    DrawFrame_14075EBE0(guard.context, view, frame, mode);
}

// @decomp va=0x140917640 symbol=HasStaleHandle_140917640 status=cleaned name=HasStaleHandle subsys=client_entities
extern "C" DECOMP_NOINLINE bool HasStaleHandle_140917640()
{
    const u32 count = g_HandleCount_1655B47B4;
    for (u32 i = 0; i < count; ++i)
    {
        const u32 index = IndexOps::ThroughSimd(i);
        const u32 handle = g_Handles_1655B4774[index];
        const u64 state = static_cast<volatile Job&>(g_Jobs_167EE3E20[handle & 0xfff]).state;
        const u32 serial = static_cast<u32>(state >> 32);
        unsigned serialBits, handleBits;
        _addcarry_u32(0, serial & 0xffffc000, 0, &serialBits);
        _addcarry_u32(0, handle & 0xffffc000, 0, &handleBits);
        if (serialBits != handleBits)
            return true;
    }
    return false;
}
