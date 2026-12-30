#include "tier0/pointer_bits.h"
// @decomp-remove-flags /Ob2
// @decomp-flags /Ob1 /fp:precise
#include "mathlib/vector.h"
#include "tier1/utlvector.h"
#include <stddef.h>
#include "game/server/entity_handle_lookup.h"

namespace
{
using namespace ServerHandles;
struct Globals
{
    byte pad[0x10];
    float curtime;
    byte pad14[0x1c];
    float interval;
};
struct Physics
{
    struct Methods
    {
        void* reserved[0x140 / 8];
        void (*SetVelocity)(Physics*, Vector*, int);
    }* methods;
};

struct Entity
{
    struct Methods
    {
        void* reserved[0x540 / 8];
        Vector* (*GetPosition)(Entity*, Vector*);
    }* methods;
    byte base[0x230 - 8];
    u32 flags;
    byte pad234[0x3b8 - 0x234];
    Physics* physics;
    byte pad3c0[0x3dc - 0x3c0];
    Vector velocity;
};

struct Trigger
{
    byte base[0xc88];
    CUtlVector<u32> handles;
};
static_assert(offsetof(Trigger, handles) == 0xc88, "Touch list offset");
static_assert(offsetof(Entity, velocity) == 0x3dc, "Velocity offset");
static_assert(offsetof(Entity, physics) == 0x3b8, "Physics object offset");
extern "C" Globals* gpGlobals_14D4EC368;
extern "C" void SetNextThink_140B5CEC0(void*, float, const char*);
extern "C" void UpdateAbsVel_140D00F10(Entity*);
extern "C" void PushApply_140C3A550(Trigger*, Entity*, Vector*, float, Vector*, bool);
extern "C" void SetAbsVel_140D01D90(Entity*, Vector*);
}

// @decomp va=0x140e363d0 symbol=TriggerPush_TouchAll_140E363D0 status=cleaned name=TriggerPush::TouchAll subsys=server_and_world
extern "C" DECOMP_NOINLINE void TriggerPush_TouchAll_140E363D0(Trigger* self)
{
    if (self->handles.Count() == 0)
        return;
    for (s32 i = 0; i < self->handles.Count(); ++i)
    {
        u32 h = self->handles[i];
        Entity* ent = nullptr;
        if (h != 0xffffffffu)
        {
            Entry* info = &g_EntInfoList_14241F1A8[static_cast<u16>(h)];
            if (PointerOps::ThroughSimd(info)->serial == (h >> 16))
                ent = reinterpret_cast<Entity*>(info->entity);
        }
        if (!ent)
            continue;
        if (u8(ent->flags >> 12) & 1)
            UpdateAbsVel_140D00F10(ent);
        Vector vel = ent->velocity;
        Vector pos;
        Vector* pPos = PointerOps::ThroughSimd(ent->methods->GetPosition(ent, &pos));
        PushApply_140C3A550(self, ent, pPos, gpGlobals_14D4EC368->interval, &vel, true);
        SetAbsVel_140D01D90(ent, &vel);
        if (Physics* phys = ent->physics)
            phys->methods->SetVelocity(phys, &vel, 0);
    }
    SetNextThink_140B5CEC0(self, gpGlobals_14D4EC368->curtime, nullptr);
}
