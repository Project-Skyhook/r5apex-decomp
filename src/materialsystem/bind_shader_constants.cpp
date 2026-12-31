#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Shader
{
    u8 padding[0x18];
    const u64* layout;
};
struct ConstantSlot
{
    u32 slot;
    u32 padding;
    void* buffer;
};
struct D3D11Context
{
    void** methods;
};
extern "C" D3D11Context* g_pD3D11Ctx_14d3f7f10;
extern "C" u8 g_ShaderLayout_14171A08A;
extern "C" u64 g_BoundShaderMask_14171AE78;
extern "C" void BindShaderPair_1403B51B0(Shader*, void*, void*);
extern "C" u8 HashLookup64_140416c50(u64, u64*);
extern "C" void SetRenderShaderState_14041AF20(u16);

struct ConstantBufferCount { int value; };
}

// @decomp va=0x1403f0ac0 symbol=BindShaderConstants_1403F0AC0 status=cleaned subsys=rendering
extern "C" DECOMP_NOINLINE void BindShaderConstants_1403F0AC0(Shader* shader, void* unused, void* pixelShader, void*,
    const ConstantSlot* slots, ConstantBufferCount countInput, u16 state)
{
    int count = countInput.value;
    BindShaderPair_1403B51B0(shader, unused, pixelShader);
    const u8 layout = HashLookup64_140416c50(*shader->layout, nullptr);
    if (layout != g_ShaderLayout_14171A08A)
    {
        g_ShaderLayout_14171A08A = layout;
        g_BoundShaderMask_14171AE78 = ~0ULL;
    }
    if (count > 0)
    {
        using SetBuffers = void (*)(D3D11Context*, u32, u32, void* const*);
        const auto* buffers = reinterpret_cast<void* const*>(_mm_cvtsi128_si64(
            _mm_cvtsi64_si128(reinterpret_cast<intptr_t>(&slots->buffer))));
        size_t i = static_cast<unsigned>(count);
        do
        {
            const u32 slot = slots->slot;
            auto* context = g_pD3D11Ctx_14d3f7f10;
            reinterpret_cast<SetBuffers>(context->methods[0x80 / 8])(context, slot, 1, buffers);
            context = g_pD3D11Ctx_14d3f7f10;
            reinterpret_cast<SetBuffers>(context->methods[0x38 / 8])(context, slot, 1, buffers);
            buffers += 2;
            ++slots;
        } while (--i);
    }
    SetRenderShaderState_14041AF20(state);
}
