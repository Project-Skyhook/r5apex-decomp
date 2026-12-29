// Engine core: studio lighting state setters and engine client apply helper.
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Context
{
    struct Methods
    {
        void *pad;
        void (*Release)(Context *);
        void *pad2[26];
        void (*SetLightingState)(Context *, void *);
        void (*ResetLightingState)(Context *);
        void *pad3[105];
        void (*Apply)(Context *, void *, void *);
    } *methods;
};

struct System
{
    struct Methods
    {
        void *pad[126];
        Context *(*GetContext)(System *);
    } *methods;
};
}

extern "C" System *g_StudioSystem_14D40B320;
extern "C" System *g_MaterialSystem_14D40B378;

// @decomp va=0x140457b10 symbol=StudioSetLighting_140457B10 status=cleaned name=CStudioRenderContext::SetLighting subsys=engine_core
extern "C" NOINLINE void StudioSetLighting_140457B10(void *, void *data)
{
    Context *ctx = g_StudioSystem_14D40B320->methods->GetContext(g_StudioSystem_14D40B320);
    ctx = reinterpret_cast<Context *>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(intptr_t(ctx))));
    ctx->methods->SetLightingState(ctx, data);
    ctx->methods->Release(ctx);
}

// @decomp va=0x140457b60 symbol=StudioResetLighting_140457B60 status=cleaned name=StudioResetLighting subsys=engine_core
extern "C" NOINLINE void StudioResetLighting_140457B60(void *)
{
    Context *ctx = g_StudioSystem_14D40B320->methods->GetContext(g_StudioSystem_14D40B320);
    ctx = reinterpret_cast<Context *>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(intptr_t(ctx))));
    ctx->methods->ResetLightingState(ctx);
    ctx->methods->Release(ctx);
}

// @decomp va=0x140201c20 symbol=ClientApply_140201C20 status=cleaned name=CEngineClient::Apply subsys=engine_core
extern "C" NOINLINE void ClientApply_140201C20(void *, void *a, void *b)
{
    Context *ctx = g_MaterialSystem_14D40B378->methods->GetContext(g_MaterialSystem_14D40B378);
    ctx = reinterpret_cast<Context *>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(intptr_t(ctx))));
    ctx->methods->Apply(ctx, a, b);
    ctx->methods->Release(ctx);
}
