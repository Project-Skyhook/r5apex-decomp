// @decomp-remove-flag /fp:fast
// @decomp-flags /fp:precise
#include "tier0/platform.h"

namespace
{
struct GlobalVars
{
    u8              pad_00[0x10];
    float           curtime;    // +0x10
    u8              pad_14[0x1c];
    float           frametime;  // +0x30
    u8              pad_34[0x0c];
    s32             tickcount;  // +0x40
    float           ticktime;   // +0x44
};

struct ThinkContext
{
    u8 pad[0x18];
    int tick;
    int reserved;
};

struct ThinkOwner
{
    u8 pad[0x98];
    ThinkContext* contexts;
    u8 gap[0xc4 - 0xa0];
    int nextTick;
    u8 reserved[0x230 - 0xc8];
    u32 flags;
};
}

extern "C" GlobalVars* g_pGlobals_14d4ec368;
extern "C" void  Timer_Fire_140bcecb0(GlobalVars* globals, s32 tick, void* entity, float fireTime, s32 nextTick);
extern "C" void  Timer_Set_140b5cec0(void* self, float val, s32 flag);
extern "C" void  Timer_Sync_140b5d0b0(void* self, bool active);
extern "C" void  Anim_SetTimeTicks(u8* self, s32 slot, float curtime);

// @decomp va=0x140bcefd0 symbol=Timer_DispatchSlot_140BCEFD0 status=cleaned name=sub_140bcefd0 subsys=particles
extern "C" DECOMP_NOINLINE bool Timer_DispatchSlot_140BCEFD0(ThinkOwner* self, s32 slot, void (*cb)(void*))
{
    s32 tick;
    if (slot < 0)
        tick = self->nextTick;
    else
        tick = self->contexts[slot].tick;

    GlobalVars* g;
    if (tick > 0 && tick <= (g = g_pGlobals_14d4ec368)->tickcount)
    {
        float fireTime = tick * g->ticktime;
        if (g->curtime > fireTime)
            fireTime = g->curtime;
        Timer_Fire_140bcecb0(g, g->tickcount, self, fireTime, self->nextTick);
        if (slot < 0)
            Timer_Set_140b5cec0(self, -1.0f, 0);
        else
            self->contexts[slot].tick = -1;
        Timer_Sync_140b5d0b0(self, false);
        if (cb)
            cb(self);
        Anim_SetTimeTicks(reinterpret_cast<u8*>(self), slot, g_pGlobals_14d4ec368->curtime);
        return (self->flags & 1) == 0;
    }
    return true;
}
