#include "tier0/pointer_bits.h"
// Notify the client when an entity's collision representation changes.
#include "mathlib/vector.h"

namespace
{
struct ModelView
{
    struct Methods
    {
        byte pad[0x58];
        void* (*GetModel)(ModelView*);
    }* methods;
};

struct Entity
{
    void** methods;
    byte pad[8];
    ModelView renderable;
    byte pad2[0x38 - 0x18];
    int index;
    byte pad3[0x58 - 0x3c];
    unsigned flags;
    byte pad4[0x140 - 0x5c];
    Vector origin;
    byte pad5[0x458 - 0x14c];
    byte collision[0x28];
    unsigned collisionFlags;
    byte collisionType;
    byte pad6[0x770 - 0x485];
    int revision;
};

struct Engine
{
    struct Methods
    {
        byte pad[0x968];
        void (*UpdateCollision)(Engine*, Entity*, void*, const Vector*);
        void (*UpdateTrigger)(Engine*, Entity*);
    }* methods;
};

struct Setting
{
    byte pad[0x6c];
    int enabled;
};

struct TimeState
{
    byte pad[0x30];
    float time;
};

extern "C" Engine* g_Engine_14D415040;
extern "C" Setting* g_EnableStudioUpdates_142318948;
extern "C" Setting* g_EnableNonSolidUpdates_14231B4D8;
extern "C" TimeState* g_ClientGlobals_14171F448;
extern "C" int g_ListenerCount_16447CAE0;
extern "C" void** g_Listeners_16447CAC8;
extern "C" void UpdateEntityPosition_1409FCD70(Entity*, const Vector*, const Vector*);
extern "C" void RecordEntityPosition_140620060(Entity*);
extern "C" void NotifyListener_1408A4C00(void*, Entity*, const Vector*, float, const Vector*, bool);
extern "C" void FinishMovement_14061EF30(Entity*, const Vector*);
extern "C" bool IsTrackedStudioObject_1407D1F50(void*);
extern "C" const char* GetModelName_1407DBD40(Entity*);
}

// @decomp va=0x1407d8af0 symbol=NotifyEntityCollisionChange_1407D8AF0 status=cleaned subsys=animation
extern "C" DECOMP_NOINLINE void NotifyEntityCollisionChange_1407D8AF0(Entity* entity, const Vector* overrideOrigin)
{
    using Query = bool (*)(Entity*);
    using GetData = void* (*)(Entity*);
    using GetOrigin = const Vector* (*)(Entity*);
    if (!entity || !entity->index)
        return;

    if (static_cast<unsigned char>(entity->collisionFlags >> 12) & 1)
    {
        if (!reinterpret_cast<Query>(entity->methods[0x620 / 8])(entity))
            return;
        const Vector* position = reinterpret_cast<GetOrigin>(entity->methods[0x40 / 8])(entity);
        UpdateEntityPosition_1409FCD70(entity, overrideOrigin ? overrideOrigin : position, position);
        if (g_ListenerCount_16447CAE0)
        {
            RecordEntityPosition_140620060(entity);
            const Vector previous = entity->origin;
            for (int i = 0; i < g_ListenerCount_16447CAE0; ++i)
            {
                void** listeners = g_Listeners_16447CAC8;
                position = reinterpret_cast<GetOrigin>(entity->methods[0x40 / 8])(entity);
                NotifyListener_1408A4C00(listeners[i], entity, PointerOps::ThroughCarry(position), g_ClientGlobals_14171F448->time, &previous, false);
            }
            FinishMovement_14061EF30(entity, &previous);
        }
        return;
    }

    if (reinterpret_cast<Query>(entity->methods[0x4b8 / 8])(entity) && !g_EnableStudioUpdates_142318948->enabled)
        return;
    const unsigned flags = entity->collisionFlags;
    auto* entityRef = PointerOps::ThroughSimd(entity);
    const bool trigger = ((flags >> 3) & 1) != 0;
    bool updateCollision;
    if (((entity->collisionType && !(flags & 0x44)) || !g_EnableNonSolidUpdates_14231B4D8->enabled) &&
        !trigger && reinterpret_cast<GetData>(entity->methods[0x10 / 8])(entity))
        updateCollision = true;
    else
        updateCollision = false;
    if (reinterpret_cast<Query>(entity->methods[0x4b8 / 8])(entity) &&
        IsTrackedStudioObject_1407D1F50(reinterpret_cast<GetData>(entity->methods[0x550 / 8])(entity)))
        updateCollision = true;
    else if (!updateCollision && !trigger)
        return;

    if (entity->collisionType == 1 && !entity->renderable.methods->GetModel(&entity->renderable))
    {
        const char* name = GetModelName_1407DBD40(entity);
        ptrdiff_t length = -1;
        do
            ++length;
        while (PointerOps::ThroughSimd(name)[length]);
        if (!length)
            return;
    }

    unsigned updateFlags = entity->flags;
    ++entity->revision;
    if (!(static_cast<byte>(updateFlags >> 24) & 1))
        entity->flags = updateFlags | 0x1000000;
    if (updateCollision)
        g_Engine_14D415040->methods->UpdateCollision(g_Engine_14D415040, entity, entity->collision, overrideOrigin);
    if (trigger)
        g_Engine_14D415040->methods->UpdateTrigger(g_Engine_14D415040, entityRef);
}
