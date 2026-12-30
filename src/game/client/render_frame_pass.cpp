#include "tier1/convar_ref.h"

using namespace ConsoleVariable;

namespace
{
struct RenderFrame
{
    byte pad[0x1A8];
    int width;
    int height;
    byte pad1B0[0x20];
    unsigned pass;
    byte pad1D4[0x3C];
    void* output;
};
struct Timing { byte pad[0x10]; float time; };
}

extern "C"
{
    void SetupRenderPass_1403F4D10(int, int);
    void BeginRenderPass_1403F5DD0();
    void UpdateGpuStreaming_1403F4DE0();
    void ResolveGaussianBlurShaders_1403EC530();
    void FinishRenderPass_1403FBE80();
    extern void (*g_PrepareFrame_14D4752C0)();
    extern void (*g_PrepareScene_14D415248)();
    extern void (*g_SetFrameTime_14D4753A8)(float);
    extern Timing* g_RenderTiming_14171F448;
    extern void* g_FrameOutput_14D475210;
    extern bool g_FramePending_14D4152BE;
}

// @decomp va=0x140759870 symbol=RenderFrame_SetupPass_140759870 status=cleaned name=RenderFrame::SetupPass subsys=client_entities
extern "C" DECOMP_NOINLINE void RenderFrame_SetupPass_140759870(RenderFrame* self)
{
    ConVarRef stream("gpu_driven_tex_stream");
    if (!self->pass && stream.variable->value)
        SetupRenderPass_1403F4D10(self->width, self->height);

    if (self->pass > 1)
        g_FrameOutput_14D475210 = nullptr;
    else
    {
        g_PrepareFrame_14D4752C0();
        g_PrepareScene_14D415248();
        BeginRenderPass_1403F5DD0();
        if (stream.variable->value)
            UpdateGpuStreaming_1403F4DE0();
        g_SetFrameTime_14D4753A8(g_RenderTiming_14171F448->time);
        g_FrameOutput_14D475210 = self->output;
        ResolveGaussianBlurShaders_1403EC530();
        FinishRenderPass_1403FBE80();
    }
    g_FramePending_14D4152BE = false;
}
