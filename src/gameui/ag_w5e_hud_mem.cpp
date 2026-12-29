// @decomp-ltcg
// HUD element deleting destructor using IMemAlloc/UtlMemory cleanup.

#include <stdint.h>
#include <stddef.h>
#include "tier0/platform.h"

typedef uint8_t u8;
typedef uint32_t u32;
typedef int32_t s32;
typedef int64_t s64;

namespace AgW5eHudMem {

struct UtlMem_hm {
    void* m_pMemory;
    s64 m_nAllocCount;
    s64 m_nGrowSize;

    ~UtlMem_hm() {
        Purge_9c4ae0_hm(this);
        Purge_9c4ae0_hm(this);
    }

    static void Purge_9c4ae0_hm(UtlMem_hm* self);
};

struct DmgEntry_hm {
    u8 pad00[0x8];
    u8 m_obj08[0xC];

    ~DmgEntry_hm() {
        Dtor_8ad630_hm(m_obj08);
    }

    static void Dtor_8ad630_hm(void* p);
}; // size 0x14

struct DmgVec_hm {
    DmgEntry_hm* m_pMemory; // +0x00
    s64 m_nAllocCount;      // +0x08
    s64 m_nGrowSize;        // +0x10
    s32 m_nSize;            // +0x18
    u32 pad1C;

    ~DmgVec_hm() {
        for (s32 i = m_nSize - 1; i >= 0; --i) {
            m_pMemory[i].~DmgEntry_hm();
        }
        m_nSize = 0;
        Purge_9c4ae0_hm_fn(this);
        Purge_9c4ae0_hm_fn(this);
    }

    static void Purge_9c4ae0_hm_fn(void* self);
};

struct DmgIndicator_hm {
    void* vtbl;
    u8 pad08[0x2C8];
    UtlMem_hm m_mem2D0;     // +0x2D0
    s32 m_nCount2E8;        // +0x2E8
    u32 pad2EC;
    DmgVec_hm m_vec2F0;     // +0x2F0
    u8 pad310[0x8];
}; // size 0x318

extern "C" {
    void CRT_free_hm(void* p, size_t sz);
    u8 g_vtbl_DmgInd_hm;
    void* g_pDmgInd_hm;
    void Dtor_8ad630_ext_hm(void* p);
    void Purge_9c4ae0_ext_hm(void* p);
    void BaseDtor_4c3050_hm(void* self);
}

inline void UtlMem_hm::Purge_9c4ae0_hm(UtlMem_hm* self) {
    Purge_9c4ae0_ext_hm(self);
}

inline void DmgEntry_hm::Dtor_8ad630_hm(void* p) {
    Dtor_8ad630_ext_hm(p);
}

inline void DmgVec_hm::Purge_9c4ae0_hm_fn(void* self) {
    Purge_9c4ae0_ext_hm(self);
}

} // namespace AgW5eHudMem

using namespace AgW5eHudMem;

// @decomp va=0x140975480 size=241 status=cleaned symbol=CHudDamageIndicator__vfunc_37_hm
extern "C" DECOMP_NOINLINE DmgIndicator_hm* CHudDamageIndicator__vfunc_37_hm(DmgIndicator_hm* self, u32 flags) {
    self->vtbl = &g_vtbl_DmgInd_hm;
    if (g_pDmgInd_hm == self) {
        g_pDmgInd_hm = nullptr;
    }
    self->m_vec2F0.~DmgVec_hm();
    self->m_nCount2E8 = 0;
    self->m_mem2D0.~UtlMem_hm();
    BaseDtor_4c3050_hm(self);
    if (flags & 1) {
        CRT_free_hm(self, 0x318);
    }
    return self;
}
