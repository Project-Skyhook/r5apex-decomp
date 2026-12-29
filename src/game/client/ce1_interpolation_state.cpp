#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: UpdateInterpolationState.
// ---------------------------------------------------------------------------

namespace
{
struct Vector3
{
    float x, y, z;
};

struct InterpolationState
{
    float time;
    Vector3 previous;
    Vector3 current;
};

struct ClientEntity
{
    byte reserved[0xe0];
    InterpolationState* renderState;
    InterpolationState* updateState;
    byte reservedF0[0x108 - 0xf0];
    Vector3 previous;
    byte reserved114[0x428 - 0x114];
    Vector3 current;
    byte reserved434[0x7fc - 0x434];
    bool updateRenderState;
};

struct ConVar
{
    byte reserved[0x6c];
    int value;
};

extern "C" ConVar* g_Interpolate_141F200D8;

FORCEINLINE void CopyPosition(Vector3& destination, const Vector3& source)
{
    destination.x = source.x;
    destination.y = source.y;
    destination.z = source.z;
}
}

// @decomp va=0x14061b700 symbol=UpdateInterpolationState_14061B700 status=cleaned name=UpdateInterpolationState subsys=client_entities
extern "C" DECOMP_NOINLINE void UpdateInterpolationState_14061B700(ClientEntity* entity, float time)
{
    InterpolationState* updateState = entity->updateState;
    updateState->time = time;
    CopyPosition(updateState->current, entity->current);

    if (g_Interpolate_141F200D8->value && entity->updateRenderState)
        CopyPosition(entity->renderState->current, entity->current);

    CopyPosition(entity->previous, entity->renderState->previous);
}
