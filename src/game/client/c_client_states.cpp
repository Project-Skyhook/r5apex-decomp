// @decomp-ltcg
// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include "networksystem/client_state_copy.h"
#include <cstring>

namespace
{
using NetworkState::State;
using NetworkState::Block;

static DECOMP_NOINLINE void CopyState_1402D01D0(State* __restrict dst, const State* src)
#include "networksystem/client_state_copy.inl"

struct ClientStates
{
    byte reserved[0xc0];
    State* current;
    State* next;
    State* latest;
};
}

// @decomp va=0x14061b670 symbol=RefreshClientStates_14061B670 status=cleaned name=RefreshClientStates subsys=client_entities
extern "C" DECOMP_NOINLINE bool RefreshClientStates_14061B670(ClientStates* self)
{
    bool changed = false;
    if (!self->next->time || self->next->time != self->current->time)
    {
        changed = true;
        CopyState_1402D01D0(self->current, self->next);
    }
    if (!self->latest->time || self->latest->time != self->next->time)
    {
        CopyState_1402D01D0(self->next, self->latest);
        return true;
    }
    return changed;
}

namespace
{
struct PlayerStates : ClientStates
{
    byte pad[0xf0 - 0xd8];
    float origin[3];
    bool dirty;
    byte pad2[0x1428 - 0xfd];
    bool blocked;
    unsigned mode;
    byte gap[0x14dc - 0x1430];
    unsigned secondary;
    byte pad3[0x151c - 0x14e0];
    bool disabled;
    byte pad4[0x152b - 0x151d];
    bool updated;
    bool active;
};
}

// @decomp va=0x140896bf0 symbol=RefreshPlayerStates_140896BF0 status=cleaned name=RefreshPlayerStates subsys=client_entities
extern "C" DECOMP_NOINLINE bool RefreshPlayerStates_140896BF0(PlayerStates* self)
{
    bool changed = false;
    if (!self->next->time || self->next->time != self->current->time)
    {
        changed = true;
        CopyState_1402D01D0(self->current, self->next);
    }
    if (!self->latest->time || self->latest->time != self->next->time)
    {
        changed = true;
        CopyState_1402D01D0(self->next, self->latest);
    }
    if (!self->active)
        return changed;
    bool position = [&]()
    {
        if (self->blocked)
            return false;
        if (self->disabled)
            return false;
        return self->mode - 1 <= 4;
    }();
    bool secondary = [&]()
    {
        if (self->blocked)
            return false;
        if (self->disabled)
            return false;
        return self->secondary - 1 <= 3;
    }();
    if (!position && !secondary)
        return changed;
    if (position)
    {
        const byte* source = self->latest->header;
        for (int i = 0; i < 3; ++i)
            memcpy(&self->origin[i], source + 4 * i, 4);
        self->dirty = false;
    }
    if (secondary)
    {
        const byte* source = self->latest->header + 12;
        byte* target = self->next->header + 12;
        for (int i = 0; i < 3; ++i)
            memcpy(target + 4 * i, source + 4 * i, 4);
    }
    self->updated = true;
    return true;
}
