#include <intrin.h>
// @decomp-ltcg
// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <cfloat>
#include <cmath>
#include <xmmintrin.h>

namespace ModelBounds
{
struct Point { float x, y, z; };
struct Bone { float row[3][4]; };
struct Box { int bone, group; Point low, high; byte tail[12]; };
struct HitboxSet { int name, count, offset; };
struct Header { byte pad[0xb4]; int setOffset; };
struct Studio { byte pad[8]; Header* header; };
struct BoneCache
{
    byte pad[0xe];
    unsigned short bonesOffset;
    byte rest[4];
    short mapping[];
};
struct Entity
{
    byte head[0xde];
    short model;
    byte beforeScale[0xb44 - 0xe0];
    float scale;
    byte beforeStudio[0xfd8 - 0xb48];
    Studio* studio;
};
struct Models { void** methods; };

extern "C" Models* modelInfo_14D4EC360;
extern "C" void LoadStudio_140B4F170(Entity*);
extern "C" BoneCache* GetBoneCache_140CC9A30(Entity*, bool, int);

static FORCEINLINE float Minimum(float x, float y)
{
    return _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(x), _mm_set_ss(y)));
}

static FORCEINLINE float Maximum(float x, float y)
{
    return _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(x), _mm_set_ss(y)));
}

static FORCEINLINE float TransformCenter(const float (&row)[4], const Point& center)
{
    return row[0] * center.x + row[1] * center.y + row[2] * center.z + row[3];
}

static FORCEINLINE float TransformExtent(const float (&row)[4], const Point& extent)
{
    return static_cast<float>(fabs(static_cast<double>(row[0] * extent.x))) + static_cast<float>(fabs(static_cast<double>(row[1] * extent.y))) + static_cast<float>(fabs(static_cast<double>(row[2] * extent.z)));
}

static DECOMP_NOINLINE void TransformBounds_14042F4C0(const Bone* bone, const Point* low,
                                                    const Point* high, Point* mins, Point* maxs)
{
    const Point center{(high->x + low->x) * 0.5f, (high->y + low->y) * 0.5f,
                       (high->z + low->z) * 0.5f};
    const Point extent{high->x - center.x, high->y - center.y, high->z - center.z};
    const Point transformed{TransformCenter(bone->row[0], center),
                            TransformCenter(bone->row[1], center),
                            TransformCenter(bone->row[2], center)};
    const Point radius{TransformExtent(bone->row[0], extent), TransformExtent(bone->row[1], extent),
                       TransformExtent(bone->row[2], extent)};
    *mins = {transformed.x - radius.x, transformed.y - radius.y, transformed.z - radius.z};
    *maxs = {transformed.x + radius.x, transformed.y + radius.y, transformed.z + radius.z};
}
}

// @decomp va=0x140ccaeb0 symbol=ComputeModelBounds_140CCAEB0 status=cleaned subsys=server_and_world
extern "C" bool ComputeModelBounds_140CCAEB0(ModelBounds::Entity* entity,
                                              ModelBounds::Point* mins, ModelBounds::Point* maxs)
{
    using namespace ModelBounds;
    if (!entity->studio)
    {
        const int model = entity->model;
        Models* models = modelInfo_14D4EC360;
        if (reinterpret_cast<void*(*)(Models*, int)>(models->methods[1])(models, model))
            LoadStudio_140B4F170(entity);
    }
    const Studio* studio = entity->studio;
    if (!studio || !studio->header)
        return false;
    const auto* header = reinterpret_cast<const byte*>(studio->header);
    auto* set = reinterpret_cast<const HitboxSet*>(header + studio->header->setOffset);
    if (!set || set->count == 0)
        return false;
    BoneCache* cache = GetBoneCache_140CC9A30(entity, true, 5);
    volatile Point& minimum = *mins;
    volatile Point& maximum = *maxs;
    minimum.x = FLT_MAX;
    minimum.y = FLT_MAX;
    minimum.z = FLT_MAX;
    maximum.x = -FLT_MAX;
    maximum.y = -FLT_MAX;
    maximum.z = -FLT_MAX;
    for (int i = 0; i < set->count; ++i)
    {
        const auto* boxes = reinterpret_cast<const Box*>(reinterpret_cast<const byte*>(set) + set->offset);
        const Box& box = boxes[i];
        const short index = cache->mapping[box.bone];
        if (index < 0)
            continue;
        const auto* bones = reinterpret_cast<const Bone*>(reinterpret_cast<const byte*>(cache) + cache->bonesOffset);
        const Bone* bone = &bones[index];
        if (!bone)
            continue;
        const float scale = entity->scale;
        struct Scratch { Point high, low, min; float pad; Point max; } scratch;
        scratch.high.x = scale * box.high.x;
        scratch.high.y = scale * box.high.y;
        scratch.high.z = scale * box.high.z;
        scratch.low.y = scale * box.low.y;
        scratch.low.x = scale * box.low.x;
        scratch.low.z = scale * box.low.z;
        TransformBounds_14042F4C0(bone, &scratch.low, &scratch.high, &scratch.min, &scratch.max);
        const float x = Minimum(mins->x, scratch.min.x);
        const float z = mins->z < scratch.min.z ? mins->z : scratch.min.z;
        mins->x = x;
        const float y = Minimum(mins->y, scratch.min.y);
        mins->y = y;
        mins->z = z;
        maxs->x = Maximum(maxs->x, scratch.max.x);
        maxs->y = Maximum(maxs->y, scratch.max.y);
        maxs->z = Maximum(maxs->z, scratch.max.z);
    }
    return true;
}
