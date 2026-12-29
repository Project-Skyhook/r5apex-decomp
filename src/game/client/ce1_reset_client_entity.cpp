#include "tier0/platform.h"
#include <intrin.h>

// ---------------------------------------------------------------------------
// Source Engine client entities: ResetClientEntityState.
// ---------------------------------------------------------------------------

namespace
{
struct RenderSlot
{
    byte reserved[3];
    byte partition;
    byte reserved04[12];
};

struct Globals
{
    byte reserved[0x10];
    float currentTime;
    byte reserved14[0x2c];
    int frame;
};

struct ClientEntity
{
    byte reserved00[8];
    int handle;
    byte reserved0C[0x2c];
    int entityIndex;
    byte reserved3C[0x14];
    u16 shadowIndex;
    byte shadowFlags;
    byte partition;
    byte reserved54[4];
    u32 flags;
    byte reserved5C[0x34];
    bool visible;
    byte reserved91[0x441 - 0x91];
    byte drawState;
    byte reserved442[0x460 - 0x442];
    ClientEntity* owner;
    void* stateData[3];
    u32 state;
    byte stateByte;
    byte stateParts[2];
    byte reserved487[8];
    byte interpolationParts[2];
    byte reserved491[3];
    bool useInterpolation;
    byte reserved495[7];
    int updateCount;
    void* interpolationData[3];
    float bounds[6];
    u32 interpolationFlags;
    byte reserved4D4[0x501 - 0x4d4];
    byte updateReady;
    byte updateNeeded;
    byte reserved503[0x742 - 0x503];
    u16 renderIndex;
    byte reserved744[8];
    int initializedFrame;
    byte reserved750[0x7bc - 0x750];
    int changeHandle;
    u16 occlusionIndex;
    byte reserved7C2[0x8c0 - 0x7c2];
    int physicsHandle;
};

extern "C" Globals* g_Globals_14171F448;
extern "C" volatile float g_InitialBounds_167215060[3];
extern "C" RenderSlot g_RenderSlots_1643F2B60[];
extern "C" byte g_RenderPartitions_1643F2B63[][16];
extern "C" void RemoveRenderable_1405C8870(ClientEntity*, u16);
extern "C" u16 AllocateRenderSlot_1405C86D0();
extern "C" void UpdateRenderSlot_1405C5430(RenderSlot*, int, float, float);
}

// @decomp va=0x140616e80 symbol=ResetClientEntityState_140616E80 status=cleaned name=ResetClientEntityState subsys=client_entities
extern "C" DECOMP_NOINLINE void ResetClientEntityState_140616E80(ClientEntity* entity)
{
    constexpr u16 invalidIndex = 0xffff;
    entity->physicsHandle = -1;
    entity->handle = -1;
    entity->occlusionIndex = invalidIndex;
    entity->changeHandle = -1;
    entity->visible = true;
    entity->entityIndex = -1;
    entity->owner = entity;
    entity->stateData[0] = nullptr;
    entity->stateData[1] = nullptr;
    entity->stateData[2] = nullptr;
    entity->updateCount = 0;
    entity->stateParts[0] = 0;
    entity->stateParts[1] = 0;
    entity->state = 0;
    entity->stateByte = 0;
    entity->useInterpolation = false;
    entity->bounds[0] = g_InitialBounds_167215060[0];
    entity->bounds[1] = g_InitialBounds_167215060[1];
    entity->bounds[2] = g_InitialBounds_167215060[2];
    entity->bounds[3] = g_InitialBounds_167215060[0];
    entity->bounds[4] = g_InitialBounds_167215060[1];
    entity->bounds[5] = g_InitialBounds_167215060[2];
    _ReadWriteBarrier();
    entity->interpolationData[0] = nullptr;
    entity->interpolationData[1] = nullptr;
    entity->interpolationData[2] = nullptr;
    entity->interpolationFlags = 0;
    entity->interpolationParts[0] = 0;
    entity->interpolationParts[1] = 0;

    const u16 renderIndex = entity->renderIndex;
    if (renderIndex != 0xfffd)
    {
        if (renderIndex != invalidIndex)
            RemoveRenderable_1405C8870(entity, renderIndex);
        entity->renderIndex = invalidIndex;
        entity->renderIndex = AllocateRenderSlot_1405C86D0();
    }

    entity->shadowIndex = invalidIndex;
    entity->shadowFlags = 0xff;
    if (entity->partition != 0xff)
    {
        const auto index = entity->renderIndex;
        entity->partition = 0xff;
        g_RenderPartitions_1643F2B63[index][0] = 0xff;
    }

    Globals* globals = g_Globals_14171F448;
    if (entity->drawState)
    {
        RenderSlot& slot = g_RenderSlots_1643F2B60[entity->renderIndex];
        const float time = globals->currentTime;
        entity->drawState = 0;
        UpdateRenderSlot_1405C5430(&slot, 0, time, 0.0f);
    }
    entity->flags &= ~0x01000000u;
    entity->initializedFrame = globals->frame;
    entity->updateReady = 1;
    entity->updateNeeded = 1;
}
