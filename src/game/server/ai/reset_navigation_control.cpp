#include "tier0/index_bits.h"
#include "tier0/pointer_bits.h"
#include "game/server/entity_handle_cast.h"
#include <intrin.h>

namespace
{
struct Entity
{
    struct Methods
    {
        void* slots[0x98 / 8];
        void (*SetOwner)(Entity*, void*);
    }* methods;
    byte pad[0x3a0 - 8];
    unsigned owner;
};
struct SharedRecord
{
    byte pad[0xb18];
    int references;
};
struct MoveState
{
    byte pad[0x118];
    bool active;
};
struct Actor
{
    byte header[0x5a94];
    short sharedRecord;
    byte pad[0x5c38 - 0x5a96];
    MoveState* movement;
    byte tail[0x5c50 - 0x5c40];
    unsigned target;
};
struct Navigator
{
    byte header[8];
    Actor* actor;
    byte pad[8];
    int mode;
    byte tail[0xe0 - 0x1c];
    int pendingActivity;
    bool suspended;
};

extern "C" SharedRecord** g_sharedRecords_165C561A8;
extern "C" byte g_baseType_142895798;
extern "C" byte g_targetType_142899510;
extern "C" void* CastEntity_14119FA5C(Entity*, int, void*, void*, int);
extern "C" void SetNavigationMode_140F11590(Navigator*, int);
}

// @decomp va=0x140f11180 symbol=ResetNavigationControl_140F11180 status=cleaned name=ResetNavigationControl subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void ResetNavigationControl_140F11180(Navigator* self)
{
    if (!self->suspended)
    {
        self->pendingActivity = -1;
        _ReadWriteBarrier();
        Actor* actor = self->actor;
        if (actor->sharedRecord != -1)
        {
            --g_sharedRecords_165C561A8[actor->sharedRecord]->references;
            actor->sharedRecord = IndexOps::ThroughCarry<s16>(-1);
            actor = self->actor;
        }
        if (actor->target != ~0u)
        {
            Entity* target = PointerOps::ThroughCarry(ServerHandles::ResolveEntity<Entity>(actor->target));
            if (target && ServerHandles::ResolveEntity<Entity>(target->owner) == reinterpret_cast<Entity*>(actor)
                && CastEntity_14119FA5C(target, 0, &g_baseType_142895798, &g_targetType_142899510, 0))
                target->methods->SetOwner(target, nullptr);
        }
    }

    if (self->mode == 5)
        SetNavigationMode_140F11590(self, 0);
    Actor* actor = self->actor;
    self->suspended = false;
    actor->movement->active = false;
}
