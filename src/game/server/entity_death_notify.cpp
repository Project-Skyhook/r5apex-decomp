// @decomp-ltcg
#include <intrin.h>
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
extern "C" void Remove_140E37010(void*);
extern "C" void Break_140DF2DB0(Entity*, Entity*, Damage*);

struct Motion
{
    struct Methods
    {
        void* reserved[7];
        bool (*IsStatic)(Motion*);
        void* gap[4];
        void (*EnableMotion)(Motion*, bool);
    }* methods;
};

static FORCEINLINE void ClearDamageState(Entity* self)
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
}
extern "C" void Fire_140D0D140(void*, Variant, void*, void*, float);

static FORCEINLINE Entity* Lookup(u32 handle)
{
    u32 index = _mm_cvtsi128_si32(_mm_cvtsi32_si128(handle));
    if (!ServerHandles::IsAssigned(handle))
        return nullptr;
    auto& slot = ServerHandles::g_EntInfoList_14241F1A8[u16(index)];
    return slot.serial == handle >> 16 ? reinterpret_cast<Entity*>(slot.entity) : nullptr;
}
}

// @decomp va=0x140d70600 size=346 symbol=NotifyEntityDeath_140D70600 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void NotifyEntityDeath_140D70600(Entity* self, Damage* damage)
{
    ClearDamageState(self);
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

// @decomp va=0x140ce7ef0 size=294 symbol=RemoveKilledEntity_140CE7EF0 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void RemoveKilledEntity_140CE7EF0(Entity* self, Damage* damage)
{
    if (Lookup(damage->source))
    {
        Entity* source = Lookup(damage->source);
        using Notify = void (*)(Entity*, Entity*, Damage*);
        (*reinterpret_cast<Notify**>(source))[0x218 / 8](source, self, damage);
    }
    ClearDamageState(self);
    if (self->lifeState != 2)
    {
        self->methods->ChangeLifeState(self, &self->lifeState);
        self->lifeState = 2;
    }
    if (self->notify && self->report)
        DamageOutput::DispatchScriptDamage_140BB4C90(nullptr, self, damage);
    Remove_140E37010(reinterpret_cast<byte*>(self) + 0x40);
}

// @decomp va=0x140df28f0 size=399 symbol=BreakEntity_140DF28F0 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void BreakEntity_140DF28F0(Entity* self, Damage* damage)
{
    auto& motion = *reinterpret_cast<Motion**>(reinterpret_cast<byte*>(self) + 0x3b8);
    if (motion && !motion->methods->IsStatic(motion))
    {
        motion->methods->EnableMotion(motion, true);
        using OnMotion = void (*)(Entity*, Damage*);
        (*reinterpret_cast<OnMotion**>(self))[0x588 / 8](self, damage);
    }
    auto inflictorHandle = *reinterpret_cast<u32*>(reinterpret_cast<byte*>(damage) + 0x28);
    auto* inflictor = ServerHandles::ResolveEntity<Entity>(inflictorHandle);
    Break_140DF2DB0(self, inflictor, damage);
    if (Lookup(damage->source))
    {
        Entity* source = Lookup(damage->source);
        using Notify = void (*)(Entity*, Entity*, Damage*);
        (*reinterpret_cast<Notify**>(source))[0x218 / 8](source, self, damage);
    }
    ClearDamageState(self);
    if (self->lifeState != 2)
    {
        self->methods->ChangeLifeState(self, &self->lifeState);
        self->lifeState = 2;
    }
    if (self->notify && self->report)
        DamageOutput::DispatchScriptDamage_140BB4C90(nullptr, self, damage);
    Remove_140E37010(reinterpret_cast<byte*>(self) + 0x40);
}
