// Server update group.
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"

namespace ServerEvents
{
struct Entry
{
    unsigned id;
    float remaining;
    float decay;
    unsigned flags;
    unsigned priority;
};

struct Group
{
    Entry entries[10];
    s64 count;
    unsigned flags;
    unsigned previous;
    unsigned highest;
    int event;
};

struct State
{
    Group groups[30];
    byte pad[0x1a48 - 30 * sizeof(Group)];
    bool dirty;
};
extern float elapsed_165D2CB8C;
}
using namespace ServerEvents;

// @decomp va=0x140e218d0 symbol=UpdateGroup_140E218D0 status=cleaned name=UpdateGroup subsys=server_and_world
extern "C" DECOMP_NOINLINE void UpdateGroup_140E218D0(State* self, int index)
{
    auto& group = self->groups[index];
    bool wasActive = (group.flags & 0x8000) != 0;
    group.flags = 0;
    group.highest = 0;
    group.event = -1;
    unsigned active = 0;
    for (s64 i = group.count; i > 0;)
    {
        auto& entry = group.entries[--i];
        entry.remaining -= elapsed_165D2CB8C * entry.decay;
        if (entry.remaining < 0.001f)
        {
            if (group.count > 0)
            {
                if (i != group.count - 1)
                    entry = group.entries[group.count - 1];
                --group.count;
            }
        }
        else if (entry.flags & 0x8000)
        {
            group.flags |= entry.flags;
            unsigned highest = static_cast<volatile Group&>(group).highest;
            unsigned priority = static_cast<volatile Entry&>(entry).priority;
            group.highest = priority < highest ? highest : priority;
            ++active;
        }
    }
    if ((group.flags & 0x38) == 0x38)
        group.flags |= 0x40;
    if (active)
    {
        if (active > 1)
            group.flags |= 1;
        if (group.previous && group.highest != group.previous)
        {
            group.event = 78;
            self->dirty = true;
        }
        else if (group.flags & 0x10000)
        {
            group.event = 77;
            self->dirty = true;
        }
    }
    else if (wasActive)
    {
        group.event = 79;
        self->dirty = true;
    }
}
