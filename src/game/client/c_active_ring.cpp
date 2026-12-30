// @decomp-flags /fp:precise
#include "mathlib/vector.h"
#include <intrin.h>
#include <cfloat>

namespace
{
struct Entity
{
    byte reserved[0x730];
    bool ignoreTime;
    byte gap[0x1790 - 0x731];
    float start, end;
    byte gap2[0x1b68 - 0x1798];
    Vector2D position;
};
struct Ring
{
    byte reserved[0xa40];
    bool active;
    Vector2D center;
};
struct Globals { byte reserved[0x28]; float time; };
extern "C" Globals* g_Globals_14171F448;
extern "C" Ring* g_Ring_168160A78;
extern "C" float GetRadius_1408AF9E0(float);
struct Slot
{
    Entity* entity;
    u32 serial;
    byte reserved[20];
};
union Handle
{
    u32 raw;
    struct { u16 index; u16 serial; } parts;
};
extern "C" Slot g_Slots_141F33F58[];
extern "C" volatile Handle g_Local_14172E9CC;

static FORCEINLINE Entity* Resolve(const volatile Handle& source)
{
    const u32 handle = source.raw;
    if (handle == ~0u)
        return nullptr;
    Slot& slot = g_Slots_141F33F58[u16(handle)];
    return slot.serial == source.parts.serial ? slot.entity : nullptr;
}
}

// Active rings are queried with the local player available.
// @decomp va=0x140765e70 symbol=OutsideActiveRing_140765E70 status=cleaned name=OutsideActiveRing subsys=client_entities
extern "C" DECOMP_NOINLINE bool OutsideActiveRing_140765E70()
{
    Ring* ring = g_Ring_168160A78;
    if (!ring->active)
        return false;
    Entity* player = Resolve(g_Local_14172E9CC);
    Globals* globals = g_Globals_14171F448;
    if (!player->ignoreTime && globals->time >= player->start && player->end >= globals->time)
        return false;
    float dx = player->position.x - ring->center.x;
    float dy = player->position.y - ring->center.y;
    float distance = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(dy * dy + dx * dx)));
    return GetRadius_1408AF9E0(globals->time) - distance < -FLT_EPSILON;
}
