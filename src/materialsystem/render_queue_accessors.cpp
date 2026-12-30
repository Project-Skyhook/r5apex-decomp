// @decomp-flags /fp:precise
#include "tier0/platform.h"

#include <intrin.h>

namespace
{
struct RenderCommand
{
    int source;
    int count;
    byte pad08[0x410];
    const char* argument;
};
struct RenderOptions
{
    byte pad[0x68];
    float value;
};
struct RenderQueue
{
    byte pad[0x20];
    void* callbacks[3];
};
}
struct CmdQueue_3cae90;
extern "C" void CmdQueue_Drain_1403CAE90(CmdQueue_3cae90*);
extern "C" CmdQueue_3cae90 g_CommandQueue_1635A6480;
extern "C" void RendCmd_DestroyBuf3CC640_w3j(u8*);
extern "C" void ApplyRenderOption_1403C0D10(void*, const char*);
extern "C" void Flush_1403DF090();
extern "C" byte g_RenderMode_167171C4A;
extern "C" int g_RenderQueueRequest_1635A72BC;
extern "C" int g_RenderQueueState_1635A7508;
extern "C" void* g_RenderQueueContext_1635A7510;
extern "C" RenderQueue g_RenderQueue_1635A7280;
extern "C" int g_QueueMode_14C1DF3A4;
extern "C" void* g_Vtbl_1412c02e8;
extern "C" RenderOptions* g_RenderOptions_141F03318;
extern "C" u32 g_Dirty_141989D64;
extern "C" float g_RenderOption_141989E8C;

// @decomp va=0x1403c2320 size=12 symbol=CMaterialSystem_DestroyCommandBuffer status=cleaned
extern "C" DECOMP_NOINLINE void CMaterialSystem_DestroyCommandBuffer(byte* self)
{
    RendCmd_DestroyBuf3CC640_w3j(self + 0x460);
}

// @decomp va=0x1403c2330 size=12 symbol=CMaterialSystem_DrainCommands status=cleaned
extern "C" DECOMP_NOINLINE void CMaterialSystem_DrainCommands()
{
    CmdQueue_Drain_1403CAE90(&g_CommandQueue_1635A6480);
}

// @decomp va=0x1403ca4b0 size=19 symbol=ApplyRenderCommand status=cleaned
extern "C" DECOMP_NOINLINE void ApplyRenderCommand(void* context, RenderCommand* command)
{
    if (command->count == 2)
        ApplyRenderOption_1403C0D10(context, command->argument);
}

// @decomp va=0x1403df190 size=5 symbol=FlushMaterialCommands status=cleaned
extern "C" DECOMP_NOINLINE void FlushMaterialCommands()
{
    Flush_1403DF090();
}

// @decomp va=0x1403df1a0 size=7 symbol=SetRenderQueueMode status=cleaned
extern "C" DECOMP_NOINLINE void SetRenderQueueMode(byte mode)
{
    g_RenderMode_167171C4A = mode;
}

// @decomp va=0x1403df580 size=11 symbol=RequestRenderQueueUpdate status=cleaned
extern "C" DECOMP_NOINLINE void RequestRenderQueueUpdate()
{
    g_RenderQueueRequest_1635A72BC = 1;
}

// @decomp va=0x1403df590 size=21 symbol=RenderThreadValue16 status=cleaned
extern "C" DECOMP_NOINLINE int RenderThreadValue16()
{
    auto* slots = reinterpret_cast<u64*>(__readgsqword(0x58));
    u64 offset = _mm_cvtsi128_si64(_mm_cvtsi64_si128(16));
    return *reinterpret_cast<int*>(offset + slots[0]);
}

// @decomp va=0x1403df5b0 size=21 symbol=RenderThreadValue20 status=cleaned
extern "C" DECOMP_NOINLINE int RenderThreadValue20()
{
    auto* slots = reinterpret_cast<u64*>(__readgsqword(0x58));
    u64 offset = _mm_cvtsi128_si64(_mm_cvtsi64_si128(20));
    return *reinterpret_cast<int*>(offset + slots[0]);
}

// @decomp va=0x1403df5d0 size=7 symbol=GetRenderQueueState status=cleaned
extern "C" DECOMP_NOINLINE int GetRenderQueueState()
{
    return g_RenderQueueState_1635A7508;
}

// @decomp va=0x1403df5e0 size=8 symbol=SetRenderQueueContext status=cleaned
extern "C" DECOMP_NOINLINE void SetRenderQueueContext(void* context)
{
    g_RenderQueueContext_1635A7510 = context;
}

// @decomp va=0x1403df5f0 size=34 symbol=AddRenderQueueCallback status=cleaned
extern "C" DECOMP_NOINLINE void AddRenderQueueCallback(void* callback)
{
    unsigned slot = 0;
    while (g_RenderQueue_1635A7280.callbacks[slot])
        ++slot;
    g_RenderQueue_1635A7280.callbacks[slot] = callback;
}

// @decomp va=0x1403e0da0 size=7 symbol=CMaterialSystem_PushQueueMode status=cleaned
extern "C" DECOMP_NOINLINE void CMaterialSystem_PushQueueMode()
{
    ++g_QueueMode_14C1DF3A4;
}

// @decomp va=0x1403e0db0 size=19 symbol=CMaterialSystem_PopQueueMode status=cleaned
extern "C" DECOMP_NOINLINE void CMaterialSystem_PopQueueMode()
{
    if (g_QueueMode_14C1DF3A4 > 0)
        --g_QueueMode_14C1DF3A4;
}

// @decomp va=0x140401920 size=11 symbol=SetRenderBaseMethods status=cleaned
extern "C" DECOMP_NOINLINE void SetRenderBaseMethods(void** self)
{
    *self = &g_Vtbl_1412c02e8;
}

// @decomp va=0x140410970 size=28 symbol=RefreshRenderOption status=cleaned
extern "C" DECOMP_NOINLINE void RefreshRenderOption()
{
    float value = g_RenderOptions_141F03318->value;
    g_Dirty_141989D64 |= 4;
    g_RenderOption_141989E8C = value;
}

// @decomp va=0x140414f20 size=11 symbol=CompareRenderAxis0 status=cleaned
extern "C" DECOMP_NOINLINE bool CompareRenderAxis0(const float* a, const float* b)
{
    return b[0] > a[0];
}

// @decomp va=0x140414f30 size=13 symbol=CompareRenderAxis1 status=cleaned
extern "C" DECOMP_NOINLINE bool CompareRenderAxis1(const float* a, const float* b)
{
    return b[1] > a[1];
}
