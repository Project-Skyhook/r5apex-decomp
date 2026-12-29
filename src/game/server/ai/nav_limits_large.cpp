// Server AI slot release and jump limit check helpers.
#include "tier0/platform.h"
#include <immintrin.h>

namespace NavigationQueries
{
struct Vector { float x, y, z; };
struct Slot { u8 pad[0x84]; float expires; u64 owner; };
struct Slots { u8 pad[0x1068]; int count; Slot** entries; };
struct Context { u8 pad[0x38]; Slots* slots; };
struct Entity
{
    u8 base[0x5c28];
    Context* context;
    u8 pad[0x5dec - 0x5c30];
    int state, slot;
    u8 pad5[0x5e88 - 0x5df4];
    u64 handle;
};
struct Globals { u8 base[0x10]; float time; };
extern Globals* globals_14D4EC368;
extern Slot fallback_1427C0300;
extern void Reset_140EC8B00(Entity*, float);
}
using namespace NavigationQueries;

// @decomp va=0x140ec8d90 symbol=AI_ReleaseSlot_140EC8D90 status=cleaned name=AI_ReleaseSlot subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void AI_ReleaseSlot_140EC8D90(Entity* self, float delay)
{
    int index = self->slot;
    if (index == -1)
        return;
    Slots* slots = self->context->slots;
    Slot* slot;
    if (index >= 0 && index < slots->count)
        slot = slots->entries[index];
    else if (!slots->count)
        slot = &fallback_1427C0300;
    else
        slot = slots->entries[0];
    slot->expires = globals_14D4EC368->time + delay;
    self->slot = -1;
    self->state = 0;
    if (slot->owner == self->handle)
        Reset_140EC8B00(self, 0.0f);
}

// @decomp va=0x140ec3870 symbol=AI_CheckJumpLimits_140EC3870 status=cleaned name=AI_CheckJumpLimits subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool AI_CheckJumpLimits_140EC3870(Entity*, const Vector& start, const Vector& apex,
    const Vector& end, float rise, float drop, float distance)
{
    if (end.z - start.z > rise + 0.1)
        return false;
    if (start.z - end.z > drop + 0.1)
        return false;
    if (apex.z - start.z > rise * 1.25)
        return false;
    float x = start.x - end.x;
    float y = start.y - end.y;
    float z = start.z - end.z;
    float length = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(x*x + y*y + z*z)));
    return !(length > distance + 0.1);
}
