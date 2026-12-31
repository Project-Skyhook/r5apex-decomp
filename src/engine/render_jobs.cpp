#include "tier0/pointer_bits.h"
// @decomp-ltcg
#include "tier0/job_wait.h"

#include "rate_timer.h"

namespace
{
struct RenderPoolObj_t
{
    u8    m_pad00[0x18004];
    u8    m_bFlag;          // +0x18004
    u8    m_pad18005[3];
    void* m_pBufA;          // +0x18008
    void* m_pBufB;          // +0x18010
    u32   m_nCapacity;      // +0x18018
};

extern "C" void* (*g_pfnAllocRenderPool_14C1DF350)(u32, u8);
extern "C" void* (*g_pfnAllocStdPool_14171C180)(void*, u32, u32);

// @decomp va=0x140292060 linkage=internal caller=JobObj_WaitAndApplyTarget size=207 symbol=RenderPool_Create_140292060 status=cleaned name=RenderPool_Create subsys=engine_core
static DECOMP_NOINLINE RenderPoolObj_t* RenderPool_Create_140292060(void*, bool bUseGlobalAlloc)
{
    if (bUseGlobalAlloc)
    {
        RenderPoolObj_t* pObj = (RenderPoolObj_t*)g_pfnAllocRenderPool_14C1DF350(0x18020, 0xA8);
        pObj->m_bFlag = 1;
        pObj->m_nCapacity = 0x2800;
        pObj->m_pBufA = g_pfnAllocRenderPool_14C1DF350(0x208000, 0xA8);
        pObj->m_pBufB = g_pfnAllocRenderPool_14C1DF350(0xA000, 0xA8);
        return pObj;
    }
    RenderPoolObj_t* pObj = (RenderPoolObj_t*)g_pfnAllocStdPool_14171C180(&g_pfnAllocStdPool_14171C180, 0x18020, 8);
    pObj->m_bFlag = 0;
    pObj->m_nCapacity = 0x2800;
    pObj->m_pBufA = g_pfnAllocStdPool_14171C180(&g_pfnAllocStdPool_14171C180, 0x208000, 0x10);
    pObj->m_pBufB = g_pfnAllocStdPool_14171C180(&g_pfnAllocStdPool_14171C180, 0xA000, 4);
    return pObj;
}

struct IMatRenderCtx
{
    struct Vtbl
    {
        void* pad0;
        void (*Release)(IMatRenderCtx*); // +0x08
        void* pad2[111];
        void (*SetFlag)(IMatRenderCtx*, bool); // +0x388
    }* vtbl;
};

struct IMaterialSystem
{
    struct Vtbl
    {
        void* pad[126];
        IMatRenderCtx* (*GetRenderContext)(IMaterialSystem*); // +0x3f0
    }* vtbl;
};

struct JobObj
{
    u8 pad0[0x8018];
    s32 drawEnabled;
    u8 pad801C[0x10030 - 0x801c];
    s32 enabled;      // 0x10030
    u8 pad10034[0x20];
    u32 mainJob;      // 0x10054
    u8 pad10058[4];
    u32 drawJob;
    u8 pad10060[0x18];
    void* drawTarget;
    u32 drawSubJob;
    u8 pad10084[8];
    u8 drawAsync;
    u8 pad1008D[3];
    void* target;     // 0x10090
    u32 subJob;       // 0x10098
    u8 pad1009c[0x8];
    u8 isAsync;       // 0x100a4
};

static_assert(sizeof(RenderPoolObj_t) == 0x18020, "Render pool stride");
static_assert(offsetof(JobObj, drawTarget) == 0x10078, "Draw target offset");
static_assert(offsetof(JobObj, target) == 0x10090, "Temporary target offset");

extern "C" IMaterialSystem* g_pMaterialSystem_14D40B320;
extern "C" RateTimer g_TargetTimer_1427D7C98;
extern "C" RateTimer g_DrawTimer_1427D7CA8;
extern "C" void BuildDrawTarget_140293F60(JobObj*, void*);

extern "C" {
    void BuildTempTarget_1402937B0(JobObj* obj, s32 param, void* target);
    void SubmitDrawBatch_140293D90(void* target);
    void StaticProp_FreeCluster(void* target);
}

}

// @decomp va=0x140293e60 symbol=JobObj_WaitAndApplyTarget status=cleaned name=JobObj::WaitAndApplyTarget subsys=engine_core
extern "C" DECOMP_NOINLINE void JobObj_WaitAndApplyTarget(JobObj* self, s32 param)
{
    WaitForJob_14045BF20(self->mainJob, 0, (u64)-1);
    if (!self->enabled)
        return;

    IMatRenderCtx* ctx = PointerOps::ThroughCarry(g_pMaterialSystem_14D40B320->vtbl->GetRenderContext(g_pMaterialSystem_14D40B320));
    ctx->vtbl->SetFlag(ctx, true);

    void* target = self->target;
    const bool hasTarget = target != nullptr;
    bool allocated = false;
    if (self->isAsync)
    {
        WaitForJob_14045BF20(self->subJob, 0, (u64)-1);
    }
    else
    {
        if (!hasTarget)
        {
            g_TargetTimer_1427D7C98.TryAcquire();
            target = RenderPool_Create_140292060(self, hasTarget);
            allocated = true;
        }
        BuildTempTarget_1402937B0(self, param, target);
    }
    SubmitDrawBatch_140293D90(PointerOps::ThroughCarry(target));
    if (allocated)
        StaticProp_FreeCluster(target);

    ctx->vtbl->SetFlag(ctx, false);
    ctx->vtbl->Release(ctx);
}

namespace
{
struct ScopedContext
{
    IMatRenderCtx* ctx;
    FORCEINLINE ~ScopedContext()
    {
        if (ctx)
            ctx->vtbl->Release(ctx);
    }
};
}

// @decomp va=0x140294640 symbol=JobObj_WaitAndSubmitDraw status=cleaned name=JobObj::WaitAndSubmitDraw subsys=engine_core
extern "C" DECOMP_NOINLINE void JobObj_WaitAndSubmitDraw(JobObj* self)
{
    WaitForJob_14045BF20(self->mainJob, 0, (u64)-1);
    if (!self->enabled || !self->drawEnabled)
        return;

    WaitForJob_14045BF20(self->drawJob, 0, (u64)-1);
    ScopedContext guard{ g_pMaterialSystem_14D40B320->vtbl->GetRenderContext(g_pMaterialSystem_14D40B320) };
    void* target = self->drawTarget;
    const bool hasTarget = target != nullptr;
    bool allocated = false;
    if (self->drawAsync)
    {
        WaitForJob_14045BF20(self->drawSubJob, 0, (u64)-1);
    }
    else
    {
        if (!hasTarget)
        {
            g_DrawTimer_1427D7CA8.TryAcquire();
            target = RenderPool_Create_140292060(self, hasTarget);
            allocated = true;
        }
        BuildDrawTarget_140293F60(self, target);
    }
    SubmitDrawBatch_140293D90(target);
    if (allocated)
        StaticProp_FreeCluster(target);
}
