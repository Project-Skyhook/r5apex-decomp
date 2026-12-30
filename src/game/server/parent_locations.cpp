#include "mathlib/vector.h"

namespace
{
struct Entity
{
    byte pad[0x230];
    unsigned flags;
    byte reserved[0x400 - 0x234];
    float matrix[3][4];
};
struct Entry
{
    Entity* entity;
    unsigned serial;
    byte reserved[36];
};
struct Locations
{
    byte pad[0x3c4];
    unsigned parent;
    byte reserved[0x66c4 - 0x3c8];
    Vector start;
    byte gap[4];
    Vector local;
    Vector end;
};

extern "C" Entry g_Entities_14241F1A8[];
extern "C" void UpdateTransform_140D00790(Entity*);

static FORCEINLINE Entity* Resolve(unsigned handle)
{
    if (handle == 0xffffffff)
        return nullptr;
    u16 index = static_cast<u16>(handle);
    unsigned serial = handle >> 16;
    Entry& entry = g_Entities_14241F1A8[index];
    return entry.serial == serial ? entry.entity : nullptr;
}

template<bool translate>
static FORCEINLINE float Transform(const Vector& point, const float* row)
{
    float x = point.x * row[0];
    float y = row[1] * point.y;
    float z = row[2] * point.z;
    return translate ? y + x + z + row[3] : x + y + z;
}

template<bool translate>
static FORCEINLINE Vector* WorldTransform(unsigned handle, Vector* output, const Vector& point)
{
    Entity* parent = Resolve(handle);
    unsigned flags = parent->flags;
    if (byte(flags >> 11) & 1)
        UpdateTransform_140D00790(parent);
    output->x = Transform<translate>(point, parent->matrix[0]);
    output->y = Transform<translate>(point, parent->matrix[1]);
    output->z = Transform<translate>(point, parent->matrix[2]);
    return output;
}
}

// @decomp va=0x140bf1b80 symbol=TransformEnd_140BF1B80 status=cleaned name=TransformEnd subsys=server_and_world
extern "C" DECOMP_NOINLINE Vector* TransformEnd_140BF1B80(Locations* self, Vector* output)
{
    return WorldTransform<true>(self->parent, output, self->end);
}

// @decomp va=0x140bf1cc0 symbol=TransformStart_140BF1CC0 status=cleaned name=TransformStart subsys=server_and_world
extern "C" DECOMP_NOINLINE Vector* TransformStart_140BF1CC0(Locations* self, Vector* output)
{
    return WorldTransform<true>(self->parent, output, self->start);
}

// @decomp va=0x140bf1e00 symbol=RotateLocal_140BF1E00 status=cleaned name=RotateLocal subsys=particles
extern "C" DECOMP_NOINLINE Vector* RotateLocal_140BF1E00(Locations* self, Vector* output)
{
    return WorldTransform<false>(self->parent, output, self->local);
}
