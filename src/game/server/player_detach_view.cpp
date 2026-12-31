#include "game/server/entity_slot_handle.h"
#include "mathlib/vector.h"

namespace
{
struct Notifier
{
    struct Methods
    {
        void (*Changed)(Notifier*, ServerHandles::SlotHandle*);
    }* methods;
};
struct Player
{
    byte pad[0x5e60];
    Vector previous;
    byte pad5e6c[0x6888 - 0x5e6c];
    Notifier notify;
    ServerHandles::SlotHandle attachment;
    byte pad6894[0x68c0 - 0x6894];
    s32 state;
};
extern "C" void ComputeRestoredView_140BF6D60(Player*, Vector*, const Vector*);
extern "C" void AdvanceRingTick_140DC5410(Player*);
extern "C" void ResetServerView_140DB8B50(Player*);
extern "C" void SetServerView_140DB85C0(Player*, const Vector&);
}

// @decomp va=0x140dc5320 symbol=PlayerDetachView_140DC5320 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void PlayerDetachView_140DC5320(Player* self)
{
    const auto attachment = self->attachment;
    if (attachment.index == ~0u)
        return;
    bool reset;
    if (attachment.Resolve<false>())
        reset = self->state > 0;
    else
        reset = false;
    {
        Vector angles;
        ComputeRestoredView_140BF6D60(self, &angles, &self->previous);
        if (self->attachment.Resolve<false>())
        {
            self->notify.methods->Changed(&self->notify, &self->attachment);
            self->attachment.index = ~0u;
        }
        AdvanceRingTick_140DC5410(self);
        if (reset)
            goto resetView;
        return SetServerView_140DB85C0(self, angles);
    }
resetView:
    return ResetServerView_140DB8B50(self);
}
