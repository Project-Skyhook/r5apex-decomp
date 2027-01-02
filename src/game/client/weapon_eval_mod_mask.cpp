#include "tier0/platform.h"
#include <cassert>
#include "tier0/wide_bits.h"
#include "tier0/index_bits.h"

namespace
{
struct ClientModHistory
{
    uint8_t pad_0000[0x13b3];
    int8_t m_ops[8];      // 0x13b3
    uint8_t m_head;       // 0x13bb
    uint8_t m_count;      // 0x13bc
    uint8_t pad_13bd[0x2cf];
    uint32_t m_baseMask;  // 0x168c
};
static_assert(offsetof(ClientModHistory, m_baseMask) == 0x168c, "Mod mask offset");
}

// @decomp va=0x140a3d840 size=133 symbol=ClientWeapon_EvalModMask_140A3D840 status=cleaned name=ClientWeapon_EvalModMask subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE uint32_t ClientWeapon_EvalModMask_140A3D840(const ClientModHistory* self)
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
        const int64_t op = self->m_ops[idx];
        // The history records signed, one-based bit numbers for a 32-bit mask.
        assert(op >= -32 && op <= 32);
        const int64_t shiftOp = WideOps::ThroughSimd(op);
        if (static_cast<int8_t>(op) > 0)
        {
            u32 raw = 1u << (shiftOp - 1);
            const u32 bit = IndexOps::ThroughCarry(raw);
            mask |= bit;
        }
        else if (static_cast<int8_t>(op) < 0)
        {
            u32 raw = 1u << u8(~IndexOps::ThroughSimd(u8(shiftOp)));
            const u32 bit = IndexOps::ThroughCarry(raw);
            mask &= ~bit;
        }
    } while (++i < count);
    return mask;
}
