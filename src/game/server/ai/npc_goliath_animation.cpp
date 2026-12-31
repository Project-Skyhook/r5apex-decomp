// @decomp-ltcg
#include "game/server/entity_handle_lookup.h"

namespace GoliathAnimation
{
struct Globals { char pad[0x10]; float time; };
extern "C" Globals* gpGlobals_14D4EC368;
struct Entity
{
    char pad[0x22c0];
    float low, high;
    char gap[0x2754 - 0x22c8];
    int slot;
};
struct Handle
{
    unsigned value;
    Entity* Get() const
    {
        if (value == ~0u)
            return nullptr;
        const auto& entry = ServerHandles::g_EntInfoList_14241F1A8[value == ~0u ? 65535 : int(value & 65535)];
        return entry.serial == value >> 16 ? reinterpret_cast<Entity*>(entry.entity) : nullptr;
    }
};
struct Random
{
    struct Methods { void* pad[2]; float (*Uniform)(Random*, float, float); };
    Methods* methods;
};
struct NPC
{
    char pad[0x5ef4];
    float nextTime;
    char gap[0x69b8 - 0x5ef8];
    Handle target;
    float delay, elapsed, endTime, startTime;
};
struct Event
{
    unsigned short index, id;
    const char* options;
    char gap[8];
    unsigned flags;
};
static_assert(offsetof(NPC, target) == 0x69b8, "Weapon handle offset");
static_assert(offsetof(Entity, slot) == 0x2754, "Weapon slot offset");

extern "C" Random g_Random_14241D000;
extern "C" int Compare_140466D30(const char*, const char*);
extern "C" void Hand_140D713A0(NPC*, bool);
extern "C" bool Weapon_ResetCharge_Server_14100F020(Entity*);
extern "C" void UpdateWeaponSlot_140B53D70(NPC*, Entity*);
extern "C" void CBaseEntity_OnEquipWeapon(NPC*, int, Entity*);
extern "C" void StartAction_14100E950(Entity*);
extern "C" void HandleAnimEvent_140E9CCC0(NPC*, Event*, int);
}
using namespace GoliathAnimation;

// @decomp va=0x140d71820 symbol=HandleGoliathAnimEvent status=cleaned name=CNPC_Goliath::vfunc_288 subsys=server_and_world
extern "C" void HandleGoliathAnimEvent(NPC* self, Event* event, int layer)
{
    if (event->flags & 0x400)
    {
        switch (event->id)
        {
        case 111:
        {
            Entity* target = self->target.Get();
            CBaseEntity_OnEquipWeapon(self, target->slot, target);
            StartAction_14100E950(target);
            self->startTime = gpGlobals_14D4EC368->time;
            self->elapsed = 0;
            self->delay = g_Random_14241D000.methods->Uniform(&g_Random_14241D000, target->low, target->high);
            return;
        }
        case 112:
        {
            Entity* target = self->target.Get();
            Weapon_ResetCharge_Server_14100F020(target);
            UpdateWeaponSlot_140B53D70(self, target);
            self->startTime = 0;
            self->endTime = gpGlobals_14D4EC368->time;
            return;
        }
        case 114:
            for (int i = 0; i < 5; ++i)
                Hand_140D713A0(self, Compare_140466D30(event->options, "leftHand") == 0);
            self->nextTime = gpGlobals_14D4EC368->time + 0.5f;
            return;
        }
    }
    HandleAnimEvent_140E9CCC0(self, event, layer);
}
