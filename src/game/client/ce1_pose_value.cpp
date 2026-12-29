#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: GetPoseValue.
// ---------------------------------------------------------------------------

namespace
{
struct Renderable
{
    struct Methods
    {
        void* reserved[11];
        void* (*GetModel)(Renderable*);
    }* methods;
};

struct ClientAnimating
{
    byte reserved[0x10];
    Renderable renderable;
    byte reserved18[0xf34 - 0x18];
    float pose[24];
    byte reservedF94[0x10e0 - 0xf94];
    void* studioHeader;
};

extern "C" void InitStudioHeader_1407CA870(ClientAnimating*);
extern "C" float GetPoseValue_1401D4920(void*, int, float);

FORCEINLINE void EnsureStudioHeader(ClientAnimating* entity)
{
    if (!entity->studioHeader && entity->renderable.methods->GetModel(&entity->renderable))
        InitStudioHeader_1407CA870(entity);
}
}

// @decomp va=0x1405fa3c0 symbol=GetPoseValue_1405FA3C0 status=cleaned name=GetPoseValue subsys=client_entities
extern "C" DECOMP_NOINLINE float GetPoseValue_1405FA3C0(ClientAnimating* entity, int index)
{
    EnsureStudioHeader(entity);
    if (entity->studioHeader && index >= 0)
        return GetPoseValue_1401D4920(entity->studioHeader, index, entity->pose[index]);
    return 0.0f;
}
