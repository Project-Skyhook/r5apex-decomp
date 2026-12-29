// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <cstring>
#include <intrin.h>

// --- Merged from rd1_reset_exposure_large.cpp ---
namespace src_u0 {
// Source Engine materialsystem: ResetExposureBuffers implementation.

namespace
{
struct BufferPair
{
    void* counter;
    void* counterView;
    void* indirect;
    void* indirectViews[3];
};
struct Exposure
{
    unsigned active;
    BufferPair levels[2];
};
struct Box
{
    unsigned left, top, front, right, bottom, back;
};
struct DrawArgs
{
    unsigned indices, instances, first;
    int base;
    unsigned start;
};
struct Context
{
    struct Methods
    {
        void* slots[48];
        void (*UpdateSubresource)(Context*, void*, unsigned, const Box*, const void*, unsigned, unsigned);
    }* methods;
};
extern "C" Context* g_Context_14D3F7F10;
}

// @decomp va=0x1403f11b0 symbol=ResetExposureBuffers_1403F11B0 status=cleaned name=ResetExposureBuffers subsys=rendering
extern "C" DECOMP_NOINLINE void ResetExposureBuffers_1403F11B0(Exposure* state)
{
    for (int i = 0; i < 2; ++i)
    {
        BufferPair& pair = state->levels[i];
        Box box;
        box.left = 0;
        box.right = sizeof(DrawArgs);
        box.top = 0;
        box.bottom = 1;
        box.front = 0;
        box.back = 1;
        DrawArgs args = {};
        args.instances = 1;
        args.first = 1;
        g_Context_14D3F7F10->methods->UpdateSubresource(g_Context_14D3F7F10, pair.indirect, 0, &box, &args, 0, 0);
        box.right = sizeof(unsigned);
        unsigned zero = 0;
        g_Context_14D3F7F10->methods->UpdateSubresource(g_Context_14D3F7F10, pair.counter, 0, &box, &zero, 0, 0);
    }
    state->active = 0;
}
} // namespace src_u0

// --- Merged from rd1_reset_targets.cpp ---
namespace src_u1 {
// Source Engine materialsystem: ResetAndReleaseRenderTargets implementation.

namespace
{
struct CommandBuffer
{
    void* reserved;
    u8* data;
    u32 writeOffset;
};
struct ResetTargetCommand
{
    void (*execute)(u16, u16);
    union
    {
        u64 storage;
        struct
        {
            int target;
            u16 handle;
        } args;
    };
};
struct Texture
{
    void** methods;
};
struct MaterialTree
{
    u8 padding[0xa0];
    Texture* specialTargets[64];
};
extern "C" CommandBuffer* Reserve_1403DE660(void (*)(CommandBuffer*), u32, u32);
extern "C" void Commit_1403DF1B0(u32);
extern "C" void Play_1403E7060(CommandBuffer*);
extern "C" void CopyRTSlot(u16, u16);
extern "C" const int g_ResetTargetIds_14135DF70[5];
extern "C" const int g_ReleaseTargetIds_14135DF90[6];
extern "C" MaterialTree g_MaterialTree_141986B60;
}

// @decomp va=0x1403e4ee0 symbol=ResetAndReleaseRenderTargets_1403E4EE0 status=cleaned name=ResetAndReleaseRenderTargets subsys=rendering
extern "C" DECOMP_NOINLINE void ResetAndReleaseRenderTargets_1403E4EE0()
{
    for (int id : g_ResetTargetIds_14135DF70)
    {
        constexpr u32 bytes = sizeof(ResetTargetCommand);
        CommandBuffer* buffer = Reserve_1403DE660(Play_1403E7060, bytes, bytes - 9);
        auto* command = reinterpret_cast<ResetTargetCommand*>(buffer->data + buffer->writeOffset);
        std::memset(&command->storage, 0, sizeof(command->storage));
        command->execute = CopyRTSlot;
        command->args.target = id;
        command->args.handle = 0;
        Commit_1403DF1B0(bytes);
    }

    for (int id : g_ReleaseTargetIds_14135DF90)
    {
        Texture* texture = g_MaterialTree_141986B60.specialTargets[id];
        if (texture)
        {
            reinterpret_cast<void (*)(Texture*, int)>(texture->methods[0x78 / 8])(texture, -1);
            g_MaterialTree_141986B60.specialTargets[id] = nullptr;
        }
    }
}
} // namespace src_u1

// --- Merged from rd1_set_render_light.cpp ---
namespace src_u2 {
// Source Engine materialsystem: CMatRenderContext::SetRenderLight implementation.

namespace
{
struct LightState
{
    u8 padding[0x5c];
    u32 flags;
    u8 padding2[0x20];
};
struct RenderState
{
    u8 padding[0x12cfa0];
    LightState lights[0x10000];
};
extern "C" u32 g_MaxLightSlot_141cfab80;
extern "C" RenderState g_RenderState_141989BE0;
extern "C" void UpdateLight_1404097f0(LightState*, void*);
}

// @decomp va=0x1403d11f0 symbol=SetRenderLight_1403D11F0 status=cleaned name=CMatRenderContext::SetRenderLight subsys=rendering
extern "C" DECOMP_NOINLINE void SetRenderLight_1403D11F0(void*, u16 index, void* data)
{
    const u64 slot = _mm_cvtsi128_si64(_mm_cvtsi64_si128(static_cast<u64>(index)));
    auto& light = g_RenderState_141989BE0.lights[slot];
    if (index < 32)
        light.flags |= 1;
    _ReadWriteBarrier();

    if (light.flags & 1)
    {
        const u32 needed = static_cast<u32>(index) + 1;
        const u32 oldMax = g_MaxLightSlot_141cfab80;
        g_MaxLightSlot_141cfab80 = oldMax <= needed ? needed : oldMax;
        UpdateLight_1404097f0(&light, data);
    }
}
} // namespace src_u2
