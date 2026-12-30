// @decomp-flags /fp:precise
#include "tier0/platform.h"

namespace
{
struct Entity
{
    u8 pad00[0x128];
    float vector[3];
    u8 pad134[0x502 - 0x134];
    bool active;
    u8 pad503[0x1440 - 0x503];
    volatile bool dirty;
    u8 pad1441[0x14f4 - 0x1441];
    s32 state;
};
extern "C" float g_ResetVector_167215070[3];
extern "C" void Refresh_14088E9C0(Entity*);
}

// @decomp va=0x14088fd30 symbol=ResetEntityState_14088FD30 status=cleaned name=ResetEntityState subsys=client_entities
extern "C" DECOMP_NOINLINE void ResetEntityState_14088FD30(Entity* self)
{
    if (g_ResetVector_167215070[0] != self->vector[0] ||
        g_ResetVector_167215070[1] != self->vector[1] ||
        g_ResetVector_167215070[2] != self->vector[2])
    {
        self->vector[0] = g_ResetVector_167215070[0];
        self->vector[1] = g_ResetVector_167215070[1];
        self->vector[2] = g_ResetVector_167215070[2];
    }
    if (self->dirty)
    {
        self->state = 0;
        Refresh_14088E9C0(self);
        if (self->dirty)
            return;
    }
    self->active = false;
}
