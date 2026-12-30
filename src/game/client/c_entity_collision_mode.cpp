// @decomp-flags /fp:precise
#include "tier0/platform.h"

namespace
{
struct Header { byte pad[0xb0]; int count; };
struct Studio { void* methods; Header* header; };
struct Renderable
{
    struct Methods { void* slots[11]; void* (*GetModel)(Renderable*); }* methods;
};
struct Animating
{
    byte pad[0x10];
    Renderable renderable;
    byte gap[0x10e0 - 0x18];
    Studio* studio;
};
struct Entity
{
    struct Methods { void* slots[34]; Animating* (*GetAnimating)(Entity*); }* methods;
    byte pad[0x48 - 8];
    void* model;
    byte gap[0xa8 - 0x50];
    u16 index;
    byte space[0x480 - 0xaa];
    byte flags;
    byte reserved[3];
    byte solid;
    byte gap2[0x49c - 0x485];
    float radius;
};
struct Models
{
    struct Methods { void* slots[12]; int (*Type)(Models*, void*); }* methods;
};
extern "C" Models* g_Models_14D413E20;
extern "C" bool Special_1405F5580(Entity*);
extern "C" void InitStudio_1407CA870(Animating*);
}

static FORCEINLINE int BaseCollisionMode(Entity* self)
{
    if (!self->index || !self->model || !self->solid || (self->flags & 0x44))
        return 0;
    if (g_Models_14D413E20->methods->Type(g_Models_14D413E20, self->model) != 1 &&
        g_Models_14D413E20->methods->Type(g_Models_14D413E20, self->model) != 3)
        return 0;
    if (self->index == 1 || self->radius != 0.0f)
        return 1;
    Animating* anim = self->methods->GetAnimating(self);
    if (anim)
    {
        if (!anim->studio && anim->renderable.methods->GetModel(&anim->renderable))
            InitStudio_1407CA870(anim);
        if (anim->studio && anim->studio->header->count)
            return 1;
    }
    return 0;
}

// @decomp va=0x14061e240 symbol=GetBaseCollisionMode_14061E240 status=cleaned name=GetBaseCollisionMode subsys=client_entities
extern "C" DECOMP_NOINLINE int GetBaseCollisionMode_14061E240(Entity* self)
{
    return BaseCollisionMode(self);
}

// @decomp va=0x1405edb60 symbol=GetEntityCollisionMode_1405EDB60 status=cleaned name=GetEntityCollisionMode subsys=client_entities
extern "C" DECOMP_NOINLINE int GetEntityCollisionMode_1405EDB60(Entity* self)
{
    if (Special_1405F5580(self))
        return 2;
    return BaseCollisionMode(self);
}
