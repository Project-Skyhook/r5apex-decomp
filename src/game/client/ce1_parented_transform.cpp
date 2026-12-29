#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: SaveParentedTransform.
// ---------------------------------------------------------------------------

namespace
{
struct Vector3
{
    float x, y, z;
};

struct ClientEntity
{
    byte reserved[0x118];
    unsigned parent;
    byte reserved11C[0x18];
    Vector3 angles;
    byte reserved140[12];
    Vector3 origin;
    byte reserved158[0x4e4 - 0x158];
    Vector3 previousOrigin;
    Vector3 previousAngles;
    float previousTime;
    bool hasPreviousTransform;
};

struct EntitySlot
{
    ClientEntity* entity;
    unsigned serial;
    byte reserved[20];
};

struct Globals
{
    byte reserved[0x10];
    float time;
};

extern "C" EntitySlot g_EntitySlots_141F33F58[];
extern "C" Globals* g_Globals_14171F448;

FORCEINLINE void Copy(Vector3& to, const Vector3& from)
{
    to.x = from.x;
    to.y = from.y;
    to.z = from.z;
}

FORCEINLINE bool HasParent(unsigned handle)
{
    if (handle == 0xffffffff)
        return false;

    const EntitySlot& slot = g_EntitySlots_141F33F58[static_cast<u16>(handle)];
    return slot.serial == (handle >> 16) && slot.entity;
}
}

// @decomp va=0x14061aa40 symbol=SaveParentedTransform_14061AA40 status=cleaned name=SaveParentedTransform subsys=client_entities
extern "C" DECOMP_NOINLINE void SaveParentedTransform_14061AA40(ClientEntity* entity)
{
    if (HasParent(entity->parent))
    {
        Copy(entity->previousOrigin, entity->origin);
        Copy(entity->previousAngles, entity->angles);
        entity->previousTime = g_Globals_14171F448->time;
        entity->hasPreviousTransform = true;
    }
    else
    {
        entity->hasPreviousTransform = false;
    }
}



