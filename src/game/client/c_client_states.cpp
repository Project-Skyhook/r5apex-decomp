// @decomp-ltcg
// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include "networksystem/client_state_copy.h"

namespace
{
using NetworkState::State;
using NetworkState::Block;

static DECOMP_NOINLINE void CopyState_1402D01D0(State* dst, const State* src)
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
