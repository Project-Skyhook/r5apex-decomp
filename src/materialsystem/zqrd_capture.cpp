#include "tier0/platform.h"

namespace
{
struct Texture
{
    struct Methods
    {
        void* slots[43];
        short (*GetHandle)(Texture*, int);
    }* methods;
};
struct MaterialSystem
{
    struct Methods
    {
        void* slots[111];
        Texture* (*FindTexture)(MaterialSystem*, const char*, bool);
    }* methods;
};
struct TextureDesc
{
    u32 width, height, mipLevels, arraySize, format, samples, quality;
    u32 usage, bindFlags, cpuAccess, miscFlags;
};
struct Resource
{
    struct Methods
    {
        void* slots[10];
        void (*GetDesc)(Resource*, TextureDesc*);
    }* methods;
};
struct Entry
{
    byte reserved[16];
    Resource* texture;
    byte pad[64];
};
struct Box
{
    u32 left, top, front, right, bottom, back;
};
struct Device
{
    struct Methods
    {
        void* slots[5];
        int (*CreateTexture2D)(Device*, TextureDesc*, void*, Resource**);
    }* methods;
};
struct Context
{
    struct Methods
    {
        void* slots[46];
        void (*CopySubresourceRegion)(Context*, Resource*, u32, u32, u32, u32, Resource*, u32, Box*);
    }* methods;
};
extern "C" MaterialSystem* g_MaterialSystem_14D40B378;
extern "C" Resource* g_FrameBuffer_1671FC5A0;
extern "C" short g_TextureBase_141322F68;
extern "C" Entry** g_TexturePages_167200588;
extern "C" Device* g_Device_14D3F7F08;
extern "C" Context* g_Context_14D3F7F10;
extern "C" u32 MapSrgbFormat_140410C70(s32, u32);
}

// @decomp va=0x140404470 symbol=CaptureRT_140404470 status=cleaned name=CaptureRT subsys=rendering
extern "C" DECOMP_NOINLINE void* CaptureRT_140404470(u32 x, u32 y, u32 w, u32 h, u8 flag)
{
    Resource* result = nullptr;
    try
    {
        u32 format = 29;
        // Keep the source in its stack slot across calls within the exception region.
        Resource* storage;
        Resource*& ref = storage;
        Resource* src = ref = g_FrameBuffer_1671FC5A0;
        if (flag)
        {
            Texture* tex = g_MaterialSystem_14D40B378->methods->FindTexture(g_MaterialSystem_14D40B378, "_rt_FullFrameFB", true);
            short handle = tex->methods->GetHandle(tex, 0);
            u32 index = handle - g_TextureBase_141322F68;
            u32 page = index >> 7;
            u32 slot = index & 127;
            src = ref = g_TexturePages_167200588[page][slot].texture;
            format = MapSrgbFormat_140410C70(24, 0);
        }
        TextureDesc info;
        src->methods->GetDesc(src, &info);
        TextureDesc desc = {w, h, 1, 1, format, 1, 0, 3, 0, 0x20000, 0};
        g_Device_14D3F7F08->methods->CreateTexture2D(g_Device_14D3F7F08, &desc, nullptr, &result);
        Box box = {x, y, 0, x+w, y+h, 1};
        g_Context_14D3F7F10->methods->CopySubresourceRegion(g_Context_14D3F7F10, result, 0, 0, 0, 0, src, 0, &box);
    }
    catch (...)
    {
    }
    return result;
}

