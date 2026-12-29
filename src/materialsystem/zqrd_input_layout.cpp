// Rendering: looks up and binds a cached vertex input layout.
#define NOMINMAX
#include "tier0/platform.h"

namespace
{
struct LayoutCache
{
    void* inputElements[256];
    void* inputBytecode[256];
    u8 reserved[0x400];
    s16 first[256];
    s16 next[1024];
    void* shaders[1024];
    void* layouts[1024];
};
struct DeviceContext
{
    void** methods;
};
extern "C" LayoutCache g_LayoutCache_163F0F3D0;
extern "C" u8 g_ShaderLayout_14171A08A;
extern "C" void* g_ActiveShader_14171AE78;
extern "C" int g_NextLayout_163F1537C;
extern "C" void* g_ActiveLayout_14D3FC738;
extern "C" DeviceContext* g_pD3D11Ctx_14d3f7f10;
extern "C" void* CreateInputLayout_1404184D0(ptrdiff_t, void*, void*);
}

// @decomp va=0x140418ae0 symbol=BindCachedInputLayout_140418AE0 status=cleaned name=BindCachedInputLayout subsys=rendering
extern "C" DECOMP_NOINLINE void BindCachedInputLayout_140418AE0(void* shader)
{
    const size_t format = g_ShaderLayout_14171A08A;
    g_ActiveShader_14171AE78 = shader;
    s16* link = &g_LayoutCache_163F0F3D0.first[format];
    s16 index = *link;
    while (index != -1)
    {
        if (g_LayoutCache_163F0F3D0.shaders[index] == shader)
        {
            auto* context = g_pD3D11Ctx_14d3f7f10;
            void* inputLayout = g_LayoutCache_163F0F3D0.layouts[index];
            g_ActiveLayout_14D3FC738 = inputLayout;
            return reinterpret_cast<void (*)(DeviceContext*, void*)>(context->methods[0x88 / 8])(context, inputLayout);
        }
        link = &g_LayoutCache_163F0F3D0.next[index];
        index = *link;
    }

    const s16 slot = *reinterpret_cast<volatile s16*>(&g_NextLayout_163F1537C);
    ++g_NextLayout_163F1537C;
    *link = slot;
    g_LayoutCache_163F0F3D0.shaders[slot] = shader;
    g_LayoutCache_163F0F3D0.next[slot] = -1;
    void* inputLayout = CreateInputLayout_1404184D0(slot, g_LayoutCache_163F0F3D0.inputElements[format],
        g_LayoutCache_163F0F3D0.inputBytecode[format]);
    auto* context = g_pD3D11Ctx_14d3f7f10;
    g_LayoutCache_163F0F3D0.layouts[slot] = inputLayout;
    g_ActiveLayout_14D3FC738 = inputLayout;
    return reinterpret_cast<void (*)(DeviceContext*, void*)>(context->methods[0x88 / 8])(context, inputLayout);
}


