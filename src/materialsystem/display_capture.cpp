#include "tier0/platform.h"

namespace
{
struct Capture
{
    u32 reserved[2];
    u32 width, height;
};
struct SwapDesc
{
    u32 width, height;
    u32 refresh[2];
    u32 format;
    byte rest[52];
};
struct TextureDesc
{
    u32 width, height, levels, arraySize, format, sampleCount;
    u32 quality, usage, bindFlags, cpuAccess, misc;
};
struct Object
{
    struct Methods
    {
        int (*QueryInterface)(Object*, const void*, Object**);
        void* addRef;
        u32 (*Release)(Object*);
        void* pad[14];
        int (*GetDisplaySurfaceData)(Object*, Object*);
    }* methods;
};
struct Device
{
    struct Methods
    {
        void* pad[5];
        int (*CreateTexture2D)(Device*, const TextureDesc*, void*, Object**);
    }* methods;
};
struct SwapChain
{
    struct Methods
    {
        void* pad[11];
        int (*GetFullscreenState)(SwapChain*, int*, Object**);
        int (*GetDesc)(SwapChain*, SwapDesc*);
        void* reserved[2];
        int (*GetContainingOutput)(SwapChain*, Object**);
    }* methods;
};
extern "C" SwapChain* g_SwapChain_1671FC598;
extern "C" bool g_WindowedCapture_14C1DB0DF;
extern "C" Device* g_Device_14D3F7F08;
extern "C" Object* g_CaptureTexture_14D3FC4B8;
extern "C" const byte g_SurfaceId_1413613C8[16];
extern "C" void* CaptureRT_140404470(u32, u32, u32, u32, u8);
}

// @decomp va=0x1404052e0 symbol=CaptureDisplaySurface status=cleaned subsys=rendering
extern "C" DECOMP_NOINLINE void CaptureDisplaySurface(Capture* self, bool display)
{
    g_WindowedCapture_14C1DB0DF = false;
    if (display)
    {
        int fullscreen = 0;
        g_SwapChain_1671FC598->methods->GetFullscreenState(g_SwapChain_1671FC598, &fullscreen, nullptr);
        if (fullscreen == 1)
        {
            Object* output;
            if (g_SwapChain_1671FC598->methods->GetContainingOutput(g_SwapChain_1671FC598, &output))
                return;
            SwapDesc swap;
            if (g_SwapChain_1671FC598->methods->GetDesc(g_SwapChain_1671FC598, &swap))
                return;
            TextureDesc desc = {};
            desc.bindFlags = 0;
            desc.usage = 3;
            desc.width = swap.width;
            desc.height = swap.height;
            desc.levels = 1;
            desc.arraySize = 1;
            desc.format = swap.format;
            desc.sampleCount = 1;
            desc.quality = 0;
            desc.cpuAccess = 0x30000;
            desc.misc = 0;
            if (g_Device_14D3F7F08->methods->CreateTexture2D(g_Device_14D3F7F08, &desc, nullptr, &g_CaptureTexture_14D3FC4B8))
                return;
            Object* surface;
            if (g_CaptureTexture_14D3FC4B8->methods->QueryInterface(g_CaptureTexture_14D3FC4B8, g_SurfaceId_1413613C8, &surface))
                return;
            output->methods->GetDisplaySurfaceData(output, surface);
            if (output)
            {
                output->methods->Release(output);
                output = nullptr;
            }
            if (surface)
                surface->methods->Release(surface);
        }
        else
            g_WindowedCapture_14C1DB0DF = true;
    }
    else
        g_CaptureTexture_14D3FC4B8 = static_cast<Object*>(CaptureRT_140404470(0, 0, self->width, self->height, 0));
}
