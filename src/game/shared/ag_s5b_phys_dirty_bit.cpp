// Source Engine: Client physics body dirty-bit marker.
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct PhysFrameCtx
{
    uint8_t pad_0000[0x10];
    uint64_t frameId; // 0x10
};

struct PhysBodyTag
{
    uint8_t pad_0000[0x8];
    uint64_t* pFrameId; // 0x8
};

struct PhysBody
{
    uint8_t pad_0000[0x38];
    uint32_t m_bitIndex;  // 0x38
    uint8_t pad_003c[0x73c];
    PhysBodyTag* m_tag;   // 0x778
};
} // namespace

extern "C" PhysFrameCtx* g_PhysFrameCtx_1417242E8;
extern "C" volatile int64_t g_PhysDirtyBits_165710480[];

// @decomp va=0x140a884e0 symbol=PhysBody_MarkDirtyBit_Client_140A884E0 status=cleaned name=PhysBody_MarkDirtyBit_Client subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void PhysBody_MarkDirtyBit_Client_140A884E0(const PhysBody* self)
{
    PhysBodyTag* tag = self->m_tag;
    if (tag && *tag->pFrameId == g_PhysFrameCtx_1417242E8->frameId)
    {
        uint32_t bit = self->m_bitIndex;
        _InterlockedOr64(&g_PhysDirtyBits_165710480[bit >> 6], 1LL << (bit & 63));
    }
}
