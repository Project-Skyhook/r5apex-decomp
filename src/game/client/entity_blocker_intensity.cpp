#include <intrin.h>
#include "tier0/platform.h"
// @decomp-flags /d2SSAOptimizer-

namespace
{
struct BlockerSub
{
    u8 m_pad00[0x28];
    u32 m_fFlags; // +0x28
    u8 m_bMode;   // +0x2C
};

struct BlockerEntVtbl
{
    u8 m_pad00[0x3A0];
    void (*SetIntensity)(void* self, float value);
};

struct BlockerEnt
{
    BlockerEntVtbl* vtbl;
    u8 m_pad08[0x450];
    BlockerSub m_sub;
};
extern "C" void BlockerSub_Sync_1407F12F0(BlockerSub*);
}

// @decomp va=0x140801b70 symbol=C_EntityBlocker_vfunc24_140801B70 status=cleaned name=C_EntityBlocker::vfunc_24 subsys=client_entities
extern "C" DECOMP_NOINLINE void C_EntityBlocker_vfunc24_140801B70(BlockerEnt* self)
{
    BlockerSub* sub = &self->m_sub;
    if (sub->m_bMode != 2)
    {
        BlockerSub_Sync_1407F12F0(sub);
        sub->m_bMode = 2;
    }
    u32 prev = sub->m_fFlags;
    u32 next = sub->m_fFlags | 1;
    if (next != prev)
    {
        u32 previous;
        _addcarry_u32(0, prev, 0, &previous);
        u32 diff = _mm_cvtsi128_si32(_mm_cvtsi32_si128(previous ^ next));
        sub->m_fFlags = next;
        if (static_cast<s8>(diff) < 0)
            BlockerSub_Sync_1407F12F0(sub);
    }
    self->vtbl->SetIntensity(self, -1293.0f);
}
