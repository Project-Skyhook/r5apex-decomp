// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: CViewRenderBeams::vfunc_7, CViewRenderBeams::vfunc_13.
// ---------------------------------------------------------------------------

namespace
{
struct Entity;
struct EntitySlot
{
    struct Networkable
    {
        struct Methods
        {
            void* slots[6];
            Entity* (*GetBaseEntity)(Networkable*);
        }* methods;
    };

    void* entity;
    Networkable* networkable;
    byte reserved[0x10];
};

struct Vec3
{
    float x, y, z;
};

struct BeamInfo
{
    int type;
    Entity* startEntity;
    int startAttachment;
    Entity* endEntity;
    int endAttachment;
    Vec3 start;
    Vec3 end;
    int modelIndex;
    const char* modelName;
    int haloIndex;
    const char* haloName;
    float haloScale;
    float life;
    float width;
    float endWidth;
    float fadeLength;
    float amplitude;
    float brightness;
    float speed;
    int startFrame;
    float frameRate;
    Vec3 color;
    bool renderable;
    int segments;
    unsigned flags;
    Vec3 center;
    float startRadius;
    float endRadius;
};

struct Beam;
struct ViewRenderBeams
{
    struct Methods
    {
        void* prefix[8];
        Beam* (*CreateEntities)(ViewRenderBeams*, BeamInfo*);
        void* slots[5];
        Beam* (*CreateRing)(ViewRenderBeams*, BeamInfo*);
    }* methods;
};

extern "C" EntitySlot g_EntitySlots_141F33F50[];

static FORCEINLINE Entity* GetEntity(int index)
{
    auto* networkable = g_EntitySlots_141F33F50[index & 0xfff].networkable;
    return networkable ? networkable->methods->GetBaseEntity(networkable) : nullptr;
}
}

// @decomp va=0x14076a730 symbol=ViewRenderBeams_CreateLegacyEntities_14076A730 status=cleaned name=CViewRenderBeams::vfunc_7 subsys=client_entities
extern "C" DECOMP_NOINLINE Beam* ViewRenderBeams_CreateLegacyEntities_14076A730(ViewRenderBeams* renderer,
    int start, int end, int modelIndex, int haloIndex, float haloScale, float life, float width,
    float endWidth, float fadeLength, float amplitude, float brightness, float speed, int frame,
    float frameRate, float r, float g, float b, int type)
{
    BeamInfo info;
    info.segments = -1;
    info.type = type;
    info.modelName = nullptr;
    info.haloName = nullptr;
    info.modelIndex = -1;
    info.haloIndex = -1;
    info.renderable = true;
    info.flags = 0;
    info.startEntity = GetEntity(start);
    info.startAttachment = (start >> 12) & 0xf;
    info.endEntity = GetEntity(end);
    info.haloScale = haloScale;
    info.life = life;
    info.width = width;
    info.endWidth = endWidth;
    info.fadeLength = fadeLength;
    info.amplitude = amplitude;
    info.brightness = brightness;
    info.speed = speed;
    info.haloIndex = haloIndex;
    info.startFrame = frame;
    info.frameRate = frameRate;
    info.color.x = r;
    info.color.y = g;
    info.color.z = b;
    info.endAttachment = (end >> 12) & 0xf;
    info.modelIndex = modelIndex;
    return renderer->methods->CreateEntities(renderer, &info);
}

// @decomp va=0x14076b6c0 symbol=ViewRenderBeams_CreateLegacyRing_14076B6C0 status=cleaned name=CViewRenderBeams::vfunc_13 subsys=client_entities
extern "C" DECOMP_NOINLINE Beam* ViewRenderBeams_CreateLegacyRing_14076B6C0(ViewRenderBeams* renderer,
    int start, int end, int modelIndex, int haloIndex, float haloScale, float life, float width,
    float endWidth, float fadeLength, float amplitude, float brightness, float speed, int frame,
    float frameRate, float r, float g, float b, unsigned flags)
{
    BeamInfo info;
    info.segments = -1;
    info.type = 0;
    info.modelName = nullptr;
    info.haloName = nullptr;
    info.modelIndex = -1;
    info.haloIndex = -1;
    info.renderable = true;
    info.flags = 0;
    info.startEntity = GetEntity(start);
    info.startAttachment = (start >> 12) & 0xf;
    info.endEntity = GetEntity(end);
    info.haloScale = haloScale;
    info.life = life;
    info.width = width;
    info.endWidth = endWidth;
    info.fadeLength = fadeLength;
    info.amplitude = amplitude;
    info.brightness = brightness;
    info.speed = speed;
    info.haloIndex = haloIndex;
    info.startFrame = frame;
    info.flags = flags;
    info.frameRate = frameRate;
    info.color.x = r;
    info.color.y = g;
    info.color.z = b;
    info.endAttachment = (end >> 12) & 0xf;
    info.modelIndex = modelIndex;
    return renderer->methods->CreateRing(renderer, &info);
}

