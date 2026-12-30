#include "tier0/pointer_bits.h"

namespace
{
struct Notifier
{
    virtual void Notify(u32*) = 0;
};
}

// The bit index selects one flag in the 32-bit player state.
// @decomp va=0x140bde7a0 symbol=Player_SetBitFlag_140BDE7A0 status=cleaned name=Player_SetBitFlag subsys=server_and_world
extern "C" void Player_SetBitFlag_140BDE7A0(u8* self, s32 bit, bool value)
{
    self = PointerOps::ThroughSimd(self);
    const u32 mask = 1u << bit;
    const u32 current = *reinterpret_cast<u32*>(self + 0x5b0c);
    if (bool(current & mask) == value)
        return;
    const u32 next = current ^ mask;
    if (current != next)
    {
        self = PointerOps::ThroughCarry(self);
        reinterpret_cast<Notifier*>(self + 0x5a90)->Notify(reinterpret_cast<u32*>(self + 0x5b0c));
        *reinterpret_cast<u32*>(PointerOps::ThroughSimd(self) + 0x5b0c) = next;
    }
}
