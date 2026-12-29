// Source Engine materialsystem: ResolveGaussianBlurShaders implementation.
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct CommandBuffer
{
    void* reserved;
    u8* data;
    u32 writeOffset;
};
using Playback = void (*)(CommandBuffer*);
using Work = void (*)();
using AssetKeyFn = void* (*)(const char*);

extern "C" CommandBuffer* (*g_pfnReserve_14C1DF318)(Playback, u32, u32);
extern "C" void (*g_pfnCommit_14C1DF328)(u32);
extern "C" void IssueQueuedCall_14026AA50(CommandBuffer*);
extern "C" void* FindAlignedAssetKey_14046CD60(const char*);
extern "C" void* FindUnalignedAssetKey_14046CD70(const char*);
extern "C" void* Pak_HashTableLookup(void*);

extern "C" int g_BlurShaderMode_14C1DF3B4;
extern "C" u32 g_ResourceGeneration_14D3FC840;
extern "C" u32 g_BlurCacheIndex_14C1DF450;
extern "C" u32 g_BlurCacheGeneration_14C1DF454;
extern "C" void* g_Blur1_14C1DF3C0;
extern "C" void* g_Blur2_14C1DF3C8;
extern "C" void* g_Blur4_14C1DF3D0;
extern "C" void* g_DepthBlur1_14C1DF3D8;
extern "C" void* g_DepthBlur2_14C1DF3E0;
extern "C" void* g_DepthBlur4_14C1DF3E8;

FORCEINLINE bool IsRenderQueueActive()
{
    const auto slots = reinterpret_cast<const u64*>(__readgsqword(0x58));
    const auto offset = _mm_cvtsi128_si64(_mm_cvtsi64_si128(0x10));
    return *reinterpret_cast<const u32*>(slots[0] + offset) != 0;
}

FORCEINLINE void* FindShader(const char* name)
{
    const auto findKey = (reinterpret_cast<uintptr_t>(name) & 3) ? FindUnalignedAssetKey_14046CD70 : FindAlignedAssetKey_14046CD60;
    void* key = findKey(name);
    if (!key)
        return nullptr;
    return Pak_HashTableLookup(key);
}
}

// @decomp va=0x1403ec530 symbol=ResolveGaussianBlurShaders_1403EC530 status=cleaned name=ResolveGaussianBlurShaders subsys=rendering
extern "C" DECOMP_NOINLINE void ResolveGaussianBlurShaders_1403EC530()
{
    if (IsRenderQueueActive())
    {
        auto* buffer = g_pfnReserve_14C1DF318(IssueQueuedCall_14026AA50, sizeof(Work), sizeof(Work) - 1);
        *reinterpret_cast<Work*>(buffer->data + buffer->writeOffset) = ResolveGaussianBlurShaders_1403EC530;
        return g_pfnCommit_14C1DF328(sizeof(Work));
    }
    const u32 generation = g_ResourceGeneration_14D3FC840;
    g_BlurCacheIndex_14C1DF450 = 0;
    g_BlurCacheGeneration_14C1DF454 = generation;
    if (g_BlurShaderMode_14C1DF3B4 < 2)
    {
        g_Blur1_14C1DF3C0 = FindShader("shader/blur_gaussian_1.rpak");
        g_Blur2_14C1DF3C8 = FindShader("shader/blur_gaussian_2.rpak");
        g_Blur4_14C1DF3D0 = FindShader("shader/blur_gaussian_4.rpak");
        g_DepthBlur1_14C1DF3D8 = FindShader("shader/blur_gaussian_1_depthdependent.rpak");
        g_DepthBlur2_14C1DF3E0 = FindShader("shader/blur_gaussian_2_depthdependent.rpak");
        g_DepthBlur4_14C1DF3E8 = FindShader("shader/blur_gaussian_4_depthdependent.rpak");
        g_BlurShaderMode_14C1DF3B4 = 2;
    }
}

