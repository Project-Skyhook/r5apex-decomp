#include "tier0/index_bits.h"
// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast
#include "tier0/platform.h"
#include <float.h>

namespace
{
struct Entity
{
    byte reserved[0x12f3];
    bool enabled;
};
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
static_assert(offsetof(Entity, enabled) == 0x12f3, "Render state offset");
extern "C" Slot g_Slots_141F33F58[];
extern "C" volatile Handle g_Local_14172E9CC;
extern "C" int BaseFlags_140618EC0(Entity*);
extern "C" bool CheckPlayer_14066CE30(Entity*);
extern "C" float g_Value_14D433B50;
}

// @decomp va=0x140619060 symbol=GetEntityRenderFlags_140619060 status=cleaned name=GetEntityRenderFlags subsys=client_entities
extern "C" DECOMP_NOINLINE int GetEntityRenderFlags_140619060(Entity* self)
{
    int flags = BaseFlags_140618EC0(self);
    u32 handle;
    if (FLT_EPSILON > g_Value_14D433B50 || (handle = IndexOps::ThroughSimd(g_Local_14172E9CC.raw)) == ~0u)
        return flags;
    Slot& slot = g_Slots_141F33F58[u16(handle)];
    if (slot.serial == g_Local_14172E9CC.parts.serial)
    {
        Entity* player = slot.entity;
        if (player && self->enabled && !CheckPlayer_14066CE30(player))
            flags |= 2;
    }
    return flags;
}
