#include "game/client/entity_handle_lookup.h"

namespace
{
struct Owner
{
    byte reserved[0x118];
    u32 handle;
};

struct Entity
{
    struct Methods
    {
        void* reserved[0x110 / sizeof(void*)];
        void* (*dispatch)(Entity*);
    }* methods;
};

static FORCEINLINE Entity* Resolve(const u32& handle)
{
    if (handle == ~0u)
        return nullptr;
    const auto& slot = ClientHandles::g_ClientEntList_141F33F58[u16(handle)];
    if (slot.serial == handle >> 16)
        return reinterpret_cast<Entity*>(slot.entity);
    return nullptr;
}

static FORCEINLINE void* Dispatch(Owner* self)
{
    if (!Resolve(self->handle))
        return nullptr;
    Entity* entity = Resolve(self->handle);
    return entity->methods->dispatch(entity);
}
}

// @decomp va=0x1405a9b00 size=71 status=cleaned symbol=EntityHandle_Dispatch110
extern "C" DECOMP_NOINLINE void* EntityHandle_Dispatch110(Owner* self)
{
    return Dispatch(self);
}
