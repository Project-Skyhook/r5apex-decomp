// @decomp-ltcg
#include "tier0/memalloc.h"
#include <intrin.h>
#include "tier0/pointer_bits.h"

namespace
{
struct Texture
{
    struct Vtbl
    {
        const char* (*GetName)(Texture*);
        void* pad0[10];
        bool (*CanReinitialize)(Texture*);
        void* padding[2];
        void (*Bind)(Texture*, s32);      // +0x70
        void (*Unbind)(Texture*, s32);    // +0x78
        void* pad1;
        void (*Init)(Texture*, int, int, void*);
        void* pad2;
        void (*Precache)(Texture*);       // +0x98
        void* pad3[23];
        u16 (*GetHandle)(Texture*, s32);  // +0x158
    }* vtbl;
};

extern "C" Texture* FindTexture_1403E5990(const char* name);
struct MaterialTree;
extern "C" MaterialTree g_MaterialTree_141986B60;
extern "C" Texture* ConstructTexture_1403D5890(void*);
extern "C" void SetTextureSource_1403D6840(Texture*, const char*);
extern "C" void InsertTex_1403E6A30(MaterialTree*, const char*, Texture**);
}

// @decomp va=0x1403e58c0 symbol=LoadRegisteredRenderTexture_1403E58C0 status=cleaned linkage=internal name=LoadRegisteredRenderTexture subsys=rendering
static DECOMP_NOINLINE Texture* LoadRegisteredRenderTexture_1403E58C0(
    const char* name, int, int, int flags, void* callback)
{
    IMemAlloc* allocator = g_pMemAlloc_14D40B538;
    if (!allocator)
    {
        allocator = CreateGlobalMemAlloc_140462930();
        g_pMemAlloc_14D40B538 = allocator;
    }
    void* memory = allocator->AllocImpl(0x90);
    Texture* texture = memory ? ConstructTexture_1403D5890(memory) : nullptr;
    SetTextureSource_1403D6840(texture, name);
    Texture* result = texture;
    if (_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<intptr_t>(texture))))
    {
        const char* textureName = texture->vtbl->GetName(texture);
        texture->vtbl->Init(texture, 0, flags, callback);
        InsertTex_1403E6A30(&g_MaterialTree_141986B60, textureName, &result);
        return result;
    }
    return texture;
}

extern "C" Texture* g_CurrentTexture_141AB6B20;
extern "C" u16 g_TextureHandle_141AB6B28;
extern "C" const u16 g_InvalidHandle_141322DF8;

// @decomp va=0x1403c95d0 symbol=SetActiveTexture_1403C95D0 status=cleaned name=SetActiveTexture subsys=rendering
extern "C" DECOMP_NOINLINE Texture* SetActiveTexture_1403C95D0(void*, const char* name)
{
    Texture* texture = nullptr;
    if (name && name[0])
    {
        Texture* found = FindTexture_1403E5990(name);
        if (!found)
            found = LoadRegisteredRenderTexture_1403E58C0(name, 0, 0, 0x8000c, nullptr);
        texture = reinterpret_cast<Texture*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<s64>(found))));
        texture->vtbl->Precache(texture);
    }
    Texture* prev = g_CurrentTexture_141AB6B20;
    if (prev != texture)
    {
        if (prev)
            prev->vtbl->Unbind(prev, -1);
        if (texture)
        {
            texture->vtbl->Bind(texture, -1);
            g_TextureHandle_141AB6B28 = texture->vtbl->GetHandle(texture, 0);
            _ReadWriteBarrier();
        }
        else
        {
            g_TextureHandle_141AB6B28 = g_InvalidHandle_141322DF8 + 2;
        }
        g_CurrentTexture_141AB6B20 = texture;
    }
    return texture;
}

// @decomp va=0x1403bffe0 symbol=AcquireRenderTexture_1403BFFE0 status=cleaned name=AcquireRenderTexture subsys=files_and_rpak
extern "C" DECOMP_NOINLINE Texture* AcquireRenderTexture_1403BFFE0(
    void*, const char* name, void*, int, int, int flags)
{
    Texture* texture = name ? FindTexture_1403E5990(name) : nullptr;
    if (!texture)
        texture = LoadRegisteredRenderTexture_1403E58C0(name, 0, 0, flags, nullptr);
    const auto address = _mm_cvtsi64_si128(reinterpret_cast<s64>(texture));
    auto* methods = reinterpret_cast<Texture*>(_mm_cvtsi128_si64(address))->vtbl;
    methods->Precache(texture);
    return texture;
}

// @decomp va=0x1403bed40 symbol=RegisterRenderTexture_1403BED40 status=cleaned name=RegisterRenderTexture subsys=files_and_rpak
extern "C" DECOMP_NOINLINE Texture* RegisterRenderTexture_1403BED40(
    void*, const char* name, void*, int, int flags, void* callback, bool lookup)
{
    if (lookup && name)
    {
        Texture* texture = FindTexture_1403E5990(name);
        if (texture)
        {
            if (texture->vtbl->CanReinitialize(texture))
                texture->vtbl->Init(texture, 0, flags, callback);
            return PointerOps::ThroughCarry(texture);
        }
    }
    return LoadRegisteredRenderTexture_1403E58C0(name, 0, 0, flags, callback);
}
