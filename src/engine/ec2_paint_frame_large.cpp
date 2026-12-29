// Source Engine engine: PaintFrame implementation.
#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct Context
{
    struct Methods
    {
        void* addRef;
        void (*Release)(Context*);
        void* reserved1[6];
        void (*SetTarget)(Context*, void*);
        void* reserved2[17];
        void (*ClearBuffers)(Context*, bool, bool, bool);
        void* reserved3[44];
        void (*SetMode)(Context*, int);
        void* reserved4[37];
        void (*ClearColor)(Context*, float, float, float, float);
        void* reserved5[33];
        void (*Begin)(Context*);
        void (*End)(Context*);
    }* methods;
};
struct MaterialSystem
{
    struct Methods
    {
        void* reserved[126];
        Context* (*GetRenderContext)(MaterialSystem*);
    }* methods;
};
struct Game
{
    struct Methods
    {
        void* reserved[85];
        void (*BeginFrame)(Game*);
        void (*EndFrame)(Game*);
    }* methods;
};
struct Interface
{
    struct Methods
    {
        void* reserved[25];
        void (*Paint)(Interface*, int);
    }* methods;
};
extern "C" MaterialSystem* g_Materials_14D40B378;
extern "C" Game* g_Game_14B37C3C0;
extern "C" Interface g_Overlay_141741310;
extern "C" void Prepare_14024AE00();
extern "C" void BeginPaint_14027AC00();
extern "C" void EndPaint_14027AE80();
}

// @decomp va=0x140285b60 symbol=PaintFrame_140285B60 status=cleaned name=PaintFrame subsys=engine_core
extern "C" DECOMP_NOINLINE void PaintFrame_140285B60()
{
    Prepare_14024AE00();
    Context* ctx = g_Materials_14D40B378->methods->GetRenderContext(g_Materials_14D40B378);
    ctx = reinterpret_cast<Context*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(intptr_t(ctx))));
    ctx->methods->SetMode(ctx, 0);
    ctx->methods->Begin(ctx);
    ctx->methods->SetTarget(ctx, nullptr);
    ctx->methods->ClearColor(ctx, 0, 0, 0, 0);
    ctx->methods->ClearBuffers(ctx, true, true, false);
    if (g_Game_14B37C3C0)
        g_Game_14B37C3C0->methods->BeginFrame(g_Game_14B37C3C0);
    BeginPaint_14027AC00();
    g_Overlay_141741310.methods->Paint(&g_Overlay_141741310, 2);
    g_Overlay_141741310.methods->Paint(&g_Overlay_141741310, 1);
    EndPaint_14027AE80();
    if (g_Game_14B37C3C0)
        g_Game_14B37C3C0->methods->EndFrame(g_Game_14B37C3C0);
    ctx->methods->End(ctx);
    ctx->methods->Release(ctx);
}
