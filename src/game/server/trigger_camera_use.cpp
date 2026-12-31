#include "game/server/entity_slot_handle.h"
#include <intrin.h>

namespace
{

struct CameraActivator
{
    u8 reserved[8];
    ServerHandles::SlotHandle handle;
};
struct TriggerCamera
{
    struct Methods
    {
        void* reserved[0x898 / 8];
        void (*Enable)(TriggerCamera*);
        void (*Disable)(TriggerCamera*);
    }* methods;
    u8 reserved0[0xb10 - 8];
    ServerHandles::SlotHandle activator;
    u8 reserved1[0xb48 - 0xb14];
    int active;
};
}

// @decomp va=0x140e2ca90 size=100 status=cleaned symbol=TriggerCamera_Use_140E2CA90 name=TriggerCamera_Use subsys=server_and_world
extern "C" DECOMP_NOINLINE void TriggerCamera_Use_140E2CA90(TriggerCamera* self, const CameraActivator* other, int, int mode, u32 flags)
{
    if (!(flags & 1u))
        return;
    const int active = self->active;
    if (mode == 2 || mode == 3)
        goto apply;
    if (active)
    {
        if (mode == 1)
            return;
        goto apply;
    }
    if (mode == 0)
        return;
apply:
    _ReadWriteBarrier();
    if (active)
        return self->methods->Disable(self);
    self->activator.index = other ? other->handle.index : ~0u;
    self->methods->Enable(self);
}
