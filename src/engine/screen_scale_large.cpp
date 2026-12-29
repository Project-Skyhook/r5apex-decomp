// @decomp-flags /fp:precise
// Source Engine: CEngineClient screen-space to reference-coordinate scaling conversions.
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct RenderContext
{
    struct Methods
    {
        void* slot0;
        void (*release)(RenderContext*);
        void* reserved[133];
        void (*getDimensions)(RenderContext*, int*, int*);
        int (*getOffset)(RenderContext*);
    }* methods;
};
struct MaterialSystem
{
    struct Methods
    {
        void* slots[126];
        RenderContext* (*getContext)(MaterialSystem*);
    }* methods;
};
}

extern "C" MaterialSystem* g_materialSystem_14D40B378;

static FORCEINLINE RenderContext* GetContext()
{
    u64 address;
    _addcarry_u64(0, reinterpret_cast<u64>(g_materialSystem_14D40B378->methods->getContext(g_materialSystem_14D40B378)), 0, &address);
    return reinterpret_cast<RenderContext*>(address);
}

// @decomp va=0x140201ce0 symbol=EngineClient_ScreenToReference_140201CE0 status=cleaned name=CEngineClient::ScreenToReference subsys=engine_core
extern "C" DECOMP_NOINLINE void EngineClient_ScreenToReference_140201CE0(void*, int x, int y, int* __restrict outX, int* outY)
{
    int width, height;
    auto* context = GetContext();
    context->methods->getDimensions(context, &width, &height);
    context->methods->release(context);
    *outX = _mm_cvtss_si32(_mm_set_ss((1920.0f / width) * x));
    *outY = _mm_cvtss_si32(_mm_set_ss((1080.0f / height) * y));
}

// @decomp va=0x140201d90 symbol=EngineClient_ReferenceToScreen_140201D90 status=cleaned name=CEngineClient::ReferenceToScreen subsys=engine_core
extern "C" DECOMP_NOINLINE void EngineClient_ReferenceToScreen_140201D90(void*, int x, int y, int* __restrict outX, int* outY)
{
    int width, height;
    auto* context = GetContext();
    context->methods->getDimensions(context, &width, &height);
    context->methods->release(context);
    *outX = int((width / 1920.0f) * x);
    auto* viewport = GetContext();
    int offset = viewport->methods->getOffset(viewport);
    viewport->methods->release(viewport);
    *outY = int((height / 1080.0f) * y + offset);
}
