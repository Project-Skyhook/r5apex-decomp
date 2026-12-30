// @decomp-flags /fp:precise
#include "tier0/platform.h"

namespace
{
struct Entity
{
    struct Methods
    {
        void* pad[0x388 / 8];
        int (*Draw)(Entity*, void*, int);
    }* methods;
    void* reserved;
    struct Renderable { byte pad[0x38]; void* model; } renderable;
};
struct Models
{
    struct Methods
    {
        void* pad[12];
        int (*Type)(Models*, void*);
    }* methods;
};
struct Renderer
{
    struct Methods
    {
        void* pad[2];
        void (*SetBlend)(Renderer*, float, int);
    }* methods;
};
struct Blend { float value; int flags; };
extern "C" Models* g_Models_14D413E20;
extern "C" Renderer* g_Renderer_14D412780;
extern "C" void Prepare_140625600(Entity::Renderable*);
extern "C" void Finish_140622D70(Entity*);
}

// @decomp va=0x14061a800 symbol=DrawClientModel_14061A800 status=cleaned name=DrawClientModel subsys=client_entities
extern "C" DECOMP_NOINLINE int DrawClientModel_14061A800(Entity::Renderable* self, void* context, int flags, Blend* blend)
{
    Prepare_140625600(self);
    int result = 0;
    if (!self->model)
        return 0;
    Entity* entity = reinterpret_cast<Entity*>(reinterpret_cast<byte*>(self) - 0x10);
    if (g_Models_14D413E20->methods->Type(g_Models_14D413E20, self->model) == 1)
    {
        float alpha = (flags & 0x2c000000) ? 1.0f : blend->value;
        g_Renderer_14D412780->methods->SetBlend(g_Renderer_14D412780, alpha, blend->flags);
        result = entity->methods->Draw(entity, context, flags);
    }
    Finish_140622D70(entity);
    return result;
}
