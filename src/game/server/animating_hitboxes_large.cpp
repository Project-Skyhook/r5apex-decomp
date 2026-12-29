// Server animating entity hitbox collection helpers.
#include "tier0/platform.h"

namespace ServerOverlay
{
extern "C" void LoadModel_140B4F170(u8*);
struct ModelInfo
{
    virtual void Unknown() = 0;
    virtual void* GetModel(int) = 0;
};
extern "C" ModelInfo* g_models_14D4EC360;

static FORCEINLINE u8* Header(u8* entity)
{
    if (!*reinterpret_cast<u64*>(entity + 0xfd8))
    {
        int model = *reinterpret_cast<short*>(entity + 0xde);
        if (g_models_14D4EC360->GetModel(model))
            LoadModel_140B4F170(entity);
    }
    u8* header = *reinterpret_cast<u8**>(entity + 0xfd8);
    return header && *reinterpret_cast<void**>(header + 8) ? header : nullptr;
}

struct Matrix { float m[3][4]; };
struct BoneCache
{
    u8 reserved[12];
    u16 count;
    u16 matrixOffset;
    u16 indexOffset;
    u16 reserved2;
};
extern "C" BoneCache* GetCache_140CC9A30(u8*, bool, int);
extern "C" void* Clear_14119FFD0(void*, int, size_t);
extern "C" void Collect_1401D5BF0(void*, u8*, u8*, const Matrix**, void*);

static FORCEINLINE void GetBoneMatrices(u8* entity, u8* header, const Matrix** matrices)
{
    BoneCache* cache = GetCache_140CC9A30(entity, true, 5);
    u8* model = *reinterpret_cast<u8**>(header + 8);
    Clear_14119FFD0(matrices, 0, *reinterpret_cast<int*>(model + 0xa0) * sizeof(Matrix*));
    const Matrix* data = reinterpret_cast<const Matrix*>(reinterpret_cast<u8*>(cache) + cache->matrixOffset);
    const short* indices = reinterpret_cast<const short*>(reinterpret_cast<u8*>(cache + 1) + cache->indexOffset);
    const u16 count = cache->count;
    for (int i = 0; i < count; ++i)
        matrices[indices[i]] = &data[i];
}
}
using namespace ServerOverlay;

// @decomp va=0x140cc9d70 symbol=CollectHitboxes_140CC9D70 status=cleaned name=CollectHitboxes subsys=server_and_world
extern "C" DECOMP_NOINLINE void CollectHitboxes_140CC9D70(u8* entity, void* output)
{
    u8* header = Header(entity);
    u8* model = *reinterpret_cast<u8**>(header + 8);
    u8* hitboxes = model + *reinterpret_cast<int*>(model + 0xb4);
    if (hitboxes && *reinterpret_cast<int*>(hitboxes + 4))
    {
        const Matrix* matrices[256];
        GetBoneMatrices(entity, header, matrices);
        Collect_1401D5BF0(output, header, hitboxes, matrices, *reinterpret_cast<void**>(entity + 0x10));
    }
}

// @decomp va=0x140cca090 symbol=TryCollectHitboxes_140CCA090 status=cleaned name=TryCollectHitboxes subsys=server_and_world
extern "C" DECOMP_NOINLINE bool TryCollectHitboxes_140CCA090(u8* entity, void* output)
{
    u8* header = Header(entity);
    u8* model = *reinterpret_cast<u8**>(header + 8);
    u8* hitboxes = model + *reinterpret_cast<int*>(model + 0xb4);
    if (hitboxes && *reinterpret_cast<int*>(hitboxes + 4))
    {
        const Matrix* matrices[256];
        GetBoneMatrices(entity, header, matrices);
        Collect_1401D5BF0(output, header, hitboxes, matrices, *reinterpret_cast<void**>(entity + 0x10));
        return true;
    }
    return false;
}
