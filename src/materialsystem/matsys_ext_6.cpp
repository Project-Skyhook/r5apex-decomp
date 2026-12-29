// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <intrin.h>

// --- Merged from rd1_load_texture.cpp ---
namespace src_u0 {
// Source Engine materialsystem: LoadRegisteredRenderTexture implementation.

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
} // namespace src_u0

// --- Merged from rd1_lod_limit.cpp ---
namespace src_u1 {
// Source Engine materialsystem: SetRenderLodLimit and SetClampedRenderLod helpers.
namespace
{
struct LodListener
{
    void** methods;
};
extern "C" u32 g_MaxLod_14D403224;
extern "C" u32 g_UserMaxLod_14D403220;
extern "C" LodListener g_LodQuery_141F03730;
extern "C" LodListener* g_LodListeners_167171C50[32];
extern "C" void UpdateLod_1404140F0();
extern "C" void FinishLod_1403B38C0();
}

static FORCEINLINE void RefreshLodListeners()
{
    UpdateLod_1404140F0();
    for (size_t offset = 0; offset < sizeof(g_LodListeners_167171C50); offset += sizeof(LodListener*))
    {
        auto* address = reinterpret_cast<const u8*>(g_LodListeners_167171C50) + offset;
        auto* listener = *reinterpret_cast<LodListener* const*>(address);
        reinterpret_cast<void (*)(LodListener*)>(listener->methods[2])(listener);
    }
    FinishLod_1403B38C0();
}

// @decomp va=0x1404142f0 symbol=SetRenderLodLimit_1404142F0 status=cleaned name=SetRenderLodLimit subsys=rendering
extern "C" DECOMP_NOINLINE void SetRenderLodLimit_1404142F0(u8 value)
{
    if (value != g_MaxLod_14D403224)
    {
        g_MaxLod_14D403224 = value;
        RefreshLodListeners();
    }
}

// @decomp va=0x140414280 symbol=SetClampedRenderLod_140414280 status=cleaned name=SetClampedRenderLod subsys=rendering
extern "C" DECOMP_NOINLINE void SetClampedRenderLod_140414280(u32 value)
{
    if (value != g_UserMaxLod_14D403220)
    {
        u32 limit = reinterpret_cast<u32 (*)(LodListener*)>(g_LodQuery_141F03730.methods[3])(&g_LodQuery_141F03730);
        g_UserMaxLod_14D403220 = limit < value ? limit : value;
        RefreshLodListeners();
    }
}
} // namespace src_u1
