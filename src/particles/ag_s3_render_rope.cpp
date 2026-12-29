// C_OP_RenderRope::vfunc_49 render packet setup.
#include "tier0/platform.h"
#include <intrin.h>

extern "C" s32 g_nRopeVertOffset_1694B44C0;
extern "C" s32 g_nRopeBatchCount_1694B44C4;
extern "C" void* (*g_pfnAllocRopeBuf_14C1DF350)(s32 size, u8 tag);

struct RopeSysDef
{
    u8 pad_00[0x08];
    union
    {
        u32 m_nFlags08;
        struct { u8 pad_8[3]; u8 m_b0B; };
    };
    union
    {
        u32 m_nFlags0C;
        struct { u8 pad_c[3]; u8 m_b0F; };
    };
    u8 pad_10[0x8c - 0x10];
    u32 m_nRenderMask;      // +0x8c
};

struct RopeSys
{
    u8 pad_00[0x5c];
    s32 m_nParticleCount;   // +0x5c
    u8 pad_60[0x98 - 0x60];
    RopeSysDef* m_pDef;     // +0x98
};

struct RopeRenderItem
{
    u8 pad_00[0x08];
    u8* m_pBuffer;          // +0x08
    u8 pad_10[0x02];
    u16 m_wFlags;           // +0x12
};

struct RopeBatchInfo
{
    u8 pad_00[0x18];
    u64 m_q18;              // +0x18
    s32 m_nStride;          // +0x20
    s32 m_nCount;           // +0x24
    s32 m_nOffset;          // +0x28
    u8 pad_2c[0x04];
    u8 m_bFlags;            // +0x30
};

struct RenderRopeOp
{
    u8 pad_00[0xb0];
    s32 m_nSubdivisions;    // +0xb0
    u8 pad_b4[0xd4 - 0xb4];
    u8 m_Visibility[0x0c];  // +0xd4
    u8 m_bOptE0;            // +0xe0
};

extern "C" bool RenderRope_IsCulled_140AF33D0(void* vis, RopeSys* sys);

// @decomp va=0x140af7570 symbol=COPRenderRope_SetupBatch_140AF7570 status=cleaned name=C_OP_RenderRope::vfunc_49 subsys=particles
extern "C" DECOMP_NOINLINE bool COPRenderRope_SetupBatch_140AF7570(RenderRopeOp* self, RopeRenderItem* item, void*, RopeSys* sys, u32 passMask, RopeBatchInfo* info)
{
    if (RenderRope_IsCulled_140AF33D0(self->m_Visibility, sys))
        return false;
    if ((passMask & sys->m_pDef->m_nRenderMask) == 0)
        return false;

    item->m_wFlags |= 4;
    if ((info->m_bFlags & 8) != 0)
    {
        if (sys->m_nParticleCount <= 1)
            return false;

        info->m_nCount = (sys->m_nParticleCount * 3 - 3) * self->m_nSubdivisions + 3;

        RopeSysDef* def = sys->m_pDef;
        u8 f = info->m_bFlags;
        u8 bit0 = static_cast<u8>(((def->m_nFlags0C >> 21) | (def->m_nFlags08 >> 21)) & 1);
        f = (f & ~1u) | bit0;
        info->m_bFlags = f;
        f = (f & ~0x10u) | ((!(f & 1) && self->m_bOptE0) ? 0x10u : 0u);
        info->m_bFlags = f;
        def = sys->m_pDef;
        f = (f & ~0x20u) | ((!(f & 1) && ((def->m_b0F | def->m_b0B) & 1)) ? 0x20u : 0u);
        info->m_q18 = 0x7000001;
        info->m_nStride = 0x10;
        info->m_bFlags = f;

        s32 add = sys->m_nParticleCount + 2;
        info->m_nOffset = _InterlockedExchangeAdd(reinterpret_cast<volatile long*>(&g_nRopeVertOffset_1694B44C0), add);
        _InterlockedIncrement(reinterpret_cast<volatile long*>(&g_nRopeBatchCount_1694B44C4));

        s32 c = info->m_nCount;
        s32 s = info->m_nStride;
        u8* buf = static_cast<u8*>(g_pfnAllocRopeBuf_14C1DF350(c * s + 0x10, 0xf2));
        item->m_pBuffer = buf;
        *reinterpret_cast<u8**>(buf) = buf + 0x10;
        *reinterpret_cast<u32*>(item->m_pBuffer + 8) = 0xFFFFFFFFu;
        return true;
    }
    item->m_pBuffer = nullptr;
    return true;
}
