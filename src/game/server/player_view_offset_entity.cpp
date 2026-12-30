// @decomp-flags /fp:precise
#include "game/server/entity_handle_lookup.h"
#include <intrin.h>

namespace
{
struct Entity
{
    void** methods;
    unsigned handle;
};

struct ViewOffset
{
    struct Methods
    {
        void (*Changed)(ViewOffset*, void*);
    }* methods;
    unsigned handle;
    float blendIn;
    float blendOut;
    bool active;

    FORCEINLINE Entity* Get() const
    {
        unsigned h = handle;
        if (h == ~0u)
            return nullptr;
        auto* entry = &ServerHandles::g_EntInfoList_14241F1A8[static_cast<u16>(h)];
        return entry->serial == h >> 16 ? reinterpret_cast<Entity*>(entry->entity) : nullptr;
    }

    FORCEINLINE void Changed(void* field)
    {
        methods->Changed(this, field);
    }
};

struct Player
{
    byte pad[0x6870];
    ViewOffset view;
};
}

// @decomp va=0x140bf55e0 symbol=Player_SetViewOffsetEntity_140BF55E0 status=cleaned name=Player_SetViewOffsetEntity subsys=particles
extern "C" DECOMP_NOINLINE void Player_SetViewOffsetEntity_140BF55E0(Player* self, Entity* entity)
{
    if (self->view.Get() != entity)
    {
        self->view.Changed(&self->view.handle);
        if (entity)
            self->view.handle = entity->handle;
        else
            self->view.handle = ~0u;
    }
    if (self->view.blendIn != 0.3f)
    {
        self->view.Changed(&self->view.blendIn);
        self->view.blendIn = 0.3f;
    }
    self = reinterpret_cast<Player*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(self))));
    if (self->view.blendOut != 0.3f)
    {
        self->view.Changed(&self->view.blendOut);
        self->view.blendOut = 0.3f;
    }
    if (self->view.active)
    {
        self->view.Changed(&self->view.active);
        self->view.active = false;
    }
}
