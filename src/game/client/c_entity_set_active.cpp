#include "tier0/pointer_bits.h"
// @decomp va=0x14061e5f0 symbol=Entity_SetActive_14061E5F0 status=cleaned subsys=client_entities
#include "tier0/platform.h"

namespace
{
struct Definition
{
    u8 pad[0x1aa];
    bool follow;
};
struct Effect
{
    u8 pad[0x98];
    Definition* definition;
};
struct Record
{
    u8 pad[0x20];
    Effect* effect;
};
struct Entity
{
    struct Methods
    {
        void* pad[0x328 / 8];
        void (*Refresh)(Entity*);
    }* methods;
    u8 pad08[0x503 - 0x08];
    bool active;
    u8 pad504[0x830 - 0x504];
    Record* records;
    u8 pad838[0x848 - 0x838];
    int count;
    int unused;
    int frame;
};
struct Globals
{
    u8 pad[8];
    int frame;
};
extern "C" Globals* g_Globals_14171F448;
extern "C" void SetEffectState_140B19220(Effect*, bool);
} // namespace

extern "C" DECOMP_NOINLINE void Entity_SetActive_14061E5F0(Entity* self, bool active)
{
    self->active = active;
    PointerOps::ThroughSimd(self->methods)->Refresh(self);
    self->frame = g_Globals_14171F448->frame;
    int count = self->count;
    for (int i = 0; i < count; ++i)
    {
        Effect* effect = self->records[i].effect;
        if (effect && (!effect->definition || effect->definition->follow))
            SetEffectState_140B19220(effect, active);
    }
}
