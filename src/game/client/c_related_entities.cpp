#include <intrin.h>
#include "game/shared/entity_handle.h"

namespace
{
struct EntSlot
{
    u8* ent;
    u32 serial;
    u8 pad[0x14];
};
extern "C" EntSlot g_entList_141f33f58[];

template<bool PreserveHandle = false>
static FORCEINLINE u8* ResolveClientHandle(u32 h)
{
    if (PreserveHandle ? !EntityHandles::IsAssigned(h) : h == 0xffffffffu)
        return nullptr;
    EntSlot* e = &g_entList_141f33f58[static_cast<u16>(h)];
    return (e->serial == (h >> 16)) ? e->ent : nullptr;
}
}

extern "C" void BaseUpdate_140617DC0(u8*);

static FORCEINLINE void UpdateLinked(u32 handle)
{
    if (ResolveClientHandle(handle))
    {
        u8* entity = ResolveClientHandle(handle);
        using Update = void (*)(u8*);
        (*reinterpret_cast<Update**>(entity))[0x328 / 8](entity);
    }
}

// @decomp va=0x140681230 symbol=UpdateRelatedEntities_140681230 status=cleaned name=UpdateRelatedEntities subsys=client_entities
extern "C" DECOMP_NOINLINE void UpdateRelatedEntities_140681230(u8* self)
{
    BaseUpdate_140617DC0(self);
    UpdateLinked(*reinterpret_cast<u32*>(self + 0x3138));
    UpdateLinked(*reinterpret_cast<u32*>(self + 0x313c));
    UpdateLinked(*reinterpret_cast<u32*>(self + 0x2f40));
}
