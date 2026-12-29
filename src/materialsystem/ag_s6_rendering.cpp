// Source Engine: Rendering helpers (occlusion query flush, VisQuery material initialization,
// camera render target cache lookup, and camera constant buffer upload).
#include "tier0/platform.h"

extern "C" {
    void* memcpy(void* dst, const void* src, size_t n);
    s32 memcmp(const void* a, const void* b, size_t n);
}

// =============================================================================
// 0x1403d1cf0: CMatRenderContext::vfunc_130 (214 B)
// =============================================================================
struct QueryBlock_3d1cf0
{
    void* queries[4];
    s32 cachedResult;         // 0x20
    u8 pad24[0x08];
    u8 pending[4];            // 0x2c
    QueryBlock_3d1cf0* next;  // 0x30
    QueryBlock_3d1cf0* prev;  // 0x38
};

struct IDeviceQuery_3d1cf0
{
    struct Vtbl
    {
        void* pad[29];
        s32 (*GetData)(IDeviceQuery_3d1cf0*, void*, s32*, s32, s32); // +0xe8
    }* vtbl;
};

extern IDeviceQuery_3d1cf0* g_pRenderDevice_3d1cf0; // 0x14d3f7f10

// Drains pending GPU occlusion queries in a block and clears their pending state.
// @decomp va=0x1403d1cf0 symbol=CMatRenderContext_vfunc_130 status=cleaned name=CMatRenderContext::vfunc_130 subsys=rendering
extern "C" DECOMP_NOINLINE void CMatRenderContext_vfunc_130(void* self, QueryBlock_3d1cf0* block)
{
    if (!block)
        return;
    if (block->next == block && block->prev != block)
        return;

    for (s32 i = 0; i < 4; ++i)
    {
        if (block->pending[i])
        {
            void* q = block->queries[i];
            s32 res;
            do
            {
                s32 data;
                s32 hr = g_pRenderDevice_3d1cf0->vtbl->GetData(g_pRenderDevice_3d1cf0, q, &data, 8, 0);
                if (hr == 0)
                    res = data;
                else
                    res = (hr == 1) ? -1 : -2;
            } while (res == -1);
        }
        block->pending[i] = 0;
    }
    block->cachedResult = -1;
}

// =============================================================================
// 0x140414df0: VisQuery_InitMaterial (297 B)
// =============================================================================
struct KeyValues_414df0
{
    u32 sym : 24;   // 0x00
    u32 type : 8;   // 0x03
    u32 pad04;      // 0x04
    u64 f08;        // 0x08
    u64 f10;        // 0x10
    u64 f18;        // 0x18
    u64 pad20;      // 0x20
    u16 f28;        // 0x28
    u16 nameHigh;   // 0x2a
    u32 pad2c;      // 0x2c
    u64 f30;        // 0x30
    u64 f38;        // 0x38
    u64 f40;        // 0x40
    u64 pad48;      // 0x48
};
static_assert(sizeof(KeyValues_414df0) == 0x50, "KeyValues_414df0");

struct IKeyValuesSystem_414df0
{
    struct Vtbl
    {
        void* pad0;
        void* (*AllocKeyValuesMemory)(IKeyValuesSystem_414df0*, s32); // +0x08
        void* pad2[8];
        s32 (*GetSymbolForStringCaseSensitive)(IKeyValuesSystem_414df0*, s32*, const char*, bool); // +0x50
    }* vtbl;
};

struct IMaterial_414df0
{
    struct Vtbl
    {
        void* pad0[12];
        void (*IncrementReferenceCount)(IMaterial_414df0*); // +0x60
        void* pad1[70];
        void (*Refresh)(IMaterial_414df0*);                 // +0x298
        void* pad2[15];
        u16 (*FindVar)(IMaterial_414df0*, const char*, bool*, bool); // +0x318
    }* vtbl;
};

struct IMaterialSystem_414df0
{
    struct Vtbl
    {
        void* pad0[101];
        IMaterial_414df0* (*CreateMaterial)(IMaterialSystem_414df0*, const char*, s32, KeyValues_414df0*); // +0x328
    }* vtbl;
};

extern IKeyValuesSystem_414df0 g_keyValuesSys_414df0; // 0x141f105c0
extern IMaterialSystem_414df0* g_pMaterialSystem_414df0; // 0x14d40b378
extern u16 g_visQueryMsaa_414df0;                     // 0x167208974
extern s16 g_visQueryVarIdx_414df0;                   // 0x167208976
extern IMaterial_414df0* g_pVisQueryMaterial_414df0;  // 0x167208978

static FORCEINLINE void KeyValues_Init_414df0(KeyValues_414df0* kv, const char* name)
{
    kv->sym = 0;
    kv->type = 0;
    *(u32*)&kv->f28 = 0;
    kv->f38 = 0;
    kv->f30 = 0;
    kv->f40 = 0;
    kv->f08 = 0;
    kv->f10 = 0;
    kv->f18 = 0;
    s32 handle = -1;
    s32 sym = g_keyValuesSys_414df0.vtbl->GetSymbolForStringCaseSensitive(
        &g_keyValuesSys_414df0, &handle, name, true);
    kv->sym = (u32)handle;
    kv->type = (u8)sym;
    kv->nameHigh = (u16)(sym >> 8);
}

// Creates and initializes the __visquery material and resolves its $multisampleCount parameter.
// @decomp va=0x140414df0 symbol=VisQuery_InitMaterial status=cleaned name=sub_140414df0 subsys=rendering
extern "C" DECOMP_NOINLINE void VisQuery_InitMaterial(u16 msaa)
{
    g_visQueryMsaa_414df0 = msaa;
    if (!msaa)
    {
        g_pVisQueryMaterial_414df0 = nullptr;
        g_visQueryVarIdx_414df0 = -1;
        return;
    }

    KeyValues_414df0* kv = (KeyValues_414df0*)g_keyValuesSys_414df0.vtbl->AllocKeyValuesMemory(
        &g_keyValuesSys_414df0, 0x50);
    if (kv)
        KeyValues_Init_414df0(kv, "VisQuery");
    else
        kv = nullptr;

    IMaterial_414df0* mat = g_pMaterialSystem_414df0->vtbl->CreateMaterial(
        g_pMaterialSystem_414df0, "__visquery", 0, kv);
    g_pVisQueryMaterial_414df0 = mat;
    mat->vtbl->IncrementReferenceCount(mat);
    g_pVisQueryMaterial_414df0->vtbl->Refresh(g_pVisQueryMaterial_414df0);
    g_visQueryVarIdx_414df0 = g_pVisQueryMaterial_414df0->vtbl->FindVar(
        g_pVisQueryMaterial_414df0, "$multisampleCount", nullptr, false);
}

// =============================================================================
// 0x1403e5cd0: GetCameraRenderTarget (235 B)
// =============================================================================
struct ITexture_3e5cd0
{
    struct Vtbl
    {
        void* pad0[14];
        void (*IncRef)(ITexture_3e5cd0*, s32); // +0x70
        void (*DecRef)(ITexture_3e5cd0*, s32); // +0x78
        void* pad1[14];
        void (*Release)(ITexture_3e5cd0*);     // +0xf0
    }* vtbl;
};

struct IMaterialSys_3e5cd0
{
    struct Vtbl
    {
        void* pad[111];
        ITexture_3e5cd0* (*FindTexture)(IMaterialSys_3e5cd0*, const char*, bool); // +0x378
    }* vtbl;
};

extern ITexture_3e5cd0* g_camRTs_3e5cd0[10];      // 0x1635a7540
extern IMaterialSys_3e5cd0* g_pMatSys_3e5cd0;     // 0x14d40b378
extern "C" void FormatStr12_2f32f0(char* buf, s32 len, const char* fmt, s32 idx); // 0x1402f32f0

// Lazily populates the 10 _rt_Camera%d texture references and returns the requested slot.
// @decomp va=0x1403e5cd0 symbol=GetCameraRenderTarget status=cleaned name=sub_1403e5cd0 subsys=rendering
extern "C" DECOMP_NOINLINE ITexture_3e5cd0* GetCameraRenderTarget(s32 idx)
{
    if (!g_camRTs_3e5cd0[0])
    {
        for (s32 i = 0; i < 10; ++i)
        {
            char name[12];
            FormatStr12_2f32f0(name, sizeof(name), "_rt_Camera%d", i);
            ITexture_3e5cd0* tex = g_pMatSys_3e5cd0->vtbl->FindTexture(g_pMatSys_3e5cd0, name, true);
            ITexture_3e5cd0* old = g_camRTs_3e5cd0[i];
            if (old != tex)
            {
                if (old && g_pMatSys_3e5cd0)
                {
                    old->vtbl->DecRef(old, -1);
                    g_camRTs_3e5cd0[i]->vtbl->Release(g_camRTs_3e5cd0[i]);
                    g_camRTs_3e5cd0[i] = nullptr;
                }
                g_camRTs_3e5cd0[i] = tex;
                if (tex)
                    tex->vtbl->IncRef(tex, -1);
            }
        }
    }
    return g_camRTs_3e5cd0[idx];
}

// =============================================================================
// 0x14040be10: UploadCameraCB (343 B)
// =============================================================================
struct Mat_40be10
{
    struct Vtbl
    {
        void* pad0[10];
        void* (*GetData)(Mat_40be10*, u32 key, u64* outSize); // +0x50
        void* pad1[32];
        u16 (*GetId)(Mat_40be10*, s32 slot);                  // +0x158
    }* vtbl;
};

struct D3DMapSub_40be10
{
    void* pData;
    u32 rowPitch;
    u32 depthPitch;
};

struct D3DCtx_40be10
{
    struct Vtbl
    {
        void* pad0[14];
        s32 (*Map)(D3DCtx_40be10*, void* res, u32 sub, u32 type, u32 flags, D3DMapSub_40be10* out); // +0x70
        void (*Unmap)(D3DCtx_40be10*, void* res, u32 sub); // +0x78
    }* vtbl;
};

struct CBSlot_40be10
{
    void* buffer;
    u8 pad08[0x18];
};
static_assert(sizeof(CBSlot_40be10) == 0x20, "CBSlot_40be10");

extern u16 g_cbCachedId_40be10;         // 0x141cfac9c
extern u8 g_cbShadow_40be10[];          // 0x141cfab9c
extern u64 g_cbRingIdx_40be10;          // 0x141cfab98
extern D3DCtx_40be10* g_pD3DCtx_40be10; // 0x14d3f7f10
extern CBSlot_40be10 g_cbPool_40be10[]; // 0x167198980
extern u32 g_renderSlot_40be10;         // 0x14198a0e0
extern u32 g_renderDirty_40be10;        // 0x141989d64

// Uploads camera constant buffer data (tag 'CMA') to the ring buffer when changed and tracks slot dirtiness.
// @decomp va=0x14040be10 symbol=UploadCameraCB status=cleaned name=sub_14040be10 subsys=rendering
extern "C" DECOMP_NOINLINE void UploadCameraCB(Mat_40be10* mat, u16 slot)
{
    u16 id = mat->vtbl->GetId(mat, 0);
    if (id != g_cbCachedId_40be10)
    {
        u64 size;
        void* data = mat->vtbl->GetData(mat, 0x414d43, &size);
        if (data)
        {
            u32 words = (u32)(size >> 2);
            if (words)
            {
                size_t bytes = (size_t)words << 2;
                if (memcmp(g_cbShadow_40be10, data, bytes))
                {
                    memcpy(g_cbShadow_40be10, data, bytes);
                    D3DMapSub_40be10 mapped;
                    g_pD3DCtx_40be10->vtbl->Map(
                        g_pD3DCtx_40be10, g_cbPool_40be10[g_cbRingIdx_40be10 & 0x7ff].buffer,
                        0, 4, 0, &mapped);
                    memcpy(mapped.pData, data, bytes);
                    g_pD3DCtx_40be10->vtbl->Unmap(
                        g_pD3DCtx_40be10, g_cbPool_40be10[g_cbRingIdx_40be10 & 0x7ff].buffer, 0);
                }
            }
        }
        g_cbCachedId_40be10 = id;
    }
    if (g_renderSlot_40be10 != (u32)slot)
    {
        g_renderDirty_40be10 |= 8;
        g_renderSlot_40be10 = (u32)slot;
    }
}
