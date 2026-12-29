// Source Engine materialsystem: CMatRenderContext::SetClearColor and CMaterialSystem::CreateStructuredBuffer helpers.
#include "tier0/platform.h"
extern "C" float g_ClearColor_1671FC5D0[4];
// @decomp va=0x1403d16f0 symbol=SetClearColor_1403D16F0 status=cleaned name=CMatRenderContext::SetClearColor subsys=rendering
extern "C" DECOMP_NOINLINE void SetClearColor_1403D16F0(void*, u8 r, u8 g, u8 b)
{
    constexpr float scale = 1.f / 255.f;
    g_ClearColor_1671FC5D0[0] = r * scale;
    g_ClearColor_1671FC5D0[1] = g * scale;
    g_ClearColor_1671FC5D0[3] = 1.0f;
    g_ClearColor_1671FC5D0[2] = b * scale;
}

extern "C" unsigned CreateStructuredBuffer_1403F0640(unsigned stride, unsigned count, const void* data, const char* name, u16 flags);
// @decomp va=0x1403c6730 symbol=CreateStructuredBuffer_1403C6730 status=cleaned name=CMaterialSystem::CreateStructuredBuffer subsys=rendering
extern "C" DECOMP_NOINLINE unsigned CreateStructuredBuffer_1403C6730(void*, unsigned stride, unsigned count, const char* name)
{
    return CreateStructuredBuffer_1403F0640(stride, count, nullptr, name, 0x90);
}
