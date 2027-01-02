// @decomp-ltcg
// Engine core: draws world geometry surface ranges (index range variant).

#include "tier0/platform.h"
#include <string.h>

namespace
{

struct DrawRange
{
    u32 firstIndex;     // +0x00
    u32 indexCount;     // +0x04
    u16 primType;       // +0x08
};

struct RenderContext
{
    struct VTable
    {
        void* pad00;
        void (*Release)(RenderContext*);                                                   // +0x08
        u8 pad10[0x98 - 0x10];
        void (*Bind)(RenderContext*, void*, void*);                                        // +0x98
        u8 padA0[0x2B8 - 0xA0];
        u16* (*LockIndexBuf)(RenderContext*, void*);                                       // +0x2B8
        void (*UnlockIndexBuf)(RenderContext*, u32);                                       // +0x2C0
        u8 pad2C8[0x2E0 - 0x2C8];
        void (*DrawIndexed)(RenderContext*, void*, u32, const DrawRange&, u64);            // +0x2E0
        u8 pad2E8[0x340 - 0x2E8];
        void (*DrawPrim)(RenderContext*, void*, u32, void*, u32, u32, u64, int);           // +0x340
        u8 pad348[0x388 - 0x348];
        void (*SetDepthMode)(RenderContext*, bool);                                        // +0x388
    }* vtbl;
};

struct MaterialSystem
{
    struct VTable
    {
        u8 pad00[0x3F0];
        RenderContext* (*GetRenderContext)(MaterialSystem*);                               // +0x3F0
    }* vtbl;
};

struct Material
{
    struct VTable
    {
        u8 pad00[0xE0];
        void* (*GetShaderData)(Material*, u32);                                            // +0xE0
    }* vtbl;
};

struct MaterialSlot
{
    Material* mat;      // +0x00
    u32 pad08;          // +0x08
    u32 baseVertex;     // +0x0C
    u32 pad10;          // +0x10
    s32 vbType;         // +0x14
    u64 pad18;          // +0x18
};
static_assert(sizeof(MaterialSlot) == 32, "MaterialSlot size");

struct WorldRange
{
    u32 f00;
    u32 f04;
    u32 startIdx;       // +0x08
    u32 f0C;
    u32 f10;
    u32 endIdx;         // +0x14
    u32 f18;
    u32 f1C;
    u32 f20;
};
static_assert(sizeof(WorldRange) == 36, "WorldRange size");

struct SurfItem
{
    u32 firstVert;      // +0x00
    u32 primCount;      // +0x04
    u16 type;           // +0x08
    u16 matIdx;         // +0x0A
};
static_assert(sizeof(SurfItem) == 12, "SurfItem size");

struct BspMesh
{
    u32 f00;            // +0x00
    u32 firstIndex;     // +0x04
    u16 triCount;       // +0x08
    u16 f0A;
    u16 f0C;
    u16 matIdx;         // +0x0E
    u64 f10;
};
static_assert(sizeof(BspMesh) == 24, "BspMesh size");

struct WorldModel
{
    u8 pad00[0x78];
    BspMesh* meshes;    // +0x78
    u8 pad80[0x98 - 0x80];
    u16* indices;       // +0x98
};

struct WorldGlobals
{
    u64 f00;
    WorldModel* model;  // +0x08
};

struct HashSlot
{
    u64 hash;           // +0x00
    u64 pad08;          // +0x08
    void* value;        // +0x10
    u64 pad18;          // +0x18
};
static_assert(sizeof(HashSlot) == 32, "HashSlot size");

struct VertexBufDesc
{
    u8 pad00[0x0C];
    u16 stride;         // +0x0C
    u8 pad0E[0x30 - 0x0E];
};
static_assert(sizeof(VertexBufDesc) == 48, "VertexBufDesc size");

struct IndexLock
{
    u32 baseIndex;      // +0x00
    u32 maxIndices;     // +0x04
    u32 pad08;          // +0x08
};

struct CommandBuffer
{
    u8 pad00[0x08];
    u8* data;
    u32 writePosition;
};

struct QueueTripleCmd
{
    void (*execute)(int, int, int);
    int a, b, c;
};

extern "C"
{
extern int (*g_pfnUseAltPath_14C1DF2F8)();
extern CommandBuffer* (*BeginCommand_14C1DF318)(void*, int, int);
extern void (*EndCommand_14C1DF328)(int);
extern void ReadCommand_14026AA90();
extern void Execute_14022BEE0(int, int, int);
extern MaterialSystem* g_pMaterialSystem_14D40B378;
extern HashSlot g_ShaderHashTable_167240B30[];
extern WorldRange* g_pWorldRanges_14B37BD18;
extern int g_WorldRangeCount_14B37BD24;
extern SurfItem* g_pSurfItems_14B37BCB8;
extern MaterialSlot* g_pMatSlots_14B37DA68;
extern u8* g_pIndexBufDescs_14B37BF88;
extern VertexBufDesc g_VbType0_14B37C390;
extern VertexBufDesc g_VbType1_14B37C4B0;
extern VertexBufDesc g_VbArray_14B37BD80[];
extern u32 g_VbStrides_1412FF3D0[];
extern WorldGlobals g_WorldGlobals_141740D50;
}

static DECOMP_NOINLINE void QueueTriple_140269B00(void*, int a, int b, int c)
{
    CommandBuffer* buffer = BeginCommand_14C1DF318(reinterpret_cast<void*>(ReadCommand_14026AA90), sizeof(QueueTripleCmd), 7);
    QueueTripleCmd* cmd = reinterpret_cast<QueueTripleCmd*>(buffer->data + buffer->writePosition);
    memset(cmd, 0, sizeof(*cmd));
    cmd->execute = Execute_14022BEE0;
    cmd->a = a;
    cmd->b = b;
    cmd->c = c;
    EndCommand_14C1DF328(sizeof(QueueTripleCmd));
}

static FORCEINLINE void DrawSurfPrim(
    RenderContext* ctx,
    void* shader,
    VertexBufDesc* vb,
    u32 firstVert,
    void* desc,
    u32 prims)
{
    if (prims)
    {
        ctx->vtbl->Bind(ctx, shader, nullptr);
        ctx->vtbl->DrawPrim(ctx, vb, firstVert * vb->stride, desc, 0, 3u * prims, 0, 2);
    }
}

static FORCEINLINE void DrawBatched(
    RenderContext* ctx,
    void* shader,
    MaterialSlot* ms,
    const DrawRange& dr)
{
    ctx->vtbl->Bind(ctx, shader, nullptr);
    ctx->vtbl->DrawIndexed(
        ctx,
        &g_VbArray_14B37BD80[ms->vbType],
        ms->baseVertex * g_VbStrides_1412FF3D0[ms->vbType],
        dr,
        0);
}

static FORCEINLINE void* FindDefaultShader()
{
    u32 idx = 256584u;
    for (;;)
    {
        u64 h = g_ShaderHashTable_167240B30[idx].hash;
        if (h == 0x435FA77E363BEA48ULL)
            return g_ShaderHashTable_167240B30[idx].value;
        if (!h)
            return nullptr;
        idx = (idx + 1u) & 0x3FFFFu;
    }
}

} // namespace

// @decomp va=0x14022bee0 symbol=DrawWorldRange_14022BEE0 status=cleaned name=sub_14022bee0 subsys=engine_core
extern "C" DECOMP_NOINLINE void DrawWorldRange_14022BEE0(int rangeIdx, u32 a2, u32 drawType0)
{
    if (g_pfnUseAltPath_14C1DF2F8())
    {
        QueueTriple_140269B00(nullptr, rangeIdx, static_cast<int>(a2), static_cast<int>(drawType0));
        return;
    }

    if (rangeIdx == -1 || !g_WorldRangeCount_14B37BD24)
        return;

    struct CMatRenderContextPtr
    {
        RenderContext* p;
        ~CMatRenderContextPtr() { p->vtbl->Release(p); }
    };
    CMatRenderContextPtr ctxPtr = { g_pMaterialSystem_14D40B378->vtbl->GetRenderContext(g_pMaterialSystem_14D40B378) };
    RenderContext* ctx = ctxPtr.p;
    ctx->vtbl->SetDepthMode(ctx, true);

    void* defaultShader = FindDefaultShader();
    WorldRange* range = &g_pWorldRanges_14B37BD18[rangeIdx];

    IndexLock lock;
    u16* idxPtr = ctx->vtbl->LockIndexBuf(ctx, &lock);
    u32 curIdx = range->startIdx;
    u32 batchedCount = 0;
    u16 batchedMat = 0xFFFF;

    while (curIdx != range->endIdx)
    {
        SurfItem* item = &g_pSurfItems_14B37BCB8[curIdx];
        if (item->type == 1)
        {
            DrawSurfPrim(
                ctx,
                defaultShader,
                &g_VbType0_14B37C390,
                item->firstVert,
                g_pIndexBufDescs_14B37BF88 + 32ULL * curIdx,
                item->primCount);
        }
        else if (item->type == 2)
        {
            if (idxPtr)
            {
                WorldModel* wm = g_WorldGlobals_141740D50.model;
                BspMesh* mesh = &wm->meshes[item->firstVert];
                u16 matIdx = mesh->matIdx;
                u32 triIndices = 3u * mesh->triCount;
                if (matIdx != batchedMat || triIndices + batchedCount > lock.maxIndices)
                {
                    if (batchedCount)
                    {
                        ctx->vtbl->UnlockIndexBuf(ctx, batchedCount);
                        MaterialSlot* ms = &g_pMatSlots_14B37DA68[item->matIdx];
                        void* sh = ms->mat->vtbl->GetShaderData(ms->mat, 0);
                        DrawBatched(ctx, sh, ms, DrawRange{ lock.baseIndex, batchedCount, 2 });
                        batchedCount = 0;
                        idxPtr = ctx->vtbl->LockIndexBuf(ctx, &lock);
                        matIdx = mesh->matIdx;
                        wm = g_WorldGlobals_141740D50.model;
                    }
                    batchedMat = matIdx;
                }
                memmove(idxPtr + batchedCount, wm->indices + mesh->firstIndex, 2ULL * triIndices);
                batchedCount += triIndices;
            }
        }
        else if (drawType0)
        {
            Material* mat = g_pMatSlots_14B37DA68[item->matIdx].mat;
            void* sh = mat->vtbl->GetShaderData(mat, 0);
            DrawSurfPrim(
                ctx,
                sh,
                &g_VbType1_14B37C4B0,
                item->firstVert,
                g_pIndexBufDescs_14B37BF88 + 32ULL * curIdx,
                item->primCount);
        }
        ++curIdx;
    }

    ctx->vtbl->UnlockIndexBuf(ctx, batchedCount);
    if (batchedCount)
    {
        MaterialSlot* ms = &g_pMatSlots_14B37DA68[batchedMat];
        void* sh = ms->mat->vtbl->GetShaderData(ms->mat, 0);
        DrawBatched(ctx, sh, ms, DrawRange{ lock.baseIndex, batchedCount, 2 });
    }

    ctx->vtbl->SetDepthMode(ctx, false);
}
