// Source Engine materialsystem: LoadRegisteredRenderTexture implementation.
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Texture
{
    void** methods;
};
struct MaterialTree;
struct Allocator
{
    void** methods;
};
extern "C" MaterialTree g_MaterialTree_141986B60;
extern "C" Allocator* g_pMemAlloc_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc_140462930();
extern "C" Texture* ConstructTexture_1403D5890(void*);
extern "C" void SetTextureSource_1403D6840(Texture*, const char*);
extern "C" void InsertTex_1403E6A30(MaterialTree*, const char*, Texture**);
}

// @decomp va=0x1403e58c0 symbol=LoadRegisteredRenderTexture_1403E58C0 status=cleaned name=LoadRegisteredRenderTexture subsys=rendering
extern "C" DECOMP_NOINLINE Texture* LoadRegisteredRenderTexture_1403E58C0(
    const char* name, void*, int, int flags, void* callback)
{
    Allocator* allocator = g_pMemAlloc_14D40B538;
    if (!allocator)
    {
        allocator = CreateGlobalMemAlloc_140462930();
        g_pMemAlloc_14D40B538 = allocator;
    }
    void* memory = reinterpret_cast<void* (*)(Allocator*, size_t)>(allocator->methods[1])(allocator, 0x90);
    Texture* texture = memory ? ConstructTexture_1403D5890(memory) : nullptr;
    SetTextureSource_1403D6840(texture, name);
    Texture* result = texture;
    if (_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<intptr_t>(texture))))
    {
        const char* textureName = reinterpret_cast<const char* (*)(Texture*)>(texture->methods[0])(texture);
        reinterpret_cast<void (*)(Texture*, int, int, void*)>(texture->methods[0x88 / 8])(texture, 0, flags, callback);
        InsertTex_1403E6A30(&g_MaterialTree_141986B60, textureName, &result);
        return result;
    }
    return texture;
}

