#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: CTraceFilterGlow::vfunc_1 (ShouldHitGlow).
// ---------------------------------------------------------------------------

namespace GlowTrace
{
struct Collideable
{
    struct VTable
    {
        void *pad[18];
        int (*GetSolid)(Collideable*);
    } *vt;
};

struct Entity
{
    struct VTable
    {
        void *pad[2];
        Collideable *(*GetCollideable)(Entity*);
    } *vt;
};

struct Filter
{
    byte pad[16];
    Entity *skip[2];
    int group;
};

extern "C" bool TraceFilter_1408ADFF0(Entity*, Entity*, Entity*, int, int);

// @decomp va=0x140649d80 symbol=ShouldHitGlow_140649D80 status=cleaned name=CTraceFilterGlow::vfunc_1 subsys=client_entities
extern "C" bool ShouldHitGlow_140649D80(Filter *filter, Entity *entity, int contents)
{
    Collideable *collision = entity->vt->GetCollideable(entity);
    if (collision->vt->GetSolid(collision) != 6 && collision->vt->GetSolid(collision) != 1)
        return false;
    return TraceFilter_1408ADFF0(entity, filter->skip[0], filter->skip[1], contents, filter->group);
}
}
