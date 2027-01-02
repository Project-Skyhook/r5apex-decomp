#include "tier0/index_bits.h"
#include <cstring>
// @decomp-flags /d2SSAOptimizer-
#include "tier0/platform.h"

struct NPCConditions
{
    u8 pad[0x5a34];
    u32 bits[3];
};

// @decomp va=0x140e8e130 symbol=UpdateConditionGroup_140E8E130 status=cleaned name=UpdateConditionGroup subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void UpdateConditionGroup_140E8E130(NPCConditions* npc)
{
    u32 mask[3] = {};
    u64 tail;
    std::memcpy(&tail, mask, sizeof(tail));
    if ((npc->bits[0] & 0x2c00000u) | (mask[1] & IndexOps::ThroughSimd(npc->bits[1])) | (npc->bits[2] & IndexOps::ThroughSimd(u32(tail))))
        npc->bits[0] |= 1u << 26;
    else
        npc->bits[0] &= ~(1u << 26);
}
