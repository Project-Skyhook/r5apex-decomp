#include "tier0/pointer_bits.h"
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Actor
{
    struct Methods
    {
        void* pad[223];
        void (*Changed)(Actor*, u32*);
    };
    Methods* methods;
    u8 pad[0x234 - 8];
    u32 flags;
    u8 gap[0x5C28 - 0x238];
    void* navigator;

    void SetFlags(u32 value)
    {
        _ReadWriteBarrier();
        if (flags != value)
        {
            methods->Changed(this, &flags);
            flags = value;
        }
    }
};

extern "C" void AI_SetNavMode_140F11590(void*, int);
extern "C" void CAI_BaseNPC_OnPostSpawn_B5(Actor*);
}

// @decomp va=0x140ec3620 symbol=AI_PostSpawn_EC3620 status=cleaned subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void AI_PostSpawn_EC3620(Actor* self)
{
    auto* actor = PointerOps::ThroughCarry(self);
    AI_SetNavMode_140F11590(self->navigator, 2);
    actor = PointerOps::ThroughSimd(actor);
    u32 next = actor->flags | 0x400;
    self->SetFlags(next);
    CAI_BaseNPC_OnPostSpawn_B5(self);
}
