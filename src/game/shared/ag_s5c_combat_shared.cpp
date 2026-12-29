// @decomp-flags /fp:precise
// Source Engine: Particle trace operator control-point update and shared bitflag remapper.
#include "tier0/platform.h"
#include <xmmintrin.h>

namespace
{
struct TraceObj
{
    uint8_t pad_0000[0x1a0];
    void* m_pMgr; // 0x1a0
};

struct ParticleTraceOp
{
    uint8_t pad_0000[0x78];
    float m_clampVal; // 0x78
    uint8_t pad_007c[0x4];
    uint8_t m_bClamp; // 0x80
    uint8_t pad_0081[0x8];
    uint8_t m_name;   // 0x89
    uint8_t pad_008a[0xa2];
    int32_t m_id;     // 0x12c
};

struct BitRemapBase
{
    void** vtbl;
};
} // namespace

extern "C" TraceObj* g_ParticleSystemMgr_14D4E6D68;

// @decomp va=0x140aaa1a0 symbol=C_OP_WorldTraceConstraint_Update_140AAA1A0 status=cleaned name=C_OP_WorldTraceConstraint::vfunc_1 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void C_OP_WorldTraceConstraint_Update_140AAA1A0(ParticleTraceOp* self)
{
    void* mgr = g_ParticleSystemMgr_14D4E6D68->m_pMgr;
    typedef int32_t (*LookupFn)(void*, const uint8_t*);
    self->m_id = reinterpret_cast<LookupFn>((*reinterpret_cast<void***>(mgr))[0xa0 / 8])(mgr, &self->m_name);
    if (self->m_bClamp)
    {
        __m128 v = _mm_set_ss(self->m_clampVal);
        v = _mm_max_ss(v, _mm_setzero_ps());
        v = _mm_min_ss(v, _mm_set_ss(1.0f));
        self->m_clampVal = _mm_cvtss_f32(v);
    }
}

// @decomp va=0x140aa8a20 symbol=Shared_RemapBitFlags_140AA8A20 status=cleaned name=shared_vfunc_aa8a20 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE uint32_t Shared_RemapBitFlags_140AA8A20(BitRemapBase* self)
{
    typedef uint32_t (*GetFn)(void*);
    uint32_t in = reinterpret_cast<GetFn>(self->vtbl[0x38 / 8])(self);
    uint32_t out = 0;
    if (in & 0x5u) out |= 0x2u;
    if (in & 0x102u) out |= 0x4u;
    if (in & 0x101030u) out |= 0x10u;
    if (in & 0x1800408u) out |= 0x20u;
    if (in & 0x100c0u) out |= 0x40u;
    if (in & 0x2200u) out |= 0x80u;
    if (in & 0xc000u) out |= 0x100u;
    if (in & 0x280000u) out |= 0x200u;
    return out;
}
