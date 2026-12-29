// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: CViewRenderBeams::vfunc_9 (CreateLegacyEndpointBeam).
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
        void* reservedBeforeEndpoint;
        Beam* (*CreateEndpoints)(ViewRenderBeams*, BeamInfo*);

    }* methods;
};

extern "C" EntitySlot g_EntitySlots_141F33F50[];
extern "C" const Vec3 g_ZeroVector_167215060;

static FORCEINLINE Entity* GetEntity(int index)
{
    auto* networkable = g_EntitySlots_141F33F50[index & 0xfff].networkable;
    return networkable ? networkable->methods->GetBaseEntity(networkable) : nullptr;
}
}

// @decomp va=0x14076aa80 symbol=CreateLegacyEndpointBeam_14076AA80 status=cleaned name=CViewRenderBeams::vfunc_9 subsys=client_entities
extern "C" DECOMP_NOINLINE void CreateLegacyEndpointBeam_14076AA80(
    ViewRenderBeams* renderer, int start, const Vec3* startPosition, int end,
    const Vec3* endPosition, int modelIndex, int haloIndex, float haloScale,
    float life, float width, float endWidth, float fadeLength, float amplitude,
    float brightness, float speed, int frame, float frameRate, float r, float g, float b)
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
    if (start <= 0)
    {
        info.startEntity = nullptr;
        const auto* position = startPosition ? startPosition : &g_ZeroVector_167215060;
        info.start.x = position->x;
        info.start.y = position->y;
        info.start.z = position->z;
    }
    else
    {
        info.startEntity = GetEntity(start);
        info.startAttachment = (start >> 12) & 0xf;
        if (!info.startEntity)
            return;
    }

    if (end <= 0)
    {
        info.endEntity = nullptr;
        const auto* position = endPosition ? endPosition : &g_ZeroVector_167215060;
        info.end.x = position->x;
        info.end.y = position->y;
        info.end.z = position->z;
    }
    else
    {
        info.endEntity = GetEntity(end);
        info.endAttachment = (end >> 12) & 0xf;
        if (!info.endEntity)
            return;
    }

    info.haloScale = haloScale;
    info.life = life;
    info.width = width;
    info.endWidth = endWidth;
    info.fadeLength = fadeLength;
    info.amplitude = amplitude;
    info.brightness = brightness;
    info.speed = speed;
    info.modelIndex = modelIndex;
    info.haloIndex = haloIndex;
    info.startFrame = frame;
    info.frameRate = frameRate;
    info.color.x = r;
    info.color.y = g;
    info.color.z = b;
    renderer->methods->CreateEndpoints(renderer, &info);
}
