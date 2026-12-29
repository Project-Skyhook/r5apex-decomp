// Source Engine materialsystem: CreateTexRaw implementation.
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Texture
{
    void** methods;
    u16 name;
    u16 reserved;
    int id;
    int state;
    u8 padding[8];
    long refCount;
};
struct Allocator
{
    void** methods;
};
struct ImageFormat
{
    const char* name;
    u8 beforeLayout[4];
    u8 layout;
    u8 afterLayout[3];
};
extern "C" Allocator* g_pMemAlloc_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc_140462930();
extern "C" Texture* ConstructTexture_1403D5890(void*);
extern "C" const char* NormalizeTextureName_1403D5380(const char*, char*);
extern "C" void InitSymbol_14047FE40(u16*, const char*);
extern "C" const ImageFormat g_Formats_141716900[128];
extern "C" void TexAlloc_1403D5A10(Texture*, int, int, int, int, int, int, int);
}

// @decomp va=0x1403d5620 symbol=CreateTexRaw_1403D5620 status=cleaned name=CreateTexRaw subsys=rendering
extern "C" DECOMP_NOINLINE Texture* CreateTexRaw_1403D5620(
    const char* name, int id, int width, int height, int depth, int format, int flags)
{
    Allocator* allocator = g_pMemAlloc_14D40B538;
    if (!allocator)
    {
        allocator = CreateGlobalMemAlloc_140462930();
        g_pMemAlloc_14D40B538 = allocator;
    }
    void* memory = reinterpret_cast<void* (*)(Allocator*, size_t)>(allocator->methods[1])(allocator, 0x90);
    Texture* texture = memory ? ConstructTexture_1403D5890(memory) : nullptr;
    char normalizedName[260];
    InitSymbol_14047FE40(&texture->name, NormalizeTextureName_1403D5380(name, normalizedName));
    flags = (flags & ~0x20) | 0x800;
    const u8 layout = g_Formats_141716900[format + 1].layout;
    if (layout > 1)
        flags |= 0x2000;
    else if (layout == 1)
        flags |= 0x1000;
    TexAlloc_1403D5A10(texture, width, height, depth, 0, format, flags, 1);
    texture->id = id;
    texture->state = 0;
    _InterlockedIncrement(&texture->refCount);
    return texture;
}

