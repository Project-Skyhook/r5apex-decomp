// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <emmintrin.h>

// --- Merged from rd1_offset_playback.cpp ---
namespace src_u0 {
// Source Engine materialsystem: ExecutePacket implementation.

namespace
{
struct Parameters
{
    float values[15];
};
struct Packet
{
    void (*apply)(void*, Parameters*);
    void* target;
    Parameters parameters;
};
}

// @decomp va=0x1403cbd30 symbol=ExecutePacket_1403CBD30 status=cleaned name=ExecutePacket subsys=rendering
extern "C" DECOMP_NOINLINE u8* ExecutePacket_1403CBD30(u8* input)
{
    auto* packet = reinterpret_cast<Packet*>(input + (-static_cast<u32>(reinterpret_cast<uintptr_t>(input)) & 7));
    alignas(16) Parameters parameters = packet->parameters;
    packet->apply(packet->target, &parameters);
    return reinterpret_cast<u8*>(packet + 1);
}
} // namespace src_u0

// --- Merged from rd1_open_vtf.cpp ---
namespace src_u1 {
// Source Engine materialsystem: TexOpenVtf implementation.

namespace
{
struct Region
{
    int x, y, width, height;
};

struct Interface
{
    void** methods;
};

struct Texture
{
    u8 reserved00[0x14];
    u32 flags;
    u8 reserved18[0xc];
    int format;
    u16 width;
    u8 reserved2A[6];
    u16 actualWidth, actualHeight, actualDepth;
    u16 reserved36;
    u16 frameCount;
    u8 reserved3A[0x1e];
    Interface* regenerator;
};

extern "C" void ComputeTextureSize_1403D7080(Texture*, bool, void*);
extern "C" float MathFunction_1412009E0(float);
extern "C" Interface* CreateTexture_1405A0D00();
extern "C" int g_TextureFormats_141361DA0[];
extern "C" Interface* g_ErrorRegenerator_141986DC8;

FORCEINLINE bool NativeFormat(int format)
{
    switch (format)
    {
    case 22: case 23: case 24: case 25: case 26: case 27: case 29: case 31: case 68:
        return true;
    default:
        return false;
    }
}
}

// @decomp va=0x1403d99f0 symbol=TexOpenVtf_1403D99F0 status=cleaned name=TexOpenVtf subsys=rendering
extern "C" DECOMP_NOINLINE Interface* TexOpenVtf_1403D99F0(Texture* texture, const Region* source, Region* destination)
{
    ComputeTextureSize_1403D7080(texture, false, nullptr);
    const u32 actualWidth = texture->actualWidth;
    int ratio = 1;
    if (actualWidth)
        ratio = texture->width / actualWidth;
    int shift = 0;
    while (ratio > 1)
    {
        ratio >>= 1;
        ++shift;
    }
    if (shift)
    {
        const float scale = 1.0f / static_cast<float>(1 << shift);
        int left = static_cast<int>(static_cast<float>(source->x) * scale);
        destination->x = left;
        int top = static_cast<int>(static_cast<float>(source->y) * scale);
        destination->y = top;
        destination->width = static_cast<int>(MathFunction_1412009E0(static_cast<float>(source->x + source->width) * scale)) - left;
        destination->height = static_cast<int>(MathFunction_1412009E0(static_cast<float>(source->y + source->height) * scale)) - top;
    }
    else
        *destination = *source;

    auto* regenerator = texture->regenerator;
    Interface* image;
    if (regenerator && reinterpret_cast<bool (*)(Interface*)>(regenerator->methods[3])(regenerator))
    {
        regenerator = texture->regenerator;
        image = reinterpret_cast<Interface* (*)(Interface*)>(regenerator->methods[4])(regenerator);
    }
    else
        image = CreateTexture_1405A0D00();

    const int sourceFormat = texture->format;
    int format = g_TextureFormats_141361DA0[sourceFormat];
    if (format != sourceFormat && !NativeFormat(sourceFormat))
    {
        format = 0;
        if (!(texture->flags & 0x3000) && sourceFormat == 5)
            format = 5;
    }
    using Init = void (*)(Interface*, u32, u32, u32, int, u32, u32, int);
    reinterpret_cast<Init>(image->methods[2])(image, texture->actualWidth, texture->actualHeight, texture->actualDepth,
        format, texture->flags, texture->frameCount, -1);
    regenerator = texture->regenerator;
    if (regenerator)
        reinterpret_cast<void (*)(Interface*, Texture*, Interface*, Region*)>(regenerator->methods[1])(
            regenerator, texture, image, destination);
    else
    {
        regenerator = g_ErrorRegenerator_141986DC8;
        reinterpret_cast<void (*)(Interface*, Texture*, Interface*, Region*)>(regenerator->methods[1])(
            regenerator, texture, image, nullptr);
    }
    return image;
}
} // namespace src_u1

// --- Merged from rd1_pending_render.cpp ---
namespace src_u2 {
// Source Engine materialsystem: FinishPendingRenderMapping implementation.

namespace
{
struct InterfaceObject
{
    void** methods;
};
extern "C" bool g_RenderSyncMode_14C1DB0DF;
extern "C" u32 g_PendingRenderJob_14D3FC4C0;
extern "C" InterfaceObject* g_pD3D11Ctx_14d3f7f10;
extern "C" InterfaceObject* g_PendingRenderResource_1671FB930;
extern "C" void* g_PendingRenderStorage_14D3FC4B8;
extern "C" void WaitForJob_14045BF20(u32, u64, u64);
}

// @decomp va=0x140405690 symbol=FinishPendingRenderMapping_140405690 status=cleaned name=FinishPendingRenderMapping subsys=rendering
extern "C" DECOMP_NOINLINE void FinishPendingRenderMapping_140405690()
{
    const u32 job = g_PendingRenderJob_14D3FC4C0;
    if (g_RenderSyncMode_14C1DB0DF)
    {
        if (job)
        {
            WaitForJob_14045BF20(job, 0, ~0ULL);
            g_PendingRenderJob_14D3FC4C0 = 0;
        }
        return;
    }

    if (job)
    {
        WaitForJob_14045BF20(job, 0, ~0ULL);
        g_PendingRenderJob_14D3FC4C0 = 0;
        auto* context = g_pD3D11Ctx_14d3f7f10;
        auto* resource = g_PendingRenderResource_1671FB930;
        reinterpret_cast<void (*)(InterfaceObject*, InterfaceObject*, u32)>(context->methods[0x78 / 8])(context, resource, 0);
        resource = g_PendingRenderResource_1671FB930;
        reinterpret_cast<void (*)(InterfaceObject*)>(resource->methods[0x10 / 8])(resource);
    }
    g_PendingRenderStorage_14D3FC4B8 = nullptr;
}
} // namespace src_u2
