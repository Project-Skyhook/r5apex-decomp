// @decomp-ltcg
#include "tier0/platform.h"

namespace
{
struct Entity
{
    byte pad[0x2ec];
    float changeTime;
    byte pad1[0x320 - 0x2f0];
    int state;
    u32 handle;
    byte pad2[0x340 - 0x328];
    byte lock[0x40];
    bool pending;
    byte pad3[0x742 - 0x381];
    u16 slot;
};
struct Globals { byte pad[16]; float time; };
struct RenderList
{
    struct Slot { void* entity; int reserved; u32 flags; };
    byte pad[0x1038];
    u64 bits[128];
    byte pad2[0x2c38 - 0x1438];
    Slot slots[8192];
};
extern "C" Globals* g_Globals_14171F448;
extern "C" RenderList g_RenderList_16434FF20;
extern "C" void (*Acquire_141296960)(void*);
extern "C" void (*Release_141296968)(void*);
extern "C" void ReleaseHandle_1408AD630(u32*);
}

// @decomp va=0x140619cd0 symbol=SetRenderState_140619CD0 status=cleaned name=SetRenderState subsys=client_entities
extern "C" DECOMP_NOINLINE void SetRenderState_140619CD0(Entity* self, int state)
{
    self->state = state;
    self->changeTime = g_Globals_14171F448->time;
    self->pending = false;
    Acquire_141296960(self->lock);
    ReleaseHandle_1408AD630(&self->handle);
    Release_141296968(self->lock);
    auto& list = g_RenderList_16434FF20;
    u32 index = self->slot;
    if (!state)
    {
        if (list.slots[index].entity)
            list.bits[index >> 6] &= ~(u64(1) << (index & 63));
    }
    else if (list.slots[index].entity && !(list.slots[index].flags & 0x400000))
        list.bits[index >> 6] |= u64(1) << (index & 63);
}
