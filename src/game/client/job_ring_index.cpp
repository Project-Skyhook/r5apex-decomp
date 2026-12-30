#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Slot
{
    u8 pad00[4];
    s32 job;
    u8 pad08[0x30];
};
static_assert(sizeof(Slot) == 0x38, "Job ring slot size");
extern "C" s32 g_AllocIdx_14D4DCF70;
extern "C" s32 g_AllocCount_14D4DCF74;
extern "C" Slot g_AllocSlots_14D4D9770[256];
extern "C" void WaitJob_14045BF20(int, void*, u64);
}

// @decomp va=0x14091a0f0 symbol=AllocRingIndex_14091A0F0 status=cleaned name=AllocRingIndex subsys=client_entities
extern "C" s32 AllocRingIndex_14091A0F0()
{
    s32 idx = g_AllocIdx_14D4DCF70;
    if (static_cast<u32>(idx) - 256u == static_cast<u32>(g_AllocCount_14D4DCF74))
        WaitJob_14045BF20(g_AllocSlots_14D4D9770[static_cast<u8>(_mm_cvtsi128_si32(_mm_cvtsi32_si128(idx)))].job, nullptr, ~0ull);
    g_AllocIdx_14D4DCF70 = static_cast<s32>(static_cast<u32>(g_AllocIdx_14D4DCF70) + 1u);
    return idx;
}
