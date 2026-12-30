// @decomp-ltcg

#include "mathlib/vmatrix.h"
#include <intrin.h>

namespace ServerStudio
{
struct Header
{
    u8 pad[0xa0];
    int boneCount;
};
struct Studio
{
    void* methods;
    Header* hdr;
};
using Matrix = matrix3x4_t;
struct Entity;
struct Methods
{
    void* reserved[285];
    void (*getBoneTransform)(Entity*, int, Matrix&);
};
struct Entity
{
    Methods* methods;
    u8 pad[0xde - 8];
    short modelIndex;
    byte base[0x230 - 0xe0];
    unsigned flags;
    byte gap[0x400 - 0x234];
    Matrix world;
    byte reserved[0xfd8 - 0x430];
    Studio* studio;
};
struct ModelInfo
{
    virtual void Unused() = 0;
    virtual void* GetModel(int) = 0;
};
extern "C" ModelInfo* g_ModelInfo_14D4EC360;
extern "C" void LoadStudio_140B4F170(Entity*);
extern "C" void MatrixAngles_14042AAA0(const Matrix&, QAngle&);
struct BoneCache
{
    byte pad[14];
    unsigned short offset;
    byte reserved[4];
    short indices[1];

    FORCEINLINE const Matrix* Find(int bone) const
    {
        short index = indices[bone];
        if (index < 0)
            return nullptr;
        return reinterpret_cast<const Matrix*>(reinterpret_cast<const byte*>(this) + offset) + index;
    }
};
extern "C" BoneCache* GetBoneCache_140CC9A30(Entity*, bool, int);
extern "C" void CalcAbsolutePosition_140D00790(Entity*);
}
using namespace ServerStudio;

static FORCEINLINE Header* GetStudioHeader(Entity* entity)
{
    if (!entity->studio)
    {
        int modelIndex = entity->modelIndex;
        if (g_ModelInfo_14D4EC360->GetModel(modelIndex))
            LoadStudio_140B4F170(entity);
    }
    u64 address;
    _addcarry_u64(0, 0, reinterpret_cast<u64>(entity->studio), &address);
    Studio* studio = reinterpret_cast<Studio*>(address);
    if (!studio)
        return nullptr;
    return studio->hdr;
}

// @decomp va=0x140cc7390 size=251 symbol=GetBoneTransform_140CC7390 status=cleaned name=CBaseAnimating::GetBoneTransform subsys=server_and_world
extern "C" DECOMP_NOINLINE void GetBoneTransform_140CC7390(Entity* entity, int bone, Matrix& out)
{
    Header* hdr = GetStudioHeader(entity);
    if (!hdr || bone < 0 || bone >= hdr->boneCount)
        return;
    BoneCache* cache = GetBoneCache_140CC9A30(entity, true, 4);
    const Matrix* transform = cache->Find(bone);
    if (transform)
        out = *transform;
    else
    {
        if (byte(entity->flags >> 11) & 1)
            CalcAbsolutePosition_140D00790(entity);
        out = entity->world;
    }
}

// @decomp va=0x140cc72d0 symbol=GetBonePosition_140CC72D0 size=192 status=cleaned name=CBaseAnimating::GetBonePosition subsys=server_and_world
extern "C" DECOMP_NOINLINE void GetBonePosition_140CC72D0(Entity* entity, int bone, Vector& origin, QAngle& angles)
{
    Header* hdr = GetStudioHeader(entity);
    if (hdr && bone >= 0 && bone < hdr->boneCount)
    {
        Matrix transform;
        entity->methods->getBoneTransform(entity, bone, transform);
        MatrixAngles_14042AAA0(transform, angles);
        origin.x = transform.m_flMatVal[0][3];
        origin.y = transform.m_flMatVal[1][3];
        origin.z = transform.m_flMatVal[2][3];
    }
}
