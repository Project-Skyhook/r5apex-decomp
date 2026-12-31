// @decomp-flags /d2SSAOptimizer-
#include "tier0/platform.h"
#include "tier0/wide_bits.h"
#include "tier0/index_bits.h"

namespace
{
struct ServerModHistory
{
    uint8_t pad_0000[0x12a3];
    int8_t m_ops[8];      // 0x12a3
    uint8_t m_head;       // 0x12ab
    uint8_t m_count;      // 0x12ac
    uint8_t pad_12ad[0x2cf];
    uint32_t m_baseMask;  // 0x157c
};
static_assert(offsetof(ServerModHistory, m_baseMask) == 0x157c, "Mod mask offset");
}

// @decomp va=0x141002860 size=132 symbol=ServerWeapon_EvalModMask_141002860 status=cleaned name=ServerWeapon_EvalModMask subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE uint32_t ServerWeapon_EvalModMask_141002860(const ServerModHistory* self)
{
    uint32_t mask = self->m_baseMask;
    const int64_t count = self->m_count;
    const int64_t head = self->m_head;
    int64_t i = 0;
    if (!count)
        return mask;
    do
    {
        const int64_t idx = (i + head) % 8;
        const int64_t op = self->m_ops[static_cast<int32_t>(idx)];
        const int64_t shiftOp = WideOps::ThroughSimd(op);
        if (static_cast<int8_t>(op) > 0)
        {
            u32 raw = 1u << (static_cast<int>(WideOps::ThroughSimd(shiftOp)) - 1);
            const u32 bit = IndexOps::ThroughCarry(raw);
            mask |= bit;
        }
        else if (static_cast<int8_t>(op) < 0)
        {
            u32 raw = 1u << static_cast<uint8_t>(~shiftOp);
            const u32 bit = IndexOps::ThroughCarry(raw);
            mask &= ~bit;
        }
    } while (++i < count);
    return mask;
}
