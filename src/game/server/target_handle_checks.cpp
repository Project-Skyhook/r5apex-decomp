#include "game/server/entity_slot_handle.h"

namespace
{
struct Globals
{
    byte pad[0x10];
    float time;
};
extern "C" Globals* g_pGlobals_14D4EC368;
static FORCEINLINE u8* Resolve(u32 handle)
{
    if (!ServerHandles::IsAssigned(handle))
        return nullptr;
    return ServerHandles::g_EntInfoList_14241F1A8[u16(handle)].serial == (handle >> 16)
        ? ServerHandles::g_EntInfoList_14241F1A8[u16(handle)].entity : nullptr;
}

struct FollowBehavior
{
    byte pad[0x50];
    u32 target;
    byte pad2[0x9e - 0x54];
    bool waiting;
    byte pad3[0xcc - 0x9f];
    float waitTime;
    bool waitActive;
};
}

// @decomp va=0x140ee3a00 symbol=FollowBehavior_CheckTarget_140EE3A00 status=cleaned name=CAI_FollowBehavior::vfunc_37 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool FollowBehavior_CheckTarget_140EE3A00(FollowBehavior* self)
{
    if (!Resolve(self->target))
        return false;
    if (self->waiting && self->waitActive)
    {
        double elapsed = static_cast<double>(g_pGlobals_14D4EC368->time - self->waitTime);
        if (!(elapsed > -0.001))
            return false;
    }
    self->waiting = false;
    return true;
}

namespace
{
struct Owner
{
    byte pad[0x67d4];
    ServerHandles::SlotHandle target;
};
struct Target
{
    struct Methods
    {
        void* pad[0x310 / 8];
        bool (*IsValid)(Target*);
    }* methods;
    byte pad[0xb1c - 8];
    int state;
};
extern "C" void* TargetCheck_140FD89F0(void*);
}

// @decomp va=0x140bf5530 symbol=Target_CheckState1_140BF5530 status=cleaned subsys=particles
extern "C" DECOMP_NOINLINE bool Target_CheckState1_140BF5530(Owner* self)
{
    auto* target = Resolve(self->target.index);
    if (target && TargetCheck_140FD89F0(target))
    {
        auto* entity = reinterpret_cast<Target*>(self->target.Resolve());
        if (entity->methods->IsValid(entity))
            return entity->state == 1;
    }
    return false;
}
