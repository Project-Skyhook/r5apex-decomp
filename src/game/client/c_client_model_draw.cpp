#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Entity
{
    byte reserved[16];
    struct Renderable
    {
        struct Methods
        {
            void* reserved[16];
            int (*Draw)(Renderable*, void*, int, int, float);
        }* methods;
    } renderable;
    byte padding[0x960 - 0x18];
    void* model;
};
}

// @decomp va=0x1405eeb80 symbol=DrawEntity_1405EEB80 status=cleaned name=DrawEntity subsys=client_entities
extern "C" DECOMP_NOINLINE int DrawEntity_1405EEB80(Entity* self)
{
    int flags = self->model ? 0x300 : 0x200;
    auto* renderable = &self->renderable;
    return renderable->methods->Draw(renderable, nullptr, -1, flags, 0.0f);
}
