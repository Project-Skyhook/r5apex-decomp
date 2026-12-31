// @decomp-ltcg
// @decomp-flags /GA
#include "tier0/platform.h"

namespace
{

struct MeshDesc
{
    u8 data[0x10];
};

struct VertexFormat
{
    u8 data[0x30];
};

struct BrushView
{
    u8 pad00[0x22];
    u8 mode;
};

struct MaterialVtbl
{
    u8 pad00[0xe0];
    void* (__cdecl* GetPassMaterial)(void* self, u32 pass);
};

struct Material
{
    MaterialVtbl* vtbl;
};

struct MaterialSystemVtbl
{
    u8 pad00[0xe8];
    BrushView* (__cdecl* GetBrushView)(void* self);
};

struct MaterialSystem
{
    MaterialSystemVtbl* vtbl;
};

struct EntityVtbl
{
    u8 pad00[0x20];
    void* (__cdecl* GetProxy)(void* self);
};

struct Entity
{
    EntityVtbl* vtbl;
};

struct RenderContextVtbl
{
    u8 pad00[0x10];
    void (__cdecl* SetLightingHandle)(void* self, void* handle, u16 id); // +0x10
    u8 pad18[0x80];
    void (__cdecl* Bind)(void* self, Material* mat, void* proxy);        // +0x98
    void (__cdecl* SetSurfaceHandle)(void* self, s32 handle);            // +0xa0
    u8 padA8[0x208];
    u16* (__cdecl* LockIndices)(void* self, u32 count, MeshDesc* desc);  // +0x2b0
    u8 pad2B8[0x08];
    void (__cdecl* UnlockIndices)(void* self, u32 count);                // +0x2c0
    u8 pad2C8[0x18];
    void (__cdecl* Draw)(void* self, const VertexFormat* fmt, s32 stride, MeshDesc* desc, void* extra); // +0x2e0
};

struct RenderContext
{
    RenderContextVtbl* vtbl;
};

struct BrushGroup
{
    u16 firstSurf; // +0x00
    u16 surfCount; // +0x02
    u16 matIdx;    // +0x04
    u16 triCount;  // +0x06
    u32 pad08;     // +0x08
};
static_assert(sizeof(BrushGroup) == 0x0c, "BrushGroup size");

struct BrushSurface
{
    u32 flags;      // +0x00
    u32 firstIndex; // +0x04
    u16 triCount;   // +0x08
    u16 pad0A;      // +0x0a
    u32 pad0C;      // +0x0c
    Material* mat;  // +0x10
};
static_assert(sizeof(BrushSurface) == 0x18, "BrushSurface size");

struct BrushBatch
{
    BrushGroup* groups;     // +0x00
    u8 pad08[0x28];
    BrushSurface* surfaces; // +0x30
    u8 pad38[0x06];
    s16 firstGroup;         // +0x3e
    s16 lastGroup;          // +0x40
};

struct BrushMatDesc
{
    u8 pad00[0x0c];
    s32 stride;             // +0x0c
    u8 pad10[0x10];
};
static_assert(sizeof(BrushMatDesc) == 0x20, "BrushMatDesc size");

struct BrushData
{
    u8 pad00[0x78];
    BrushSurface* surfaces; // +0x78
    u8 pad80[0x18];
    u16* indices;           // +0x98
    u8 padA0[0x08];
    u64* active;            // +0xa8
    u8 padB0[0x08];
    BrushMatDesc* matDescs; // +0xb8
};

struct BrushMaterial
{
    u8 data[0x20];
};

extern "C"
{
    extern MaterialSystem* g_Materials_14D40B378;
    extern BrushData* g_BrushData_141740D58;
    extern BrushMaterial* g_BrushMaterials_14B37DA68;
    extern VertexFormat g_VertexFormats_14B37BD80[4];
    extern s32 g_FmtStrideMul_1412FF3D0[4];

    BrushBatch* GetBrushBatch_1401F9E70(const void* model);
    void* memcpy_14119E100(void* dst, const void* src, size_t size);
    void SetSurfaceActive_14027E0C0(u32 index, s32 state);
    void SetBrushLightmap_14022E520(RenderContext* ctx, const BrushMaterial* mat);
}

static DECOMP_NOINLINE void WriteSurfaceIndices_1401F9BF0(u16* dst, const u16* src, u64, s64 count)
{
    memcpy_14119E100(dst, src, count * 2);
}

__declspec(dllexport) void WriteSurfaceIndices_Keep_1401F9BF0(u16* dst, const u16* src, u64 u, s64 count)
{
    WriteSurfaceIndices_1401F9BF0(dst, src, u, count);
}

} // namespace

// @decomp va=0x1401fa5c0 symbol=DrawBrushModel_1401FA5C0 status=cleaned name=DrawBrushModel_1401FA5C0 subsys=engine_core
extern "C" DECOMP_NOINLINE void DrawBrushModel_1401FA5C0(RenderContext* ctx, Entity* ent, const void* model, u32 flags)
{
    BrushBatch* batch = GetBrushBatch_1401F9E70(model);
    if (!batch)
        return;

    u32 skipOverlay = flags & 0x2c000000u;
    u32 pass = skipOverlay ? ((flags >> 26) & 3u) : 0;

    bool wireframe;
    if (g_Materials_14D40B378->vtbl->GetBrushView(g_Materials_14D40B378)->mode == 1 || skipOverlay)
    {
        wireframe = true;
        ctx->vtbl->SetSurfaceHandle(ctx, -1);
        ctx->vtbl->SetLightingHandle(ctx, nullptr, 0xffff);
    }
    else
    {
        wireframe = false;
    }

    void* proxy = ent ? ent->vtbl->GetProxy(ent) : nullptr;
    s32 start = (flags & 1u) ? 0 : batch->firstGroup;
    s32 end = (flags & 2u) ? batch->lastGroup : batch->firstGroup;
    BrushGroup* g = &batch->groups[start];

    for (s32 i = start; i != end; ++i, ++g)
    {
        BrushSurface* baseSurf = &batch->surfaces[g->firstSurf];
        u32 fmtIdx = ((((~baseSurf->flags) >> 1) & 1u) ^ baseSurf->flags) & 3u;
        s32 stride = g_BrushData_141740D58->matDescs[g->matIdx].stride * g_FmtStrideMul_1412FF3D0[fmtIdx];
        MeshDesc desc;
        u16* dst = ctx->vtbl->LockIndices(ctx, g->triCount * 3u, &desc);
        if (!dst)
            break;

        s32 baseIdx = static_cast<s32>(baseSurf - g_BrushData_141740D58->surfaces);
        s64 outCount = 0;
        u16* srcIndices = g_BrushData_141740D58->indices;
        for (u32 j = 0; j < g->surfCount; ++j)
        {
            BrushSurface* s = &baseSurf[j];
            WriteSurfaceIndices_1401F9BF0(dst + outCount, srcIndices + s->firstIndex, 0, s->triCount * 3ll);
            outCount += s->triCount * 3ll;
            u32 curIdx = static_cast<u32>(baseIdx + j);
            if (!skipOverlay && (g_BrushData_141740D58->active[curIdx >> 6] & (1ull << (curIdx & 63))))
                SetSurfaceActive_14027E0C0(curIdx, 1);
        }

        ctx->vtbl->UnlockIndices(ctx, static_cast<u32>(outCount));
        Material* mat = baseSurf->mat;
        if (skipOverlay)
            mat = static_cast<Material*>(mat->vtbl->GetPassMaterial(mat, pass));
        else if (!wireframe)
            SetBrushLightmap_14022E520(ctx, &g_BrushMaterials_14B37DA68[g->matIdx]);

        ctx->vtbl->Bind(ctx, mat, proxy);
        ctx->vtbl->Draw(ctx, &g_VertexFormats_14B37BD80[fmtIdx], stride, &desc, nullptr);
    }
}
