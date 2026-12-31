#include "tier0/pointer_bits.h"
#include "tier0/index_bits.h"
#include "mathlib/vmatrix.h"

namespace
{
struct ViewSetup
{
    u8    pad0[0x190];
    float m_flWidth;  // +0x190
    float m_flHeight; // +0x194
    u8    pad198[0x74];
    float m_flZNear;  // +0x20C
    float m_flScale;  // +0x210
};

struct RenderData
{
    u8    pad0[0xCF0];
    u8    m_dataA[0x220]; // +0xCF0
    void* m_pListA;       // +0xF10
    u8    m_dataB[0x220]; // +0xF18
    void* m_pListB;       // +0x1138
};

struct IMatRenderContext
{
    void** vtbl;
    void Release()
    {
        ((void (*)(IMatRenderContext*))vtbl[0x08 / 8])(this);
    }
    void ClearBuffers(bool bColor, bool bDepth, bool bStencil)
    {
        ((void (*)(IMatRenderContext*, bool, bool, bool))vtbl[0xD0 / 8])(this, bColor, bDepth, bStencil);
    }
    void SetMatrixMode(int mode)
    {
        ((void (*)(IMatRenderContext*, int))vtbl[0x1A0 / 8])(this, mode);
    }
    void PushMatrix(int mode, const void* pMat)
    {
        ((void (*)(IMatRenderContext*, int, const void*))vtbl[0x1B0 / 8])(this, mode, pMat);
    }
    void LoadMatrix(int mode, const VMatrix* pMat)
    {
        ((void (*)(IMatRenderContext*, int, const VMatrix*))vtbl[0x1B8 / 8])(this, mode, pMat);
    }
    void PopMatrix(int mode)
    {
        ((void (*)(IMatRenderContext*, int))vtbl[0x1C8 / 8])(this, mode);
    }
    void SetState1D0(int v)
    {
        ((void (*)(IMatRenderContext*, int))vtbl[0x1D0 / 8])(this, v);
    }
    void SetState1D8(int v, const void* p)
    {
        ((void (*)(IMatRenderContext*, int, const void*))vtbl[0x1D8 / 8])(this, v, p);
    }
    void SetState210(int v)
    {
        ((void (*)(IMatRenderContext*, int))vtbl[0x210 / 8])(this, v);
    }
    void SetState260(int v)
    {
        ((void (*)(IMatRenderContext*, int))vtbl[0x260 / 8])(this, v);
    }
};

struct IMaterialSystem
{
    void** vtbl;
    IMatRenderContext* GetRenderContext()
    {
        return ((IMatRenderContext* (*)(IMaterialSystem*))vtbl[0x3F0 / 8])(this);
    }
};

struct IRenderSystem
{
    void** vtbl;
    void Flush()
    {
        ((void (*)(IRenderSystem*))vtbl[0x98 / 8])(this);
    }
};

extern "C" {
    void PendingFlag_QueueUpdate_14071FE70(u8 mode);
    void MatObj_BindAndDraw_140759770(void* pCtx, IMatRenderContext* pRC, bool bFlag);
    void sub_14075B750(void* pCtx, IMatRenderContext* pRC, int mode);
    void sub_1407616D0(void* pCtx, void* pData, int a, int b);

    extern IRenderSystem*   g_pMatSys_14d40b330;
    extern IMaterialSystem* g_pMatSys_14D40B378;
}

static_assert(offsetof(ViewSetup, m_flScale) == 0x210, "View scale");
static_assert(offsetof(RenderData, m_pListB) == 0x1138, "Second draw list");
}

// Renders debug/overlay draw lists or builds a projection matrix on the render context.
// @decomp va=0x14075ccb0 symbol=RenderOverlayLists_14075CCB0 status=cleaned name=RenderOverlayLists subsys=client_entities
extern "C" DECOMP_NOINLINE void RenderOverlayLists_14075CCB0(void* unused, ViewSetup* __restrict pView, void* pCtx, RenderData* pData, const void* pMat)
{
    auto* savedObject = PointerOps::ThroughCarry(pCtx);
    IMatRenderContext* pRC = g_pMatSys_14D40B378->GetRenderContext();
    if (pCtx && (pData->m_pListA || pData->m_pListB))
    {
        MatObj_BindAndDraw_140759770(pCtx, pRC, true);
        pRC->SetState210(0);
        pRC->ClearBuffers(false, true, true);
        pRC->SetState260(0);
        if (pData->m_pListA)
        {
            const int flags = IndexOps::ThroughCarry(0x1011);
            sub_1407616D0(pCtx, pData->m_dataA, 0, flags);
        }
        if (pData->m_pListB)
        {
            const int flags = IndexOps::ThroughCarry(0x1012);
            sub_1407616D0(pCtx, pData->m_dataB, 0, flags);
        }
        sub_14075B750(savedObject, pRC, 3);
        pRC->SetState1D8(1, pMat);
        pRC->SetState1D0(0);
        PendingFlag_QueueUpdate_14071FE70(5);
        pRC->PopMatrix(2);
        pRC->PopMatrix(1);
        pRC->PopMatrix(5);
        pRC->PopMatrix(4);
        pRC->PopMatrix(0);
        g_pMatSys_14d40b330->Flush();
        pRC->Release();
        return;
    }

    float w = pView->m_flWidth;
    if (w > 0.0f)
    {
        alignas(16) VMatrix mat;
        mat.m[0][1] = 0.0f;
        mat.m[0][2] = 0.0f;
        mat.m[0][3] = 0.0f;
        mat.m[1][0] = 0.0f;
        mat.m[1][2] = 0.0f;
        mat.m[1][3] = 0.0f;
        mat.m[2][0] = 0.0f;
        mat.m[2][1] = 0.0f;
        mat.m[2][2] = 0.0f;
        float s = pView->m_flScale;
        mat.m[0][0] = (float)(1.0 / (double)s);
        _mm_store_ps(mat.m[3], _mm_set_ps(0.f, -1.f, 0.f, 0.f));
        mat.m[1][1] = (float)(1.0 / (double)(pView->m_flHeight / w * s));
        pView = PointerOps::ThroughSimd(pView);
        mat.m[2][3] = pView->m_flZNear;
        pRC->LoadMatrix(2, &mat);
    }

    pRC->PushMatrix(1, pMat);
    pRC->SetMatrixMode(0);
    pRC->ClearBuffers(false, true, false);
    PendingFlag_QueueUpdate_14071FE70(5);
    pRC->PopMatrix(1);
    pRC->PopMatrix(0);
    if (w > 0.0f)
        pRC->PopMatrix(2);
    pRC->Release();
}
