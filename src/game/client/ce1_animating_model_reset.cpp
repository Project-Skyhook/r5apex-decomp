#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: ResetAnimatingModel.
// ---------------------------------------------------------------------------

namespace
{
struct Renderable
{
    struct Methods
    {
        void* reserved[11];
        const void* (*GetModel)(Renderable*);
    }* methods;
};
struct ClientAnimating
{
    byte reserved[0x10];
    Renderable renderable;
    byte reserved18[0xe44 - 0x18];
    int modelIndex;
    byte reservedE48[0xef8 - 0xe48];
    bool initialized;
    byte reservedEF9[0x1088 - 0xef9];
    void* animationState;
    byte reserved1090[0x10e0 - 0x1090];
    void* studioHeader;
};
extern "C" void DestroyStudioHeader_1405EBE90(void*);
extern "C" void DestroyAnimationState_1405EBF70(void*);
extern "C" void InitStudioHeader_1407CA870(ClientAnimating*);
extern "C" void RebuildModelState_1406ED380(ClientAnimating*);
}

// @decomp va=0x1405ec360 symbol=ResetAnimatingModel_1405EC360 status=cleaned name=ResetAnimatingModel subsys=client_entities
extern "C" DECOMP_NOINLINE void ResetAnimatingModel_1405EC360(ClientAnimating* entity)
{
    if (entity->studioHeader)
    {
        DestroyStudioHeader_1405EBE90(entity->studioHeader);
        entity->studioHeader = nullptr;
    }

    entity->initialized = false;
    if (entity->animationState)
    {
        DestroyAnimationState_1405EBF70(entity->animationState);
        entity->animationState = nullptr;
    }

    entity->modelIndex = -1;
    if (entity->renderable.methods->GetModel(&entity->renderable))
    {
        InitStudioHeader_1407CA870(entity);
        RebuildModelState_1406ED380(entity);
    }
}
