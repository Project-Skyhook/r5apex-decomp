// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include <intrin.h>
#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: CViewRenderBeams::vfunc_18, CViewRenderBeams::vfunc_20, and 5 more.
// ---------------------------------------------------------------------------

namespace
{
struct Vec3
{
    float x, y, z;
};

struct EntityRender
{
    struct Methods
    {
        void* slots[11];
        void* (*GetModel)(EntityRender*);
    }* methods;
};

struct EntityRef
{
    byte reserved[8];
    unsigned handle;
    EntityRender renderable;
};

struct BeamInfo
{
    int type;
    EntityRef* entity;
    int attachment;
    EntityRef* endEntity;
    int endAttachment;
    Vec3 start, end;
    int modelIndex;
    const char* modelName;
    int haloIndex;
    const char* haloName;
    float haloScale;
    float life;
    byte reserved2[0x14];
    float speed;
    int frame;
    float frameRate;
    Vec3 color;
    byte reserved3[8];
    unsigned flags;
    Vec3 center;
    float startRadius;
    float endRadius;
};

struct Beam
{
    byte reserved0[0x50];
    int type;
    unsigned flags;
    byte reserved1[0x1c];
    Vec3 center;
    byte reserved5[0x80];
    Vec3 color;
    byte reserved2[8];
    float frameRate;
    float frame;
    byte reserved3[4];
    unsigned start;
    unsigned end;
    byte reserved4[0x20];
    int attachment;
    int endAttachment;
    byte reserved6[0x240];
    float startRadius;
    float endRadius;
};

struct ModelInfo
{
    struct Methods
    {
        void* slots[2];
        int (*LookupModelIndex)(ModelInfo*, const char*);
    }* methods;
};

struct ViewRenderBeams;
extern "C" const Vec3 g_VectorZero_167215060;
extern "C" ModelInfo* g_ModelInfo_14D413E20;
extern "C" unsigned ViewRenderBeams_IsVisible_14076A490(ViewRenderBeams*, const Vec3*, const Vec3*);
extern "C" Beam* ViewRenderBeams_CreateBeam_14076A5E0(ViewRenderBeams*, BeamInfo*);
extern "C" void ViewRenderBeams_UpdateBeam_14076BAC0(unsigned, Beam*, float, unsigned);
static FORCEINLINE unsigned ApplyFrameInfo(Beam* beam, const BeamInfo* info)
{
    beam->frame = float(info->frame);
    beam->frameRate = info->frameRate;
    unsigned flags = info->flags | beam->flags;
    beam->flags = flags;
    beam->color.x = info->color.x;
    beam->color.y = info->color.y;
    beam->color.z = info->color.z;
    if (info->life == 0.0f)
        beam->flags = flags |= 0x4000u;
    return flags;
}
}

// @decomp va=0x14076b1e0 symbol=ViewRenderBeams_CreateCustom_14076B1E0 status=cleaned name=CViewRenderBeams::vfunc_18 subsys=client_entities
extern "C" DECOMP_NOINLINE Beam* ViewRenderBeams_CreateCustom_14076B1E0(ViewRenderBeams* renderer, BeamInfo* info)
{
    Beam* beam = ViewRenderBeams_CreateBeam_14076A5E0(renderer, info);
    if (!beam)
        return nullptr;

    beam->type = info->type;
    ApplyFrameInfo(beam, info);
    return beam;
}

// @decomp va=0x14076b3a0 symbol=ViewRenderBeams_CreateFollow_14076B3A0 status=cleaned name=CViewRenderBeams::vfunc_20 subsys=client_entities
extern "C" DECOMP_NOINLINE Beam* ViewRenderBeams_CreateFollow_14076B3A0(ViewRenderBeams* renderer, BeamInfo* info)
{
    const volatile Vec3& origin = g_VectorZero_167215060;
    info->start.x = origin.x;
    info->start.y = origin.y;
    info->start.z = origin.z;
    info->end.x = origin.x;
    info->end.y = origin.y;
    info->end.z = origin.z;
    info->speed = 1.0f;

    Beam* beam = ViewRenderBeams_CreateBeam_14076A5E0(renderer, info);
    if (!beam)
        return nullptr;

    beam->type = 4;
    beam->flags = 1;
    const unsigned handle = info->entity ? info->entity->handle : ~0u;
    beam->start = handle;
    beam->attachment = info->attachment;
    info->frameRate = 1.0f;
    info->frame = 0;
    beam->frame = 0.0f;
    beam->frameRate = info->frameRate;
    beam->flags |= info->flags;
    beam->color.x = info->color.x;
    beam->color.y = info->color.y;
    beam->color.z = info->color.z;
    ViewRenderBeams_UpdateBeam_14076BAC0(handle, beam, 0.0f, 0);

    return beam;
}

// @decomp va=0x14076afb0 symbol=ViewRenderBeams_CreatePoints_14076AFB0 status=cleaned name=CViewRenderBeams::vfunc_12 subsys=client_entities
extern "C" DECOMP_NOINLINE Beam* ViewRenderBeams_CreatePoints_14076AFB0(ViewRenderBeams* renderer, BeamInfo* info)
{
    if (info->life != 0.0f && !ViewRenderBeams_IsVisible_14076A490(renderer, &info->start, &info->end))
        return nullptr;
    if (info->modelName && info->modelIndex == -1)
        info->modelIndex = g_ModelInfo_14D413E20->methods->LookupModelIndex(g_ModelInfo_14D413E20, info->modelName);
    if (info->haloName && info->haloIndex == -1)
        info->haloIndex = g_ModelInfo_14D413E20->methods->LookupModelIndex(g_ModelInfo_14D413E20, info->haloName);

    Beam* beam = ViewRenderBeams_CreateBeam_14076A5E0(renderer, info);
    if (!beam)
        return nullptr;

    ApplyFrameInfo(beam, info);
    return beam;
}
// @decomp va=0x14076a8d0 symbol=ViewRenderBeams_CreateEntities_14076A8D0 status=cleaned name=CViewRenderBeams::vfunc_8 subsys=client_entities
extern "C" DECOMP_NOINLINE Beam* ViewRenderBeams_CreateEntities_14076A8D0(ViewRenderBeams* renderer, BeamInfo* info)
{
    if (info->life != 0.0f)
    {
        EntityRef* start = info->entity;
        if (!start || !start->renderable.methods->GetModel(&start->renderable))
            return nullptr;
        EntityRef* end = info->endEntity;
        if (!end || !end->renderable.methods->GetModel(&end->renderable))
            return nullptr;
    }

    const volatile Vec3& origin = g_VectorZero_167215060;
    info->start.x = origin.x;
    info->start.y = origin.y;
    info->start.z = origin.z;
    info->end.x = origin.x;
    info->end.y = origin.y;
    info->end.z = origin.z;
    Beam* beam = ViewRenderBeams_CreateBeam_14076A5E0(renderer, info);
    if (!beam)
        return nullptr;

    beam->type = info->type < 0 ? 0 : info->type;
    beam->flags = 3;
    beam->start = info->entity ? info->entity->handle : ~0u;
    beam->attachment = info->attachment;
    beam->end = info->endEntity ? info->endEntity->handle : ~0u;
    beam->endAttachment = info->endAttachment;
    _ReadWriteBarrier();
    const unsigned flags = ApplyFrameInfo(beam, info);
    ViewRenderBeams_UpdateBeam_14076BAC0(flags, beam, 0.0f, 0);
    return beam;
}
// @decomp va=0x14076b5c0 symbol=ViewRenderBeams_CreateRingPoint_14076B5C0 status=cleaned name=CViewRenderBeams::vfunc_16 subsys=client_entities
extern "C" DECOMP_NOINLINE Beam* ViewRenderBeams_CreateRingPoint_14076B5C0(ViewRenderBeams* renderer, BeamInfo* info)
{
    info->start.x = info->center.x;
    info->start.y = info->center.y;
    info->start.z = info->center.z;
    _ReadWriteBarrier();
    info->end.x = info->center.x;
    info->end.y = info->center.y;
    info->end.z = info->center.z;

    Beam* beam = ViewRenderBeams_CreateBeam_14076A5E0(renderer, info);
    if (!beam)
        return nullptr;
    beam->type = 7;
    beam->startRadius = info->startRadius;
    beam->endRadius = info->endRadius;
    beam->center.x = info->center.x;
    beam->center.y = info->center.y;
    beam->center.z = info->center.z;
    ApplyFrameInfo(beam, info);
    return beam;
}
// @decomp va=0x14076aca0 symbol=ViewRenderBeams_CreateEntityPoints_14076ACA0 status=cleaned name=CViewRenderBeams::vfunc_10 subsys=client_entities
extern "C" DECOMP_NOINLINE Beam* ViewRenderBeams_CreateEntityPoints_14076ACA0(ViewRenderBeams* renderer, BeamInfo* info)
{
    if (info->life != 0.0f)
    {
        EntityRef* start = info->entity;
        if (start && !start->renderable.methods->GetModel(&start->renderable))
            return nullptr;
        EntityRef* end = info->endEntity;
        if (end && !end->renderable.methods->GetModel(&end->renderable))
            return nullptr;
    }

    if (info->modelName && info->modelIndex == -1)
        info->modelIndex = g_ModelInfo_14D413E20->methods->LookupModelIndex(g_ModelInfo_14D413E20, info->modelName);
    if (info->haloName && info->haloIndex == -1)
        info->haloIndex = g_ModelInfo_14D413E20->methods->LookupModelIndex(g_ModelInfo_14D413E20, info->haloName);

    Beam* beam = ViewRenderBeams_CreateBeam_14076A5E0(renderer, info);
    if (!beam)
        return nullptr;

    beam->type = 0;
    beam->flags = 0;
    const unsigned invalid = ~0u;
    const volatile Vec3& origin = g_VectorZero_167215060;
    if (info->entity)
    {
        beam->flags = 1;
        beam->start = info->entity ? info->entity->handle : invalid;
        beam->attachment = info->attachment;
        info->start.x = origin.x;
        info->start.y = origin.y;
        info->start.z = origin.z;
    }
    if (info->endEntity)
    {
        beam->flags |= 2;
        beam->end = info->endEntity ? info->endEntity->handle : invalid;
        beam->endAttachment = info->endAttachment;
        info->end.x = origin.x;
        info->end.y = origin.y;
        info->end.z = origin.z;
    }

    beam->frame = float(info->frame);
    beam->frameRate = info->frameRate;
    unsigned flags = info->flags | beam->flags;
    beam->flags = flags;
    beam->color.x = info->color.x;
    beam->color.y = info->color.y;
    beam->color.z = info->color.z;
    if (info->life == 0.0f)
        beam->flags = flags |= 0x4000u;
    ViewRenderBeams_UpdateBeam_14076BAC0(flags, beam, 0.0f, 0);
    return beam;
}

// @decomp va=0x14076b860 symbol=ViewRenderBeams_CreateEntityRing_14076B860 status=cleaned name=CViewRenderBeams::vfunc_14 subsys=client_entities
extern "C" DECOMP_NOINLINE Beam* ViewRenderBeams_CreateEntityRing_14076B860(ViewRenderBeams* renderer, BeamInfo* info)
{
    if (info->life != 0.0f)
    {
        EntityRef* start = info->entity;
        if (!start || !start->renderable.methods->GetModel(&start->renderable))
            return nullptr;
        EntityRef* end = info->endEntity;
        if (!end || !end->renderable.methods->GetModel(&end->renderable))
            return nullptr;
    }

    const volatile Vec3& origin = g_VectorZero_167215060;
    info->start.x = origin.x;
    info->start.y = origin.y;
    info->start.z = origin.z;
    info->end.x = origin.x;
    info->end.y = origin.y;
    info->end.z = origin.z;
    Beam* beam = ViewRenderBeams_CreateBeam_14076A5E0(renderer, info);
    if (!beam)
        return nullptr;

    beam->type = 5;
    beam->flags = 3;
    beam->start = info->entity ? info->entity->handle : ~0u;
    beam->attachment = info->attachment;
    beam->end = info->endEntity ? info->endEntity->handle : ~0u;
    beam->endAttachment = info->endAttachment;
    _ReadWriteBarrier();
    const unsigned flags = ApplyFrameInfo(beam, info);
    ViewRenderBeams_UpdateBeam_14076BAC0(flags, beam, 0.0f, 0);
    return beam;
}
