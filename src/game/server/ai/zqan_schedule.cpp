// Server AI: selects a target-dependent schedule for an NPC.
#include "decomp_types.h"

namespace
{
struct Entry
{
    void* entity;
    unsigned serial;
    u8 pad[36];
};
extern "C" Entry g_Entities_14241F1A8[];

struct Actor
{
    struct Methods
    {
        void* pad[331];
        u8* (*GetTargetInfo)(Actor*);
    };
    Methods* methods;
    u8 prefix[0x5A08 - 8];
    void* primaryBehavior;
    u8 gap[0x5A34 - 0x5A10];
    u32 conditions;
};
}

// @decomp va=0x140ed9770 symbol=AI_SelectTargetSchedule_ED9770 status=cleaned subsys=ai_and_nav
extern "C" DECOMP_NOINLINE int AI_SelectTargetSchedule_ED9770(Actor* self)
{
    if (self->primaryBehavior)
        return 0;
    if (u8(self->conditions >> 20) & 1)
        return 0;
    if (u8(self->conditions >> 22) & 1)
        return 0;
    auto* info = self->methods->GetTargetInfo(self);
    const u32 handle = *reinterpret_cast<u32*>(info + 0x44);
    if (handle == ~0u)
        return 0;
    const Entry& entry = g_Entities_14241F1A8[u16(handle)];
    if (entry.serial != (handle >> 16) || !entry.entity)
        return 0;
    return 36;
}
