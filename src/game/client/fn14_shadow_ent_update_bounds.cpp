// @decomp-ltcg
// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast
#include "tier0/platform.h"
#include "tier0/memalloc.h"
#include "tier1/utlvector.h"
#include "mathlib/vector.h"

namespace Fn14_735830 {

struct Renderable {
    void** vtbl;
    bool IsTransparent(int a) {
        return ((bool (*)(Renderable*, int))vtbl[0x100 / 8])(this, a);
    }
    bool UsesPowerOfTwoFrameBufferTexture(int a) {
        return ((bool (*)(Renderable*, int))vtbl[0x108 / 8])(this, a);
    }
};

struct SubObj {
    u8 pad0[0x1A7];
    u8 m_bFlag1A7; // +0x1A7
};

struct ShadowEnt {
    u8         pad0[0x98];
    SubObj*    m_pSubObj;        // +0x98
    u8         padA0[0x12C];
    u8         m_bForceVisible;  // +0x1CC
    u8         pad1CD[0x03];
    float      m_bounds[6];      // +0x1D0
    u8         pad1E8[0x578];
    Renderable m_renderable;     // +0x760
    u16        m_shadowHandle;   // +0x768
    u8         pad76A[0x14A];
    u8         m_bVisible;       // +0x8B4
    u8         pad8B5[0x03];
    float      m_cachedBounds[6];// +0x8B8
};

struct ShadowSlot {
    u32 pad00;
    u32 m_flags; // +0x04
    u32 pad08;
    u32 pad0C;
};

struct ShadowMgr {
    u8         pad0000[0x1438];
    u64        m_bitsA[128];     // +0x1438
    u64        m_bitsB[128];     // +0x1838
    u8         pad1C38[0x1008];
    ShadowSlot m_slots[1];       // +0x2C40

    static void SetBit(u16 h, int val, u64* table) {
        u64 mask = 1ull << (h & 0x3F);
        table[h >> 6] = (table[h >> 6] & ~mask) | ((u64)val * mask);
    }
};

extern "C" {
    void MarkDirty_Sink(u16 hShadow);
    extern ShadowMgr g_Global_16434FF20;
}

static DECOMP_NOINLINE void MarkDirty_1405C8D00(void*, u16 hShadow) {
    MarkDirty_Sink(hShadow);
}

} // namespace Fn14_735830

using namespace Fn14_735830;

// Updates shadow visibility bitmasks and cached bounds for a single shadow entry.
// @decomp va=0x140735830 symbol=Func_140735830 status=cleaned name=ShadowEnt_UpdateBounds subsys=client_entities
extern "C" DECOMP_NOINLINE void Func_140735830(ShadowEnt* self)
{
    if (self->m_shadowHandle == 0xFFFF)
        return;

    int bA = self->m_renderable.IsTransparent(0) != 0;
    int bB = self->m_renderable.UsesPowerOfTwoFrameBufferTexture(0) != 0;

    bool bVis = (self->m_bForceVisible || self->m_pSubObj->m_bFlag1A7) && (bA || bB);

    self->m_bVisible = bVis;
    u32& flags = g_Global_16434FF20.m_slots[self->m_shadowHandle].m_flags;
    if (bVis)
        flags &= ~0x100000u;
    else
        flags |= 0x100000u;

    ShadowMgr::SetBit(self->m_shadowHandle, bA, g_Global_16434FF20.m_bitsA);
    ShadowMgr::SetBit(self->m_shadowHandle, bB, g_Global_16434FF20.m_bitsB);

    if (!self->m_bVisible) {
        self->m_cachedBounds[0] = 3.402823466e+38f;
        self->m_cachedBounds[1] = 3.402823466e+38f;
        self->m_cachedBounds[2] = 3.402823466e+38f;
        self->m_cachedBounds[3] = -3.402823466e+38f;
        self->m_cachedBounds[4] = -3.402823466e+38f;
        self->m_cachedBounds[5] = -3.402823466e+38f;
        return;
    }

    float b0 = self->m_bounds[0];
    if (!(self->m_cachedBounds[0] == b0 &&
          self->m_cachedBounds[1] == self->m_bounds[1] &&
          self->m_cachedBounds[2] == self->m_bounds[2] &&
          self->m_cachedBounds[3] == self->m_bounds[3] &&
          self->m_cachedBounds[4] == self->m_bounds[4] &&
          self->m_cachedBounds[5] == self->m_bounds[5]))
    {
        float* dst = self->m_cachedBounds;
        const float* src = self->m_bounds;
        dst[0] = src[0];
        dst[1] = src[1];
        dst[2] = src[2];
        dst[3] = src[3];
        dst[4] = src[4];
        dst[5] = src[5];
        MarkDirty_1405C8D00(0, self->m_shadowHandle);
    }
}
