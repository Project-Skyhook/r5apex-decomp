#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities (3 functions): C_BaseEntity::SetAlive, and 2 more.
// ---------------------------------------------------------------------------

namespace
{
struct ClientEntity;
struct EntityFunctions
{
    void* pad[34];
    ClientEntity* (*asModel)(ClientEntity*);
    void* pad1[103];
    const char* (*getClassName)(ClientEntity*);
    void* pad2[31];
    void (*updateRender)(ClientEntity*);
    void* pad3[77];
    bool (*isSafeForUI)(ClientEntity*);
};

struct ClientEntity
{
    EntityFunctions* vtable;
    byte pad[16];
    struct Networkable
    {
        struct Functions
        {
            void* pad[2];
            void (*release)(Networkable*);
        } *vtable;
    } networkable;
    byte pad1[0x38 - 0x20];
    int index;
    byte pad2[0x185 - 0x3C];
    bool removing;
    byte pad3[0x3E0 - 0x186];
    int health;
    byte pad4[8];
    unsigned flags;
    byte pad5[0x510 - 0x3F0];
    int maxHealth;
    byte pad6[12];
    bool clientOnly;
    byte pad7[0x741 - 0x521];
    bool hasRenderIndex;
    u16 renderIndex;
};
struct RenderSettings
{
    byte pad[0x6c];
    int enabled;
};
extern "C" RenderSettings* g_Settings_142302C88;
extern "C" u64 g_RenderAlways_164350358[];
extern "C" void ScriptError_1408DDB70(const char*, ...);
extern "C" const char* GetModelName_1407DBD40(ClientEntity*);

FORCEINLINE bool IsClientOnly(ClientEntity* entity)
{
    if (!entity)
    {
        ScriptError_1408DDB70("IsClientOnly called on a null entity.\n");
        return false;
    }
    return entity->clientOnly;
}
}

// @decomp va=0x1406253d0 symbol=ClientEntity_SetAlive status=cleaned name=C_BaseEntity::SetAlive subsys=client_entities
extern "C" void ClientEntity_SetAlive(ClientEntity* entity, bool alive)
{
    if (!IsClientOnly(entity))
        return ScriptError_1408DDB70("You can only call SetAlive() on client-side entities");
    if (alive)
    {
        if (entity->maxHealth < 1)
            entity->maxHealth = 1;
        entity->health = 1;
    }
    else
    {
        if (entity->maxHealth < 1)
            entity->maxHealth = 1;
        entity->health = 0;
    }
}

// @decomp va=0x140625460 symbol=ClientEntity_ScriptEnableRenderAlways status=cleaned name=ClientEntity_ScriptEnableRenderAlways subsys=client_entities
extern "C" void ClientEntity_ScriptEnableRenderAlways(ClientEntity* entity)
{
    if (!IsClientOnly(entity))
    {
        int index = entity->index;
        const char* model = GetModelName_1407DBD40(entity);
        return ScriptError_1408DDB70("Client trying to change server entity - C_BaseEntity::ScriptEnableRenderAlways() - %s (%d) model '%s'.\n",
                                  entity->vtable->getClassName(entity), index, model);
    }
    if (!(entity->flags & 0x4000) || !g_Settings_142302C88->enabled)
    {
        entity->flags |= 0x4000;
        entity->vtable->updateRender(entity);
    }
    if (entity->hasRenderIndex)
    {
        unsigned index = entity->renderIndex;
        unsigned shift = (unsigned)index & 63;
        u64 mask = 1ull << shift;
        u64& bits = g_RenderAlways_164350358[(size_t)index >> 6];
        bits = (bits & ~mask) | mask;
    }
}

// @decomp va=0x140625540 symbol=ClientEntity_ScriptDisableRenderAlways status=cleaned name=ClientEntity_ScriptDisableRenderAlways subsys=client_entities
extern "C" void ClientEntity_ScriptDisableRenderAlways(ClientEntity* entity)
{
    if (!IsClientOnly(entity))
    {
        int index = entity->index;
        const char* model = GetModelName_1407DBD40(entity);
        return ScriptError_1408DDB70("Client trying to change server entity - C_BaseEntity::ScriptDisableRenderAlways() - %s (%d) model '%s'.\n",
                                  entity->vtable->getClassName(entity), index, model);
    }
    entity->flags &= ~0x4000u;
    if (entity->hasRenderIndex)
    {
        unsigned index = entity->renderIndex;
        unsigned shift = (unsigned)index & 63;
        u64 mask = 1ull << shift;
        u64& bits = g_RenderAlways_164350358[(size_t)index >> 6];
        bits = (bits & ~mask);
    }
}
