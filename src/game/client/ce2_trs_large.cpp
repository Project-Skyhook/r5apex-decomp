// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: Entity_ScriptSetAngles, Entity_ScriptSetLocalAngles, Entity_ScriptSetOrigin, and 3 more.
// ---------------------------------------------------------------------------

namespace
{
struct ScriptVector
{
    float x, y, z;
    void operator=(const ScriptVector& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
    }
};
struct ScriptEntity
{
    struct Functions
    {
        void* pad[120];
        bool (*allowChanges)(ScriptEntity*);
    } *vtable;
    byte pad[0x58 - 8];
    int flags;
    byte pad1[0x118 - 0x5C];
    unsigned parent;
    byte pad2[0x158 - 0x11C];
    ScriptVector origin;
    ScriptVector angles;
    byte pad3[0x520 - 0x170];
    bool clientOnly;
};

struct ScriptSlot
{
    ScriptEntity* entity;
    unsigned serial;
    byte pad[20];
};

extern "C" ScriptSlot g_Entities_141F33F58[];
extern "C" void ScriptError_1408DDB70(const char*, ...);
extern "C" __declspec(noalias) void SetAngles_14061ECA0(ScriptEntity*, const ScriptVector& __restrict);
extern "C" void InvalidatePhysics_1407D7E40(ScriptEntity*, int);
extern "C" void SetOrigin_14061E9A0(ScriptEntity*, const ScriptVector&);
extern "C" void SetLocalOrigin_14061F270(ScriptEntity*, const ScriptVector&);
extern "C" bool CheckOrigin_140624960(const ScriptVector&);

FORCEINLINE bool IsClientOnly(ScriptEntity* entity)
{
    if (!entity)
    {
        ScriptError_1408DDB70("IsClientOnly called on a null entity.\n");
        return false;
    }
    return entity->clientOnly;
}

FORCEINLINE bool HasParent(unsigned handle)
{
    if (handle == ~0u)
        return false;
    ScriptSlot& slot = g_Entities_141F33F58[(u16)handle];
    return slot.serial == (handle >> 16) && slot.entity;
}
}

// @decomp va=0x1406247d0 symbol=Entity_ScriptSetAngles status=cleaned name=Entity_ScriptSetAngles subsys=client_entities
extern "C" void Entity_ScriptSetAngles(ScriptEntity* entity, const ScriptVector& value)
{
    ScriptVector angles = {value.x, value.y, value.z};
    if (!IsClientOnly(entity) && !entity->vtable->allowChanges(entity))
        return ScriptError_1408DDB70("You cannot change the angles of a server entity in client script");
    SetAngles_14061ECA0(entity, angles);
}

// @decomp va=0x140624850 symbol=Entity_ScriptSetLocalAngles status=cleaned name=Entity_ScriptSetLocalAngles subsys=client_entities
extern "C" void Entity_ScriptSetLocalAngles(ScriptEntity* entity, const ScriptVector& value)
{
    ScriptVector angles = {value.x, value.y, value.z};
    if (!IsClientOnly(entity) && !entity->vtable->allowChanges(entity))
        return ScriptError_1408DDB70("You cannot change the angles of a server entity in client script");
    if (angles.x != entity->angles.x || angles.y != entity->angles.y || angles.z != entity->angles.z)
    {
        InvalidatePhysics_1407D7E40(entity, 2);
        entity->angles = angles;
    }
}

// @decomp va=0x1406249f0 symbol=Entity_ScriptSetOrigin status=cleaned name=Entity_ScriptSetOrigin subsys=client_entities
extern "C" void Entity_ScriptSetOrigin(ScriptEntity* entity, const ScriptVector& value)
{
    if (!CheckOrigin_140624960(value))
        return;
    if (!IsClientOnly(entity) && !entity->vtable->allowChanges(entity))
        return ScriptError_1408DDB70("You cannot change the origin of a server entity in client script");
    SetOrigin_14061E9A0(entity, value);
}

// @decomp va=0x140624a70 symbol=Entity_ScriptSetLocalOrigin status=cleaned name=Entity_ScriptSetLocalOrigin subsys=client_entities
extern "C" void Entity_ScriptSetLocalOrigin(ScriptEntity* entity, const ScriptVector& value)
{
    if (!CheckOrigin_140624960(value))
        return;
    if (!IsClientOnly(entity) && !entity->vtable->allowChanges(entity))
        return ScriptError_1408DDB70("You cannot change the origin of a server entity in client script");
    SetLocalOrigin_14061F270(entity, value);
}

// @decomp va=0x140624af0 symbol=Entity_ScriptSetParentOrigin status=cleaned name=Entity_ScriptSetParentOrigin subsys=client_entities
extern "C" void Entity_ScriptSetParentOrigin(ScriptEntity* entity, const ScriptVector& value)
{
    if (!IsClientOnly(entity))
        return ScriptError_1408DDB70("Only valid with client-only entities.");
    if (!HasParent(entity->parent))
        return ScriptError_1408DDB70("This entity is not parented.");
    entity->origin = value;
    entity->flags |= 0x800;
}

// @decomp va=0x140624ba0 symbol=Entity_ScriptSetParentAngles status=cleaned name=Entity_ScriptSetParentAngles subsys=client_entities
extern "C" void Entity_ScriptSetParentAngles(ScriptEntity* entity, const ScriptVector& value)
{
    if (!IsClientOnly(entity))
        return ScriptError_1408DDB70("Only valid with client-only entities.");
    if (!HasParent(entity->parent))
        return ScriptError_1408DDB70("This entity is not parented.");
    ScriptVector angles = {value.x, value.y, value.z};
    entity->angles = angles;
    entity->flags |= 0x800;
}
