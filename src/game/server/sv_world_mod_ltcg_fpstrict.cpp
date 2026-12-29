// Resolve model hitboxes and optionally compute their world positions.
// @decomp-ltcg
// @decomp-flags /fp:strict
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Vector
{
    float x, y, z;
};

struct Matrix
{
    float rows[3][4];
};

struct Hitbox
{
    int bone;
    int group;
    Vector mins;
    Vector maxs;
    byte tail[0x2c - 0x20];
};

struct HitboxSet
{
    byte pad[8];
    int hitboxOffset;
};

struct StudioData
{
    byte pad[0xb4];
    int hitboxSetOffset;
};

struct StudioHeader
{
    byte pad[8];
    StudioData* data;
};

struct ModelSystem
{
    struct Methods
    {
        void* reserved;
        void* (*GetModel)(ModelSystem*, int);
    }* methods;
};

struct Entity
{
    byte pad[0xde];
    short modelIndex;
    byte pad2[0xb44 - 0xe0];
    float modelScale;
    byte pad3[0xf38 - 0xb48];
    int hitboxRemap[9];
    int remapModelIndex;
    byte pad4[0xfd8 - 0xf60];
    StudioHeader* header;
};

struct BoneContext
{
    Entity* entity;
    void* bones;
};

extern "C" ModelSystem* g_Models_14D4EC360;
extern "C" Vector g_Origin_167215060;
extern "C" void* FetchBones_140CC9A30(Entity*, bool, int);

struct HitboxQuery
{
    int slot;
    int index;
    Vector position;
    bool found;
};

extern "C" void InitStudioHeader_140B4F170(Entity*);
extern "C" bool RefreshRemap_140B47AD0(BoneContext*);
extern "C" const Matrix* GetBoneMatrix_140B47A30(BoneContext*, int);

static DECOMP_NOINLINE void TransformHitboxCenter_140B41FC0(
    const Hitbox* hitbox, const Matrix* matrix, float modelScale, Vector* position)
{
    const float scale = modelScale * 0.5f;
    const float x = (hitbox->mins.x + hitbox->maxs.x) * scale;
    const float y = (hitbox->maxs.y + hitbox->mins.y) * scale;
    const float z = (hitbox->maxs.z + hitbox->mins.z) * scale;
    position->x = y * matrix->rows[0][1] + x * matrix->rows[0][0] + z * matrix->rows[0][2] + matrix->rows[0][3];
    position->y = y * matrix->rows[1][1] + x * matrix->rows[1][0] + z * matrix->rows[1][2] + matrix->rows[1][3];
    position->z = y * matrix->rows[2][1] + x * matrix->rows[2][0] + z * matrix->rows[2][2] + matrix->rows[2][3];
}
}

// @decomp va=0x140b483e0 symbol=ResolveModelHitboxes_140B483E0 status=cleaned subsys=particles
extern "C" DECOMP_NOINLINE bool ResolveModelHitboxes_140B483E0(
    Entity* self, HitboxQuery* queries, int count, bool omitPosition)
{
    self = reinterpret_cast<Entity*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128((u64)self)));
    const float scale = self->modelScale;
    if (!self->header)
    {
        const int modelIndex = self->modelIndex;
        if (g_Models_14D4EC360->methods->GetModel(g_Models_14D4EC360, modelIndex))
            InitStudioHeader_140B4F170(self);
    }
    StudioHeader* header = self->header;
    if (!header || !header->data)
        return false;
    BoneContext entity = {self, FetchBones_140CC9A30(self, true, 5)};
    if (self->modelIndex != self->remapModelIndex && !RefreshRemap_140B47AD0(&entity))
        return false;
    const StudioData* data = header->data;
    const auto* set = reinterpret_cast<const HitboxSet*>(reinterpret_cast<const byte*>(data) + data->hitboxSetOffset);
    const Vector origin = g_Origin_167215060;
    const ptrdiff_t limit = count;
    if (count > 0)
    {
        constexpr auto positionZOffset = offsetof(HitboxQuery, position) + offsetof(Vector, z);
        ptrdiff_t i = 0;
        byte* fields = reinterpret_cast<byte*>(queries) + positionZOffset;
        do
        {
            auto* z = reinterpret_cast<float*>(fields);
            bool* found = reinterpret_cast<bool*>(fields - positionZOffset + offsetof(HitboxQuery, found));
            const int slot = *reinterpret_cast<int*>(fields - positionZOffset + offsetof(HitboxQuery, slot));
            *found = false;
            const int index = self->hitboxRemap[slot];
            *reinterpret_cast<int*>(fields - positionZOffset + offsetof(HitboxQuery, index)) = index;
            if (omitPosition)
                *found = index != -1;
            else if (index != -1)
            {
                const auto* hitbox = reinterpret_cast<const Hitbox*>(reinterpret_cast<const byte*>(set) + set->hitboxOffset) + index;
                const Matrix* transform = GetBoneMatrix_140B47A30(&entity, hitbox->bone);
                if (!transform)
                    return false;
                auto* position = reinterpret_cast<Vector*>(fields - offsetof(Vector, z));
                TransformHitboxCenter_140B41FC0(hitbox, transform, scale, position);
                auto* y = reinterpret_cast<float*>(fields - offsetof(Vector, z) + offsetof(Vector, y));
                float axisPosition = origin.x + position->x;
                const float resultY = origin.y + *y;
                position->x = axisPosition;
                _ReadWriteBarrier();
                axisPosition = origin.z + *z;
                *y = resultY;
                *z = axisPosition;
                _WriteBarrier();
                *found = true;
            }
            ++i;
            fields += sizeof(HitboxQuery);
        } while (i < limit);
    }
    return true;
}
