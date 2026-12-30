#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Renderable
{
    struct Methods
    {
        void* reserved[16];
        bool (*Build)(Renderable*, int, int, int, float);
    }* vtbl;
};
struct Transform { float m[3][4]; };
struct Entity
{
    byte reserved[16];
    Renderable render;
    byte gap[0x1068 - 24];
    Transform* transforms;
    byte reserved2[16];
    int count;
};
}

// @decomp va=0x1405f13f0 symbol=CollectTransforms_1405F13F0 status=cleaned name=CollectTransforms subsys=client_entities
extern "C" DECOMP_NOINLINE bool CollectTransforms_1405F13F0(Entity* self, Transform** out)
{
    if (!self->render.vtbl->Build(&self->render, 0, -1, 0x100, 0.0f))
        return false;
    int count = self->count;
    if (count > 0)
    {
        Transform* current = self->transforms;
        for (int i = 0; i < count; ++i)
            *out++ = current++;
    }
    return true;
}
