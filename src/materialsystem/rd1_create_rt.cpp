// Source Engine materialsystem: CreateRT implementation.
#include "tier0/platform.h"

namespace
{
struct Texture
{
    void** methods;
};
struct Allocator
{
    void** methods;
};
struct MaterialTree;

extern "C" Allocator* g_pMemAlloc_14D40B538;
extern "C" MaterialTree g_MaterialTree_141986B60;
extern "C" byte g_ITextureInternalType_142885868[];
extern "C" byte g_CTextureType_142885890[];
extern "C" Texture* FindTex_1403E5990(const char*);
extern "C" Texture* ConstructTexture_1403D5890(void*);
extern "C" Allocator* CreateGlobalMemAlloc();
extern "C" Texture* DynamicCast_14119FA5C(Texture*, int, const void*, const void*, int);
extern "C" void InitRenderTarget_1403D6180(Texture*, const char*, int, int, int, u32, u32, u32, u32);
extern "C" void InsertTex_1403E6A30(MaterialTree*, const char*, Texture**);

FORCEINLINE void ActivateTexture(Texture* texture)
{
    reinterpret_cast<void (*)(Texture*, int, int, int)>(texture->methods[0x88 / 8])(texture, 0, 0, 0);
}

FORCEINLINE const char* TextureName(Texture* texture)
{
    return reinterpret_cast<const char* (*)(Texture*)>(texture->methods[0])(texture);
}
}

// @decomp va=0x1403e6240 symbol=CreateRT_1403E6240 status=cleaned name=CreateRT subsys=rendering
extern "C" DECOMP_NOINLINE Texture* CreateRT_1403E6240(
    const char* name, int width, int height, int sizeMode, u32 format, u32 depth, u32 flags, u32 mip)
{
    if (name)
    {
        Texture* existing = FindTex_1403E5990(name);
        if (existing)
        {
            reinterpret_cast<void (*)(Texture*)>(existing->methods[0x128 / 8])(existing);
            const char* existingName = TextureName(existing);
            InitRenderTarget_1403D6180(DynamicCast_14119FA5C(existing, 0, g_ITextureInternalType_142885868,
                g_CTextureType_142885890, 0), existingName, width, height, sizeMode, format, depth, flags, mip);
            ActivateTexture(existing);
            return existing;
        }
    }
    auto* allocator = g_pMemAlloc_14D40B538;
    if (!allocator)
        g_pMemAlloc_14D40B538 = allocator = CreateGlobalMemAlloc();
    void* memory = reinterpret_cast<void* (*)(Allocator*, size_t)>(allocator->methods[1])(allocator, 0x90);
    Texture* created = memory ? ConstructTexture_1403D5890(memory) : nullptr;
    InitRenderTarget_1403D6180(created, name, width, height, sizeMode, format, depth, flags, mip);
    Texture* registered = created;
    if (!registered)
        return nullptr;
    const char* actualName = TextureName(registered);
    InsertTex_1403E6A30(&g_MaterialTree_141986B60, actualName, &registered);
    Texture* result = registered;
    ActivateTexture(result);
    return result;
}


