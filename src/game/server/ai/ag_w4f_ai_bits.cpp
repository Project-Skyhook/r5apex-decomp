// Source Engine AI schedule bitfield helper.
#include "tier0/platform.h"

namespace
{
struct BitsetEnt
{
    u8  pad_00[0x5a34];
    u32 bits[3];
};
} // namespace

// @decomp va=0x140e88240 symbol=AI_ClearScheduleBit_ag status=cleaned name=sub_140e88240 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void AI_ClearScheduleBit_ag(BitsetEnt* self, s32 bit)
{
    s32 word = bit >> 5;
    s32 mask = 1 << (bit & 31);
    self->bits[word] &= ~mask;
}
