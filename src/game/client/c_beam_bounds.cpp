// @decomp-flags /fp:precise
#include "mathlib/vector.h"
#include <intrin.h>

namespace
{
struct Collision
{
    byte pad[16];
    Vector mins, maxs;
    byte gap[0x44 - 0x28];
    float radius;
};
struct Renderable
{
    struct Methods
    {
        void* pad[4];
        bool (*Visible)(Renderable*);
    }* methods;
};
struct Owner { byte pad[0x100c]; bool hidden; };
struct Model { byte pad[16]; Vector origin; };
struct Entity
{
    struct Methods
    {
        void* pad[0x110 / 8];
        Owner* (*GetOwner)(Entity*);
        void* gap[5];
        bool (*Skip)(Entity*);
    }* methods;
    void* reserved;
    Renderable render;
    byte gap[0xaa - 0x18];
    bool attached;
    byte gapAB[0xe0 - 0xab];
    Model* model;
    byte gapE8[0x108 - 0xe8];
    Vector position;
    byte gap114[0x458 - 0x114];
    Collision collision;
    byte gap4A0[0xa28 - 0x4a0];
    unsigned handles[2];
};
static_assert(offsetof(Entity, handles) == 0xa28, "Beam handle offset");

struct Entry { Entity* entity; unsigned serial; byte pad[20]; };
extern "C" Entry g_Entities_141F33F58[];
extern "C" void GetBeamBounds_1407EBBE0(Entity*, Vector*, Vector*);
extern "C" void SolidChanged_1407F12F0(Collision*);
extern "C" void Bounds_SetMinMax_14061F1A0(u8*, const float*, const float*);

static FORCEINLINE Entity* Resolve(const unsigned& id)
{
    if (id == ~0u)
        return nullptr;
    Entry& entry = g_Entities_141F33F58[id & 0xffff];
    return entry.serial == (id >> 16) ? entry.entity : nullptr;
}
}

// @decomp va=0x1407eba30 symbol=UpdateBeamBounds_1407EBA30 status=cleaned name=UpdateBeamBounds subsys=animation
extern "C" DECOMP_NOINLINE bool UpdateBeamBounds_1407EBA30(Entity* self)
{
    bool changed = false;
    if (self->render.methods->Visible(&self->render))
    {
        if (Resolve(self->handles[0]) || Resolve(self->handles[1]))
        {
            Vector mins, maxs;
            GetBeamBounds_1407EBBE0(self, &mins, &maxs);
            Collision& c = self->collision;
            const float maxZ = maxs.z;
            const float maxY = maxs.y;
            const float minZ = mins.z;
            const float minY = mins.y;
            const float maxX = maxs.x;
            const float minX = mins.x;
            if (minX != c.mins.x || minY != c.mins.y || minZ != c.mins.z ||
                maxX != c.maxs.x || maxY != c.maxs.y || maxZ != c.maxs.z)
            {
                c.mins.x = minX;
                c.mins.y = minY;
                c.mins.z = minZ;
                _ReadWriteBarrier();
                c.maxs.x = maxX;
                c.maxs.y = maxY;
                c.maxs.z = maxZ;
                float z = maxZ - minZ;
                float x = maxX - minX;
                float y = maxY - minY;
                c.radius = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(x * x + y * y + z * z))) * 0.5f;
                SolidChanged_1407F12F0(&c);
            }
            changed = true;
        }
        if (!(self->attached && self->methods->GetOwner(self) && self->methods->GetOwner(self)->hidden) && !self->methods->Skip(self))
            Bounds_SetMinMax_14061F1A0(reinterpret_cast<u8*>(self), &self->position.x, &self->model->origin.x);
    }
    return changed;
}
