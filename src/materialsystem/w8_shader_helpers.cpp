#include "tier0/platform.h"

namespace W8ShaderHelpers
{

struct ITexture
{
    void** vtbl;
};

struct ID3D11DeviceContext
{
    void** vtbl;
};

struct IMemAlloc
{
    void** vtbl;
};

struct ShaderParamEntry
{
    u16 pad00;
    u16 offset;         // +0x02
    u8 pad04;
    u8 flags;           // +0x05
};
static_assert(sizeof(ShaderParamEntry) == 6, "ShaderParamEntry size");

struct ShaderDesc
{
    ShaderParamEntry* params;   // +0x00
    u8* vars;                   // +0x08
};

struct ShaderInitCtx
{
    ShaderDesc* desc;   // +0x00
    u8 pad08[0x0C];
    u32 texGroupFlags;  // +0x14
};

struct MatSysTexMgr
{
    void** vtbl;
};

struct DrawCtx
{
    u8 pad00[0x10];
    void* cb10;         // +0x10
};

struct TexRecord
{
    u8 pad00[0x18];
    void* srvPtr18;     // +0x18
    u8 pad20[0x30];
    u16 isPtr50;        // +0x50
};

extern "C" ITexture* g_pErrorTex_14c1df3a8;
extern "C" MatSysTexMgr g_TexMgr_141985e20;
extern "C" IMemAlloc* g_pMemAlloc_14d40b538;
extern "C" IMemAlloc* CreateGlobalMemAlloc_140462930();

extern "C" ID3D11DeviceContext* g_pD3D11Ctx_14d3f7f10;
extern "C" u16 g_BaseTex2_141322df8;
extern "C" s16 g_TexBase_141322f68;
extern "C" u8* g_TexPages_167200588[];
extern "C" u64 g_DynCBCount_14d403210;

static FORCEINLINE void TexAddRef(ITexture* tex)
{
    typedef void (*Fn)(ITexture*, int);
    reinterpret_cast<Fn>(tex->vtbl[0x70 / 8])(tex, -1);
}

static FORCEINLINE void FreeStr(void* ptr)
{
    if (!g_pMemAlloc_14d40b538)
        g_pMemAlloc_14d40b538 = CreateGlobalMemAlloc_140462930();
    typedef void (*Fn)(IMemAlloc*, void*);
    reinterpret_cast<Fn>(g_pMemAlloc_14d40b538->vtbl[0x28 / 8])(g_pMemAlloc_14d40b538, ptr);
}

static FORCEINLINE TexRecord* GetTexRecord(s16 handle)
{
    s32 rel = handle - g_TexBase_141322f68;
    return reinterpret_cast<TexRecord*>(g_TexPages_167200588[static_cast<u32>(rel) >> 7] + (rel & 0x7F) * 0x58);
}

} // namespace W8ShaderHelpers
using namespace W8ShaderHelpers;

// Resolves a deferred cubemap texture string parameter (flag 0x80), adds a ref, and frees the temporary string.
// @decomp va=0x14041d320 symbol=LoadCubeMap_14041d320 status=cleaned name=LoadCubeMapParam subsys=rendering
extern "C" DECOMP_NOINLINE void LoadCubeMap_14041d320(ShaderInitCtx* ctx, int paramIdx)
{
    ShaderDesc* desc = ctx->desc;
    ShaderParamEntry* entry = &desc->params[paramIdx];
    ITexture** slot = reinterpret_cast<ITexture**>(desc->vars + entry->offset);
    if (entry->flags & 0x80)
    {
        entry->flags &= 0x7F;
        char* name = reinterpret_cast<char*>(*slot);
        if (name && name[0])
        {
            typedef ITexture* (*FindFn)(MatSysTexMgr*, void*, const char*, u32);
            ITexture* tex = reinterpret_cast<FindFn>(g_TexMgr_141985e20.vtbl[0x10 / 8])(&g_TexMgr_141985e20, desc->vars, name, 0x80010);
            *slot = tex;
            if (tex != reinterpret_cast<ITexture*>(-1))
                TexAddRef(tex);
            FreeStr(name);
            return;
        }
        *slot = nullptr;
    }
}

