// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <cassert>
namespace {
struct ParticleMgrObj
{
    uint8_t pad_0000[0x1a0];
    void* m_pMgr; // 0x1a0
};

struct DistToCPOp
{
    uint8_t pad_0000[0x78];
    int32_t m_mode;     // 0x78
    uint8_t pad_007c[0x8];
    float m_f84;        // 0x84
    float m_f88;        // 0x88
    int32_t m_cp;       // 0x8c
    uint8_t pad_0090[0x1];
    uint8_t m_name[0x83]; // 0x91
    int32_t m_id;       // 0x114
};
extern "C" ParticleMgrObj* g_ParticleSystemMgr_14D4E6D68;
}

// @decomp va=0x140abd120 symbol=C_INIT_DistanceToCPInit_vfunc_1_140ABD120 status=cleaned name=C_INIT_DistanceToCPInit::vfunc_1 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void C_INIT_DistanceToCPInit_vfunc_1_140ABD120(DistToCPOp* self)
{
    void* mgr = g_ParticleSystemMgr_14D4E6D68->m_pMgr;
    typedef int32_t (*LookupFn)(void*, const uint8_t*);
    self->m_id = reinterpret_cast<LookupFn>((*reinterpret_cast<void***>(mgr))[0xa0 / 8])(mgr, self->m_name);
    int32_t cp = self->m_cp;
    if (cp > 0x3f)
        cp = 0x3f;
    if (cp <= 0)
        cp = 0;
    self->m_cp = cp;
    assert(static_cast<u32>(self->m_mode) < 32);
    if ((1u << self->m_mode) & 0x10080)
    {
        auto clamp = [](const float& x) { if (x < 0.0f) return 0.f; return x > 1.0f ? 1.0f : x; };
        self->m_f84 = clamp(self->m_f84);

        self->m_f88 = clamp(self->m_f88);
    }
}
