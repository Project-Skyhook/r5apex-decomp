#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client state helper: clears all eight fixed entity slot entries.
// ---------------------------------------------------------------------------

namespace ClientSlotReset
{
struct Item
{
    u64 first, second;
    u8 pad[0x7c];
    int count;
    FORCEINLINE void Clear() { first = 0; second = 0; count = 0; }
    u8 gap[8];
};
struct Owner { u8 pad[0x3598]; Item slots[8]; };
}
using namespace ClientSlotReset;

// @decomp va=0x140678c90 symbol=ClientClearSlots status=cleaned name=ClientClearSlots subsys=client_entities
extern "C" DECOMP_NOINLINE void ClientClearSlots(Owner* self)
{
    self->slots[0].Clear();
    self->slots[1].Clear();
    self->slots[2].Clear();
    self->slots[3].Clear();
    self->slots[4].Clear();
    self->slots[5].Clear();
    self->slots[6].Clear();
    self->slots[7].Clear();
}
