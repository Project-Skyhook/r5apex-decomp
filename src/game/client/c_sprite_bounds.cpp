// @decomp-flags /fp:precise
#include "mathlib/vector.h"

namespace
{
struct Entity
{
    struct Methods
    {
        void* pad[8];
        const Vector& (*Origin)(Entity*);
    }* methods;
    void* reserved;
    struct Renderable
    {
        struct Methods
        {
            void* pad[11];
            void* (*Model)(Renderable*);
        }* methods;
    } renderable;
    byte pad[0xa38 - 0x18];
    float size;
    float reservedSize;
    bool fixedSize;
};
struct Models
{
    struct Methods
    {
        void* pad[32];
        int (*Width)(Models*, void*);
        int (*Height)(Models*, void*);
    }* methods;
};
extern "C" Models* g_Models_14D413E20;
}

// @decomp va=0x14089b160 symbol=GetSpriteBounds_14089B160 status=cleaned name=GetSpriteBounds subsys=client_entities
extern "C" DECOMP_NOINLINE void GetSpriteBounds_14089B160(Entity* self, Vector& mins, Vector& maxs)
{
    float half = self->size * 0.5f;
    if (!self->fixedSize)
    {
        auto& renderable = self->renderable;
        float w = float(g_Models_14D413E20->methods->Width(g_Models_14D413E20, renderable.methods->Model(&renderable)));
        float h = float(g_Models_14D413E20->methods->Height(g_Models_14D413E20, renderable.methods->Model(&renderable)));
        half *= w > h ? w : h;
    }
    mins.x = -half;
    mins.y = -half;
    mins.z = -half;
    maxs.x = half;
    maxs.y = half;
    maxs.z = half;
    const auto& low = self->methods->Origin(self);
    mins.x += low.x;
    mins.y += low.y;
    mins.z += low.z;
    const auto& high = self->methods->Origin(self);
    maxs.x += high.x;
    maxs.y += high.y;
    maxs.z += high.z;
}
