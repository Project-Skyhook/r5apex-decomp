#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct RenderContextVtbl
{
    u8 m_pad00[0x08];
    void (*Release)(void* self);
    u8 m_pad10[0x3D8];
    void (*ReadState)(void* self, void* dst);
};

struct RenderContext
{
    RenderContextVtbl* vtbl;
};

struct MaterialSystemVtbl
{
    u8 m_pad00[0x3F0];
    RenderContext* (*GetRenderContext)(void* self);
};

struct MaterialSystem
{
    MaterialSystemVtbl* vtbl;
};

struct RenderState
{
    u8 m_pad00[0x665C0];
    u8 m_header[8]; // +0x665C0
    u8 m_data[0x120]; // +0x665C8
};

extern "C" MaterialSystem* g_pMaterialSystem_14D40B320;

extern "C" void* Clear_14119FFD0(void*, int, size_t);
}

// @decomp va=0x140633fb0 symbol=ResetRenderState_140633FB0 status=cleaned name=ResetRenderState subsys=client_entities
extern "C" DECOMP_NOINLINE void ResetRenderState_140633FB0(void* self, RenderState* holder)
{
    (void)self;
    Clear_14119FFD0(holder->m_data, 0, 0x120);
    RenderContext* contextInput = g_pMaterialSystem_14D40B320->vtbl->GetRenderContext(g_pMaterialSystem_14D40B320);
    u64 contextBits = _mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(contextInput)));
    RenderContext* context = reinterpret_cast<RenderContext*>(contextBits);
    context->vtbl->ReadState(context, holder->m_header);
    context->vtbl->Release(context);
}
