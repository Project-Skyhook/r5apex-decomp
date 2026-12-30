#include "tier0/platform.h"

namespace
{
struct Schedule
{
    s32 id;
    u32 mask[2];

    FORCEINLINE bool Interrupts(s32 bit) const
    {
        return (mask[bit >> 5] >> (bit & 31)) & 1;
    }
};

struct FollowNPC
{
    u8        base[0x5980];
    Schedule* current;
    u8        pad[0x5a40 - 0x5988];
    u32       interrupts[3];
    u8        reserved[0x20];
    s32       state;

    bool IsSchedule(s32 id) const
    {
        if (!current)
            return false;
        return current->id == id;
    }

    bool OutsideRange() const
    {
        return static_cast<u32>(current ? current->id : 0) - 115u > 10u;
    }

    bool HasInterrupt(s32 bit) const
    {
        return current == nullptr ? false : current->Interrupts(bit);
    }

    bool IsIdle() const
    {
        if (!current)
            return false;
        switch (current->id)
        {
        case 4:
        case 5:
        case 8:
        case 18:
            return true;
        default:
            return false;
        }
    }
};

struct FollowBehavior
{
    void*      vtbl;
    FollowNPC* owner;
};
}

// @decomp va=0x140ee7e80 symbol=CAI_FollowBehavior_vfunc_20 status=cleaned name=CAI_FollowBehavior::vfunc_20 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void CAI_FollowBehavior_vfunc_20(FollowBehavior* self)
{
    FollowNPC* npc = self->owner;
    bool move = npc->IsSchedule(29);
    bool first = npc->IsSchedule(58);
    bool second = npc->IsSchedule(59);
    bool following = first || second;
    if (npc->HasInterrupt(50) || npc->HasInterrupt(2) ||
        first || second || move || npc->IsSchedule(12) || npc->IsIdle())
    {
        if (!following)
            self->owner->interrupts[2] |= 0x100;
        if (!move && !first && !second)
            self->owner->interrupts[2] |= 0x400;
    }
    npc = self->owner;
    if (npc->state == 3 && !npc->OutsideRange())
        npc->interrupts[0] &= ~0x8000u;
}
