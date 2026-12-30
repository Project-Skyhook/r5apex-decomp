// @decomp-ltcg
#include "game/server/script_damage_dispatch.h"
#include "game/server/entity_handle_cast.h"
#include "game/server/entity_output_variant.h"

namespace DamageEvent
{
static DECOMP_NOINLINE void DispatchEntityDamage_140BB4BC0(void* context, void* entity, void* info)
{
    Dispatch(context, entity, info);
}
}

namespace DamageOutput
{
static DECOMP_NOINLINE void DispatchScriptDamage_140BB4C90(void* context, Entity* entity, Damage* damage)
{
    Dispatch(context, entity, damage);
}
}


namespace
{
using EntityOutput::Variant;
using DamageOutput::Entity;
using DamageOutput::Damage;
using DamageOutput::g_Server_14D4EC368;
extern "C" void Fire_140D0D140(void*, Variant, void*, void*, float);
}

// @decomp va=0x140d70600 size=346 symbol=NotifyEntityDeath_140D70600 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void NotifyEntityDeath_140D70600(Entity* self, Damage* damage)
{
    if (self->active)
    {
        short index = self->index;
        if (index != -1)
            _InterlockedOr16(&g_Server_14D4EC368->entities->dirty[index], 0x200);
        self->active = 0;
    }
    int flags = self->flags & ~0x800;
    if (self->flags != flags)
    {
        self->methods->ChangeFlags(self, &self->flags);
        self->flags = flags;
    }
    auto* source = ServerHandles::ResolveEntity<Entity>(damage->source);
    Variant value;
    Fire_140D0D140(self->output, value, source, self, 0.0f);
    self->state = 7;
    _ReadWriteBarrier();
    if (self->lifeState != 1)
    {
        self->methods->ChangeLifeState(self, &self->lifeState);
        self->lifeState = 1;
    }
    DamageEvent::DispatchEntityDamage_140BB4BC0(nullptr, self, damage);
    if (self->notify && self->report)
        DamageOutput::DispatchScriptDamage_140BB4C90(nullptr, self, damage);
}
