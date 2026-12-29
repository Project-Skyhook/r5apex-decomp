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

struct ModelView
{
    struct Methods
    {
        byte pad[0x10];
        const Vector* (*GetOrigin)(ModelView*);
        byte pad2[0x58 - 0x18];
        void* (*GetModel)(ModelView*);
    }* methods;
};

struct Entity
{
    byte pad[0x10];
    ModelView view;
    byte pad2[0xa8 - 0x18];
    short modelIndex;
    byte pad3[0xd78 - 0xaa];
    int hitboxRemap[9];
    int remapModelIndex;
    byte pad4[0xf0c - 0xda0];
    float modelScale;
    byte pad5[0x10e0 - 0xf10];
    StudioHeader* header;
};

struct HitboxQuery
{
    int slot;
    int index;
    Vector position;
    bool found;
};

extern "C" void InitStudioHeader_1407CA870(Entity*);
extern "C" bool RefreshRemap_1407C3FB0(Entity**);
extern "C" const Matrix* GetBoneMatrix_1407C3E40(Entity**, int);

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

// @decomp va=0x1407c4890 symbol=ResolveModelHitboxes_1407C4890 status=cleaned subsys=animation
extern "C" DECOMP_NOINLINE bool ResolveModelHitboxes_1407C4890(
    Entity* self, HitboxQuery* queries, int count, bool omitPosition)
{
    const float scale = self->modelScale;
    if (!self->header && self->view.methods->GetModel(&self->view))
        InitStudioHeader_1407CA870(self);
    StudioHeader* header = self->header;
    if (!header)
        return false;
    Entity* entity = self;
    if (self->modelIndex != self->remapModelIndex && !RefreshRemap_1407C3FB0(&entity))
        return false;
    const StudioData* data = header->data;
    const auto* set = reinterpret_cast<const HitboxSet*>(reinterpret_cast<const byte*>(data) + data->hitboxSetOffset);
    const Vector origin = *self->view.methods->GetOrigin(&self->view);
    const ptrdiff_t limit = count;
    if (count > 0)
    {
        constexpr auto positionZOffset = offsetof(HitboxQuery, position) + offsetof(Vector, z);
        byte* fields = reinterpret_cast<byte*>(queries) + positionZOffset;
        ptrdiff_t i = 0;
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
                const Matrix* transform = GetBoneMatrix_1407C3E40(&entity, hitbox->bone);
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
