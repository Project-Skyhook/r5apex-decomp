#include "game/client/entity_root_parent.h"

namespace
{
static FORCEINLINE u8* ResolveAttachment(u32 handle)
{
    if (handle == 0xffffffffu)
        return nullptr;
    EntSlot& slot = g_entList_141f33f58[static_cast<u16>(handle)];
    return slot.serial == (handle >> 16) ? slot.ent : nullptr;
}
}

// @decomp va=0x140905390 symbol=GetClientValueFraction_140905390 status=cleaned name=GetClientValueFraction subsys=client_entities
extern "C" DECOMP_NOINLINE float GetClientValueFraction_140905390(u8* entity)
{
    if (!entity)
        return 0.f;
    using Query = bool (*)(u8*);
    if ((*reinterpret_cast<Query**>(entity))[0x5f0 / 8](entity))
        entity = ResolveAttachment(*reinterpret_cast<u32*>(entity + 0x1300));
    float result;
    _ReadWriteBarrier();
    if (entity && *reinterpret_cast<int*>(entity + 0x1694) > 0)
        result = float(*reinterpret_cast<int*>(entity + 0x1690)) / float(*reinterpret_cast<int*>(entity + 0x1694));
    else
        result = 0.f;
    return result;
}
