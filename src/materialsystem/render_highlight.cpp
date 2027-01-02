// @decomp-flags /fp:precise /d2SSAOptimizer-
#include "tier0/platform.h"
#include <string.h>
#include <emmintrin.h>
#include <intrin.h>

namespace
{
struct Vec2 { float x, y; };
struct Vec3 { float x, y, z; };
struct Vec4 { float x, y, z, w; };

struct MappedSubresource
{
    void* pData;
    u32 rowPitch;
    u32 depthPitch;
};

struct DeviceContext
{
    struct Methods
    {
        void* pad00[7];
        void (*VSSetConstantBuffers)(DeviceContext*, u32, u32, void* const*);
        void (*PSSetShaderResources)(DeviceContext*, u32, u32, void* const*);
        void (*PSSetShader)(DeviceContext*, void*, void* const*, u32);
        void* pad50;
        void (*VSSetShader)(DeviceContext*, void*, void* const*, u32);
        void* pad60[2];
        int (*Map)(DeviceContext*, void*, u32, u32, u32, MappedSubresource*);
        void (*Unmap)(DeviceContext*, void*, u32);
        void (*PSSetConstantBuffers)(DeviceContext*, u32, u32, void* const*);
        void (*IASetInputLayout)(DeviceContext*, void*);
        void (*IASetVertexBuffers)(DeviceContext*, u32, u32, void* const*, const u32*, const u32*);
        void (*IASetIndexBuffer)(DeviceContext*, void*, u32, u32);
        void* padA0;
        void (*DrawInstanced)(DeviceContext*, u32, u32, u32, u32);
        void* padB0[2];
        void (*IASetPrimitiveTopology)(DeviceContext*, u32);
        void (*VSSetShaderResources)(DeviceContext*, u32, u32, void* const*);
        void* padD0[(0x228 - 0xd0) / 8];
        void (*CSSetShader)(DeviceContext*, void*, void* const*, u32);
    }* methods;
};

struct ShaderVariant
{
    void* d3dShader;
    void* pad;
};

struct ShaderObj
{
    void* pad0;
    u8 type;
    u8 pad9[7];
    ShaderVariant* variants;
};

struct HighlightShaders
{
    u8 pad[0xa0];
    ShaderObj* slot[5];
};

struct Highlight
{
    void* header;
    void* objects;
    void* objectsView;
    void* tiles;
    void* tilesView;
    void* tilesWrite;
    void* ids;
    void* idsView;
    s16 id;
    s16 color;
    s16 depth;
    s16 horizontal;
    s16 vertical;
    u16 width;
    u16 height;
    u16 columns;
    u16 rows;
    u8 pad52[6];
    u16* shaderStates;
    HighlightShaders* shaders;
};

struct HighlightSrcObj
{
    Vec4 insideColor;
    Vec4 outlineColor;
    float insideAlpha;
    float outlineRadius;
    float outlineAlpha;
    u8 insideFunction;
    u8 outlineFunction;
    u8 pad2e;
    u8 entityVisible;
    u8 afterPostProcess;
    u8 fadeNear;
    u8 fadeFar;
    u8 threatVision;
};

struct HighlightGPUEntry
{
    Vec4 insideColor;
    Vec4 outlineColor;
    u32 flags;
    float insideAlpha;
    float outlineAlpha;
    float outlineRadius;
};

struct HighlightViewData
{
    float m00, m04, m08, m0c;
    float m10, m14, m18, m1c;
    float m20, m24, m28, m2c;
    float m30, m34, m38, m3c;
    u8 pad40[0x40];
    float proj00;
    u8 pad84[0x10];
    float proj11;
    u8 pad98[0x100];
    u32 viewParam198;
    u32 pad19c;
    int vpX;
    int vpY;
    int vpWidth;
    int vpHeight;
    u8 pad1b0[0x50];
    Vec4 threatParams200;
    u32 threatParam210;
    u32 threatParam214;
    u32 threatParam218;
    u32 threatParam21c;
    Vec2 threatParam220;
    u32 threatParam228;
    u32 threatParam22c;
    u8 pad230[0x1c240 - 0x230];
    HighlightSrcObj* objects[255];
    u32 pad1ca38;
    u32 objectCount;
    u32 frameParam1ca40;
    u32 pad1ca44;
    u32 frameParam1ca48;
};

struct HeaderCB
{
    float r0x, r0y, r0z, r0w;
    float r1x, r1y, r1z, r1w;
    float r2x, r2y, r2z, r2w;
    u32 columns;
    u32 rows;
    float tileScaleX;
    float tileScaleY;
    float invHalfW;
    float invHalfH;
    float invProjX;
    float invProjY;
    u32 frameParam1ca40;
    u32 frameParam1ca48;
    u32 viewParam198;
    u32 threatParam210;
    Vec4 threatParams200;
    u32 threatParam214;
    Vec2 threatParam220;
    u32 threatParam228;
    u32 threatParam22c;
    u32 threatParam218;
    u32 threatParam21c;
    int vpW;
    int vpH;
    Vec3 threatColor;
};

struct DataTableCol
{
    const char* name;
    s32 type;
    s32 offset;
};

struct DataTableDT
{
    s32 colCount;
    s32 rowCount;
    DataTableCol* cols;
    u8* rowData;
    u8 pad18[8];
    s32 rowStride;
};

struct ColorPaletteState
{
    DataTableDT* table;
    s32 colIndex;
};

struct Bindings
{
    void* targets[8];
    byte pad[120];
    int count;
    byte reserved[20];
};

struct RenderState
{
    byte pad[40];
    Bindings bindings;
};

struct Binding
{
    s16* handles;
    u32 targetCount;
    s16 depth;
    void** views;
    u32 viewCount, first;
    int flags, x, y, w, h;
};

struct Viewport
{
    float x, y, width, height, minDepth, maxDepth;
};

struct TexEntry
{
    u8 pad00[0x18];
    void* srv;
    u8 pad20[0x30];
    u16 flag50;
    u8 pad52[6];
};

struct Setting
{
    u8 pad[0x6c];
    int ivalue;
};

extern "C" DeviceContext* g_Context_14D3F7F10;
extern "C" u16 g_rtHandle0_14D3F7F28;
extern "C" void* g_Material_141989BE0;
extern "C" ColorPaletteState g_ColorPaletteState_167ED8588;
extern "C" const s32 g_HighlightPassShaders_14130A900[3];
extern "C" RenderState g_State_14D3FC740;
extern "C" Bindings g_Saved_1671FE420;
extern "C" s32 g_ActiveTopology_14D3FC83C;
extern "C" void* g_GlobalCB_14D3F7EB0;
extern "C" s16 g_TextureBase_141322F68;
extern "C" TexEntry** g_TexturePages_167200588;
extern "C" Setting* g_HighlightDebug_141987E18;

extern "C" void InitHighlightShaders_1403F6200(Highlight*);
extern "C" void ShaderAPI_UnbindAllShaders_140418BE0();
extern "C" s32 DataTable_FindStringRow_140841f60(DataTableDT*, s32, const char*);
extern "C" void SetRenderShaderState_14041AF20(u16);
extern "C" void SetTargets_140413C20(Binding*, Viewport*);
extern "C" void SetBindings_140413660(Bindings*);

static FORCEINLINE void BindShader(ShaderObj* shader, u32 variantIdx)
{
    switch (shader->type)
    {
    case 0:
        g_Context_14D3F7F10->methods->PSSetShader(g_Context_14D3F7F10, shader->variants[variantIdx].d3dShader, nullptr, 0);
        break;
    case 1:
        g_Context_14D3F7F10->methods->VSSetShader(g_Context_14D3F7F10, shader->variants[variantIdx].d3dShader, nullptr, 0);
        break;
    case 5:
        g_Context_14D3F7F10->methods->CSSetShader(g_Context_14D3F7F10, shader->variants[variantIdx].d3dShader, nullptr, 0);
        break;
    }
}

static FORCEINLINE void* GetTexSRV(s16 handle)
{
    u64 idx = static_cast<u32>(handle - g_TextureBase_141322F68);
    void* srv = g_TexturePages_167200588[idx >> 7][idx & 127].srv;
    if (g_TexturePages_167200588[idx >> 7][idx & 127].flag50)
        srv = *reinterpret_cast<void**>(srv);
    return srv;
}

static FORCEINLINE float FloatMin(float a, float b)
{
    return _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(a), _mm_set_ss(b)));
}

static FORCEINLINE float FloatMax(float a, float b)
{
    return _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(a), _mm_set_ss(b)));
}

static FORCEINLINE float Clamp01(float v)
{
    return FloatMin(FloatMax(v, 0.0f), 1.0f);
}

static FORCEINLINE const Vec3* GetPaletteColorPtr(DataTableDT* table, const char* name)
{
    if (!table)
        return nullptr;

    s32 colCount = table->colCount;
    s32 row;
    if (colCount <= 0)
        row = -1;
    else if (table->cols[0].type != 4)
        row = -1;
    else
        row = DataTable_FindStringRow_140841f60(table, 0, name);

    if (static_cast<u32>(row) >= static_cast<u32>(table->rowCount))
        return nullptr;

    s32 col = g_ColorPaletteState_167ED8588.colIndex;
    if (static_cast<u32>(col) >= static_cast<u32>(colCount))
        return nullptr;

    DataTableCol* colDesc = &table->cols[col];
    if (colDesc->type != 3)
        return nullptr;

    return reinterpret_cast<const Vec3*>(
        table->rowData + static_cast<s64>(table->rowStride * row) + colDesc->offset);
}

static FORCEINLINE void* MapDiscard(void* buf)
{
    MappedSubresource mapped;
    g_Context_14D3F7F10->methods->Map(g_Context_14D3F7F10, buf, 0, 4, 0, &mapped);
    return mapped.pData;
}

static FORCEINLINE void UnbindPSSRV(u32 slot)
{
    void* nullSrv = nullptr;
    g_Context_14D3F7F10->methods->PSSetShaderResources(g_Context_14D3F7F10, slot, 1, &nullSrv);
}

static FORCEINLINE void SetRenderTargetHelper(Highlight* self, u32 pass, const HighlightViewData* view, s16* targetHandle)
{
    g_Saved_1671FE420 = g_State_14D3FC740.bindings;
    Viewport vp;
    vp.minDepth = 0.0f;
    vp.maxDepth = 1.0f;

    Binding binding;
    memset(&binding, 0, sizeof(binding));
    if (view)
    {
        binding.depth = -2;
        float vx = static_cast<float>(view->vpX);
        binding.targetCount = 1;
        binding.flags = 0;
        float vy = static_cast<float>(view->vpY);
        float vw = static_cast<float>(view->vpWidth);
        float vh = static_cast<float>(view->vpHeight);
        vp.x = vx;
        vp.y = vy;
        vp.width = vw;
        vp.height = vh;
        binding.x = static_cast<int>(static_cast<u32>(vx));
        binding.y = static_cast<int>(static_cast<u32>(vy));
        binding.w = static_cast<int>(static_cast<u32>(vw));
        binding.h = static_cast<int>(static_cast<u32>(vh));
        switch (pass)
        {
        case 0: binding.handles = &self->horizontal; break;
        case 1: binding.handles = &self->vertical; break;
        case 2: binding.handles = &self->color; break;
        }
    }
    else
    {
        binding.handles = targetHandle;
        binding.flags = 0;
        binding.x = 0;
        binding.depth = self->depth;
        binding.targetCount = 1;
        binding.y = 0;
        binding.w = -1;
        binding.h = -1;
    }
    SetTargets_140413C20(&binding, &vp);
}
}

// @decomp va=0x1403f6c60 symbol=RenderHighlight_1403F6C60 status=cleaned name=RenderHighlight subsys=rendering
extern "C" DECOMP_NOINLINE void RenderHighlight_1403F6C60(Highlight* self, HighlightViewData* view)
{
    if (!self->shaderStates)
        InitHighlightShaders_1403F6200(self);

    s16 savedRT = static_cast<s16>(g_rtHandle0_14D3F7F28);
    g_Material_141989BE0 = nullptr;
    ShaderAPI_UnbindAllShaders_140418BE0();

    // Upload per-frame camera, viewport, and threat-vision parameters
    HeaderCB* cb = static_cast<HeaderCB*>(MapDiscard(self->header));

    float neg10 = -view->m10;
    float neg14 = -view->m14;
    float neg18 = -view->m18;
    cb->r0x = view->m20;
    cb->r0y = view->m30;
    cb->r0z = neg10;
    cb->r0w = view->m00;
    cb->r1x = view->m24;
    cb->r1y = view->m34;
    cb->r1z = neg14;
    cb->r1w = view->m04;
    cb->r2x = view->m28;
    cb->r2y = view->m38;
    cb->r2z = neg18;
    cb->r2w = view->m08;

    cb->columns = self->columns;
    cb->rows = self->rows;
    cb->tileScaleX = 32.0f / static_cast<float>(view->vpWidth);
    cb->tileScaleY = 32.0f / static_cast<float>(view->vpHeight);
    cb->invHalfW = 2.0f / static_cast<float>(view->vpWidth);
    cb->invHalfH = 2.0f / static_cast<float>(view->vpHeight);
    cb->invProjX = 1.0f / view->proj00;
    cb->invProjY = 1.0f / view->proj11;
    cb->frameParam1ca40 = view->frameParam1ca40;
    cb->frameParam1ca48 = view->frameParam1ca48;
    cb->viewParam198 = view->viewParam198;
    u32 threatParam210;
    _addcarry_u32(0, view->threatParam210, 0, &threatParam210);
    DataTableDT* table = g_ColorPaletteState_167ED8588.table;
    cb->threatParam210 = threatParam210;
    _mm_storeu_si128(reinterpret_cast<__m128i*>(&cb->threatParams200), _mm_castps_si128(_mm_loadu_ps(&view->threatParams200.x)));
    cb->threatParam214 = view->threatParam214;
    cb->threatParam220 = view->threatParam220;
    cb->threatParam228 = view->threatParam228;
    cb->threatParam22c = view->threatParam22c;
    cb->threatParam218 = view->threatParam218;
    cb->threatParam21c = view->threatParam21c;
    cb->vpW = view->vpWidth;
    cb->vpH = view->vpHeight;

    Vec3 color;
    if (const Vec3* val = GetPaletteColorPtr(table, "THREAT_VISION"))
        color = *val;
    else
        color = Vec3{ 0.0f, 0.0f, 0.0f };
    Vec3 scaledColor;
    scaledColor.x = color.x / 255.0f;
    scaledColor.y = color.y / 255.0f;
    scaledColor.z = color.z / 255.0f;
    cb->threatColor = scaledColor;

    g_Context_14D3F7F10->methods->Unmap(g_Context_14D3F7F10, self->header, 0);

    // Upload per-object highlight descriptors and track maximum blur radius
    float maxRadius = 0.0f;
    HighlightGPUEntry* dst = static_cast<HighlightGPUEntry*>(MapDiscard(self->objects));
    for (u32 i = 0; i < view->objectCount; )
    {
        u32 cur;
        _addcarry_u32(0, i, 0, &cur);
        ++i;
        const HighlightSrcObj* src = view->objects[cur];
        memcpy(&dst[i], src, 32);
        dst[i].insideAlpha = Clamp01(src->insideAlpha);
        dst[i].outlineAlpha = Clamp01(src->outlineAlpha);
        float r = FloatMin(src->outlineRadius, 8.0f);
        dst[i].outlineRadius = r;
        maxRadius = FloatMax(maxRadius, r);
        u32 flags = ((static_cast<u32>(src->outlineFunction) << 12) | src->insideFunction) << 8;
        flags |= (src->threatVision ? 0x10 : 0);
        flags |= (src->fadeFar ? 0x08 : 0);
        flags |= (src->fadeNear ? 0x04 : 0);
        flags |= (src->afterPostProcess ? 0x02 : 0);
        flags |= (src->entityVisible != 0);
        dst[i].flags = flags;
    }
    g_Context_14D3F7F10->methods->Unmap(g_Context_14D3F7F10, self->objects, 0);

    u32 radiusIdx = static_cast<u32>(maxRadius + 0.5f);
    {
    void* nullVsSrvs[2];

    // Execute horizontal gather, vertical gather, and final composite passes
    for (u32 pass = 0; pass < 3; ++pass)
    {
        bool isBlurPass = (pass < 2);
        SetRenderShaderState_14041AF20(self->shaderStates[0]);
        BindShader(self->shaders->slot[1], 0);
        u32 variant = isBlurPass ? radiusIdx : 0;
        BindShader(self->shaders->slot[g_HighlightPassShaders_14130A900[pass]], variant);

        SetRenderTargetHelper(self, pass, view, nullptr);

        g_Context_14D3F7F10->methods->IASetInputLayout(g_Context_14D3F7F10, nullptr);
        g_Context_14D3F7F10->methods->IASetVertexBuffers(g_Context_14D3F7F10, 0, 0, nullptr, nullptr, nullptr);
        g_Context_14D3F7F10->methods->IASetIndexBuffer(g_Context_14D3F7F10, nullptr, 0x39, 0);
        if (g_ActiveTopology_14D3FC83C != 5)
        {
            g_ActiveTopology_14D3FC83C = 5;
            g_Context_14D3F7F10->methods->IASetPrimitiveTopology(g_Context_14D3F7F10, 5);
        }

        g_Context_14D3F7F10->methods->PSSetConstantBuffers(g_Context_14D3F7F10, 0, 1, &self->header);
        g_Context_14D3F7F10->methods->VSSetConstantBuffers(g_Context_14D3F7F10, 0, 1, &self->header);
        g_Context_14D3F7F10->methods->PSSetConstantBuffers(g_Context_14D3F7F10, 1, 1, &g_GlobalCB_14D3F7EB0);

        void* srv0 = GetTexSRV(self->id);
        g_Context_14D3F7F10->methods->PSSetShaderResources(g_Context_14D3F7F10, 0, 1, &srv0);
        u32 depthHandle;
        _addcarry_u32(0, static_cast<u32>(static_cast<s32>(self->depth)), 0, &depthHandle);
        void* srv1 = GetTexSRV(static_cast<s16>(depthHandle));
        g_Context_14D3F7F10->methods->PSSetShaderResources(g_Context_14D3F7F10, 1, 1, &srv1);
        if (pass == 1)
        {
            void* srv4 = GetTexSRV(self->horizontal);
            g_Context_14D3F7F10->methods->PSSetShaderResources(g_Context_14D3F7F10, 4, 1, &srv4);
        }
        else if (pass == 2)
        {
            void* srv5 = GetTexSRV(self->vertical);
            g_Context_14D3F7F10->methods->PSSetShaderResources(g_Context_14D3F7F10, 5, 1, &srv5);
            void* srv7 = GetTexSRV(savedRT);
            g_Context_14D3F7F10->methods->PSSetShaderResources(g_Context_14D3F7F10, 7, 1, &srv7);
        }

        void* vsSrvs[2] = { self->tilesView, self->idsView };
        g_Context_14D3F7F10->methods->VSSetShaderResources(g_Context_14D3F7F10, 2, 2, vsSrvs);
        g_Context_14D3F7F10->methods->PSSetShaderResources(g_Context_14D3F7F10, 6, 1, &self->objectsView);

        g_Context_14D3F7F10->methods->DrawInstanced(g_Context_14D3F7F10, 4, self->columns * self->rows, 0, 0);

        UnbindPSSRV(0);
        UnbindPSSRV(1);
        if (pass == 1)
        {
            UnbindPSSRV(4);
        }
        else if (pass == 2)
        {
            UnbindPSSRV(5);
            UnbindPSSRV(7);
        }
        memset(nullVsSrvs, 0, sizeof(nullVsSrvs));
        g_Context_14D3F7F10->methods->VSSetShaderResources(g_Context_14D3F7F10, 2, 2, nullVsSrvs);
        g_Context_14D3F7F10->methods->PSSetShaderResources(g_Context_14D3F7F10, 6, 1, nullVsSrvs);

        SetBindings_140413660(&g_Saved_1671FE420);
    }

    // Optional debug tile-visualization pass
    if (g_HighlightDebug_141987E18->ivalue)
    {
        SetRenderTargetHelper(self, 0, nullptr, &self->id);

        SetRenderShaderState_14041AF20(self->shaderStates[1]);
        BindShader(self->shaders->slot[1], 0);
        BindShader(self->shaders->slot[0], 0);

        g_Context_14D3F7F10->methods->IASetInputLayout(g_Context_14D3F7F10, nullptr);
        g_Context_14D3F7F10->methods->IASetVertexBuffers(g_Context_14D3F7F10, 0, 0, nullptr, nullptr, nullptr);
        g_Context_14D3F7F10->methods->IASetIndexBuffer(g_Context_14D3F7F10, nullptr, 0x39, 0);
        if (g_ActiveTopology_14D3FC83C != 5)
        {
            g_ActiveTopology_14D3FC83C = 5;
            g_Context_14D3F7F10->methods->IASetPrimitiveTopology(g_Context_14D3F7F10, 5);
        }

        g_Context_14D3F7F10->methods->VSSetConstantBuffers(g_Context_14D3F7F10, 0, 1, &self->header);
        void* vsSrvs[2] = { self->tilesView, self->idsView };
        g_Context_14D3F7F10->methods->VSSetShaderResources(g_Context_14D3F7F10, 2, 2, vsSrvs);
        g_Context_14D3F7F10->methods->DrawInstanced(g_Context_14D3F7F10, 4, self->columns * self->rows, 0, 0);
        memset(nullVsSrvs, 0, sizeof(nullVsSrvs));
        g_Context_14D3F7F10->methods->VSSetShaderResources(g_Context_14D3F7F10, 2, 2, nullVsSrvs);

        SetBindings_140413660(&g_Saved_1671FE420);
    }
    }

    ShaderAPI_UnbindAllShaders_140418BE0();
}
