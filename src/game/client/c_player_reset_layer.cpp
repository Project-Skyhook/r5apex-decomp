#include "tier0/platform.h"
#include "tier0/index_bits.h"
#include "tier0/pointer_bits.h"

namespace
{
struct Slot
{
    s32* values;
    s32 index;
    byte pad0C[12];
};

struct Entries
{
    byte pad00[0x1310];
    Slot slots[9];
    byte pad13E8[0x1424 - 0x13E8];
    bool present[9];
};

struct ClientState
{
    byte pad00[0x1C0];
    Entries* entries;
};

struct ClientPlayer
{
    byte pad00[0x24F8];
    // Six banks of eight layers, indexed from one.
    u32 data[1 + 6 * 8];
    u32 active;
    byte pad25C0[0x3068 - 0x25C0];
    ClientState* state;
};

extern "C" void ResetClientEntry_14091E100(ClientState*, int);
}

// @decomp va=0x1408700b0 symbol=ResetLayer_1408700B0 status=cleaned name=ResetLayer subsys=client_entities
extern "C" DECOMP_NOINLINE void ResetLayer_1408700B0(ClientPlayer* self, s32 idx)
{
    self = PointerOps::ThroughCarry(self);
    ClientState* state = PointerOps::ThroughSimd(self->state);
    if (!state)
        return;
    Entries* entries = state->entries;
    if (PointerOps::ThroughSimd(entries)->present[idx])
    {
        const Slot& slot = entries->slots[idx];
        if (slot.values[slot.index + 0x1508 / 4] < 9)
            ResetClientEntry_14091E100(state, idx);
    }

    // Slot zero has no per-layer values or active bit.
    if (idx >= 1)
    {
        u32 mask;
        _addcarry_u32(0, ~(1u << (idx - 1)), 0, &mask);
        self->data[0 * 8 + idx] = 0;
        self->data[1 * 8 + idx] = 0;
        self->data[2 * 8 + idx] = 0;
        self->data[3 * 8 + idx] = 0;
        self->active &= mask;
        _ReadWriteBarrier();
        self->data[4 * 8 + idx] = 0;
        idx = IndexOps::ThroughSimd(idx);
        self->data[5 * 8 + idx] = 0;
    }
}
