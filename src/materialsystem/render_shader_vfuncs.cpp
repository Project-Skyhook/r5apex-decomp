// Shader parameter loading and virtual methods for Sky, Water, TSAA, and Basic shaders.

#include "tier0/platform.h"
#include <emmintrin.h>
#include <cstring>

// --- shaders_v6 ---
namespace detail_shaders_v6
{
namespace SkyShader
{

struct MaterialVar;

struct ShaderParamDesc
{
    u8 pad0[0x11];
    u8 flags11;          // 0x11
    u8 pad12[0x05];
    u8 flags17;          // 0x17
    u8 pad18[0x1A];
    u16 textureOffset;   // 0x32
    u8 pad34;
    u8 textureFlags;     // 0x35
    u8 pad36[0x24];
    u16 waterVarOffset;  // 0x5A
    u16 waterTexOffset;  // 0x5C
    u8 waterTexType;     // 0x5E
    u8 pad5F[0x13];
    u16 refractVarOffset;// 0x72
    u16 refractTexOffset;// 0x74
    u8 refractTexType;   // 0x76
};

struct ShaderParams
{
    u32 flags;           // 0x00
    u32 flags2;          // 0x04
    u8 pad08[0x48];
    u64 skyTex;          // 0x50
    u8 pad58[0x04];
    u32 waterColor[3];   // 0x5C..0x64
    u32 pad68;
    u32 tintOrAlpha;     // 0x6C
    u8 pad70[0x10];
    const char* waterTexName; // 0x80
    u8 pad88[0x28];
    const char* refractTexName; // 0xB0
    u8 padB8[0x28];
    u32 paramE0;         // 0xE0
    u32 paramE4;         // 0xE4
    u32 paramE8;         // 0xE8
    u8 padEC[0x14];
    u32 refractFlag;     // 0x100
    u8 pad104[0x24];
    u32 savedColor[3];   // 0x128..0x130
    u32 waterFlag134;    // 0x134
};

struct ShaderMaterial
{
    ShaderParamDesc* desc; // 0x00
    ShaderParams* params;  // 0x08
    u32 pad10;
    u32 texGroup;          // 0x14
};

struct ShaderContext
{
    ShaderMaterial* mat;   // 0x00
    u8 pad08[0x0C];
    u32 texGroup;          // 0x14
};

struct ShaderFlags
{
    u8 pad0[0x06];
    u8 f6;               // 0x06
    u8 pad7[0x02];
    u8 f9;               // 0x09
    u8 padA[0x04];
    u8 fE;               // 0x0E
    u8 fF;               // 0x0F
    u8 pad10[0x03];
    u8 f13;              // 0x13
    u8 pad14[0x17];
    u8 f2B;              // 0x2B
};

struct GlobalConfig
{
    u8 pad0[0x6C];
    u32 useAltSky;       // 0x6C
};

struct IMemAlloc
{
    void** vtbl;
};

struct ITexture
{
    void** vtbl;
};

struct ITextureManager
{
    void** vtbl;
};

extern "C" void SetShaderFlag_1403DD8C0(ShaderMaterial* mat, int flag);
extern "C" void SetShaderTextureFlag_14041D120(ShaderContext* ctx, int slot, int flags, bool enable);
extern "C" int StrCmpIC_140466D30(const char* a, const char* b);
extern "C" const char* GetVarString_1403DD040(void* varDesc, ShaderParams* params);
extern "C" IMemAlloc* CreateGlobalMemAlloc_140462930();

extern "C" u8 g_ShaderRefractCheck;
extern "C" GlobalConfig* g_pShaderGlobalConfig;
extern "C" IMemAlloc* g_pMemAlloc;
extern "C" ITextureManager g_TextureManager;
extern "C" const char g_szRefractCompare[];

} // namespace SkyShader
using namespace SkyShader;

// Enables texture flag 0x80000 on slot 9 and lazily resolves the sky texture parameter name into a ref-counted ITexture pointer.
// @decomp va=0x140423a30 symbol=Sky_InitTextureSlot9 status=cleaned name=Sky::CShader::InitTextureSlot9 subsys=rendering
extern "C" DECOMP_NOINLINE void Sky_InitTextureSlot9(void* self, ShaderContext* ctx)
{
    SetShaderTextureFlag_14041D120(ctx, 9, 0x80000, true);
    ShaderMaterial* mat = ctx->mat;
    ShaderParamDesc* d = mat->desc;
    const char** slot = reinterpret_cast<const char**>(reinterpret_cast<u8*>(mat->params) + d->textureOffset);
    if (d->textureFlags & 0x80u)
    {
        d->textureFlags &= 0x7Fu;
        const char* name = *slot;
        if (name && name[0])
        {
            typedef ITexture* (*FindTexFn)(ITextureManager*, const char*, u32, u32, u32);
            ITexture* tex = reinterpret_cast<FindTexFn>(g_TextureManager.vtbl[0])(
                &g_TextureManager, name, ctx->texGroup, 0, 0);
            *slot = reinterpret_cast<const char*>(tex);
            typedef void (*AddRefFn)(ITexture*, int);
            reinterpret_cast<AddRefFn>(tex->vtbl[0x70 / 8])(tex, -1);
            if (!g_pMemAlloc)
                g_pMemAlloc = CreateGlobalMemAlloc_140462930();
            typedef void (*FreeFn)(IMemAlloc*, const void*);
            reinterpret_cast<FreeFn>(g_pMemAlloc->vtbl[0x28 / 8])(g_pMemAlloc, name);
        }
        else
        {
            *slot = nullptr;
        }
    }
}
} // namespace detail_shaders_v6

// --- shader_helpers ---
namespace detail_shader_helpers
{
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
} // namespace detail_shader_helpers

// --- shader_small ---
namespace detail_shader_small
{
namespace W8ShaderSmall
{

struct MaterialVarBase
{
    u32 flags00;
    u32 flags04;
    u8 pad08[0x48];
    void* p50;          // +0x50
    u8 pad58[0x04];
    int v5C;            // +0x5C
    int v60;            // +0x60
    int v64;            // +0x64
    u8 pad68[0x18];
    const char* s80;    // +0x80
    u8 pad88[0x28];
    const char* sB0;    // +0xB0
    u8 padB8[0x28];
    int vE0;            // +0xE0
    int vE4;            // +0xE4
    int vE8;            // +0xE8
    u8 padEC[0x14];
    int v100;           // +0x100
    u8 pad104[0x24];
    int v128;           // +0x128
    int v12C;           // +0x12C
    int v130;           // +0x130
    int v134;           // +0x134
};

struct ShaderParamDesc
{
    u8 pad00[0x5A];
    u8 p5A[2];          // +0x5A
    u16 off5C;          // +0x5C
    u8 type5E;          // +0x5E
    u8 pad5F[0x13];
    u8 p72[2];          // +0x72
    u16 off74;          // +0x74
    u8 type76;          // +0x76
};

struct ShaderInitCtx
{
    ShaderParamDesc* desc;  // +0x00
    MaterialVarBase* vars;  // +0x08
};

struct ShaderStateFlags
{
    u8 flags[0x30];
};

struct EngineConfig
{
    u8 pad00[0x6C];
    int v6C;            // +0x6C
};

extern "C" void SetFlag_1403dd8c0(ShaderInitCtx* ctx, int flagIdx);
extern "C" const char* GetVarString_1403dd040(void* varPtr, void* paramEntry);
extern "C" int StrCmp_140466d30(const char* a, const char* b);
extern "C" void LoadTexture_14041d120(ShaderInitCtx* ctx, int texParam, int flags, bool flag);
extern "C" u8 g_Flag_14d3f143c;
extern "C" const char g_Str_14135c850[];
extern "C" EngineConfig* g_pCfg_141f06668;

extern "C" const char g_Name_141335334[];
extern "C" const char g_Name_1413581c0[];
extern "C" const char g_Name_14133cb0c[];
extern "C" const char g_Name_141362dd8[];
extern "C" const char g_Name_141362e90[];
extern "C" const char g_Name_141363150[];
extern "C" const char g_Name_1413633b0[];
extern "C" const char g_Name_141363500[];
extern "C" const char g_Name_141359bd0[];
extern "C" const char g_Name_141363890[];
extern "C" const char g_Name_141363aa8[];
extern "C" const char g_Name_141363b40[];
extern "C" const char g_Name_141363d30[];
extern "C" const char g_Name_141363e04[];
extern "C" const char g_Name_141364540[];
extern "C" const char g_Name_141364bc8[];
extern "C" const char g_Name_141364de0[];
extern "C" const char g_Name_141364e80[];
extern "C" const char g_Name_141364f88[];
extern "C" const char g_Name_141365010[];
extern "C" const char g_Name_141365130[];
extern "C" const char g_Name_141365680[];
extern "C" const char g_Name_141365d08[];
extern "C" const char g_Name_141365e14[];
extern "C" const char g_Name_14136602c[];
extern "C" const char g_Name_1413664d0[];
extern "C" const char g_Name_141361ef8[];
extern "C" const char g_Name_141366b88[];
extern "C" const char g_Name_141367098[];

extern "C" int g_NumParams_14d3fc4cc;
extern "C" int g_NumParams_14d3fd068;
extern "C" int g_NumParams_14d3fd06c;
extern "C" int g_NumParams_14d4034d8;
extern "C" int g_NumParams_14d4036e8;
extern "C" int g_NumParams_14d403cf8;
extern "C" int g_NumParams_14d403cfc;
extern "C" int g_NumParams_14d4045c0;
extern "C" int g_NumParams_14d4045c4;
extern "C" int g_NumParams_14d4045c8;
extern "C" int g_NumParams_14d4045cc;
extern "C" int g_NumParams_14d4055e8;
extern "C" int g_NumParams_14d4055ec;

} // namespace W8ShaderSmall
using namespace W8ShaderSmall;

#define DEF_VF0(sym, glob) \
    extern "C" DECOMP_NOINLINE const char* sym(void* self) { (void)self; return glob; }

#define DEF_VF3(sym, glob) \
    extern "C" DECOMP_NOINLINE int sym(void* self) { (void)self; return glob; }

// === CShader::vfunc_0 (29 funcs) ===

// === CShader::vfunc_6 ===

// @decomp va=0x140425ef0 symbol=Water_vfunc_6 status=cleaned name=Water::CShader::vfunc_6 subsys=rendering
extern "C" DECOMP_NOINLINE void Water_vfunc_6(void* self, ShaderInitCtx* ctx, ShaderStateFlags* flags)
{
    (void)self;
    u8 f6 = flags->flags[6];
    MaterialVarBase* vars = ctx->vars;
    if (f6 || vars->vE4 || vars->v134)
        vars->flags04 |= 4u;
    if (f6 && flags->flags[0x0E])
        vars->flags04 |= 8u;
    if (flags->flags[9] && flags->flags[0x0F])
    {
        SetFlag_1403dd8c0(ctx, 0x0F);
        flags->flags[0x0F] = 0;
    }
    if (!flags->flags[0x2B])
    {
        vars->v128 = vars->v5C;
        vars->v12C = vars->v60;
        vars->v130 = vars->v64;
    }
    if (g_Flag_14d3f143c && flags->flags[0x0F] && StrCmp_140466d30(vars->s80, g_Str_14135c850) == 0)
    {
        SetFlag_1403dd8c0(ctx, 0x0F);
        flags->flags[0x0F] = 0;
    }
    ShaderParamDesc* desc = ctx->desc;
    void* ptr = reinterpret_cast<u8*>(ctx->vars) + desc->off5C;
    const char* s = (desc->type5E == 7) ? *reinterpret_cast<const char**>(ptr) : GetVarString_1403dd040(desc->p5A, ptr);
    if (s && StrCmp_140466d30(s, g_Str_14135c850) == 0)
        ctx->vars->flags04 |= 0x20u;
}

// === CShader::vfunc_7 (small 5) ===
} // namespace detail_shader_small

// --- shader_vfunc11a ---
namespace detail_shader_vfunc11a
{
namespace W8ShaderVfunc11A
{

struct ID3D11DeviceContext
{
    void** vtbl;
};

struct ITexture
{
    void** vtbl;
};

struct IMaterialSystem
{
    void** vtbl;
};

struct DrawCtx
{
    u8 pad00[0x08];
    u64 flags08;        // +0x08
    void* cb10;         // +0x10
    u8 pad18[0x60];
    u16 h78;            // +0x78
    u16 h7A;            // +0x7A
    u16 h7C;            // +0x7C
    u16 h7E;            // +0x7E
};

struct DrawCtxPtr
{
    u8 pad00[0x08];
    u64 flags08;        // +0x08
    void* cb10;         // +0x10
    u8 pad18[0x60];
    u16* handles78;     // +0x78
};

struct MappedSubresource
{
    void* pData;
    u32 RowPitch;
    u32 DepthPitch;
};

struct PairF
{
    float a;
    float b;
};

struct Vec4
{
    float x, y, z, w;
};

struct ShaderParams
{
    u8 data[0x120];

    u32 flags00() const { return *reinterpret_cast<const u32*>(data + 0x00); }
    int v18() const { return *reinterpret_cast<const int*>(data + 0x18); }
    ITexture* texAt(size_t off) const { return *reinterpret_cast<ITexture* const*>(data + off); }
    int iAt(size_t off) const { return *reinterpret_cast<const int*>(data + off); }
    float fAt(size_t off) const { return *reinterpret_cast<const float*>(data + off); }
    u64 u64At(size_t off) const { return *reinterpret_cast<const u64*>(data + off); }
};

struct BlurKernel
{
    int v20;
    int v24;
    u8 pad28[0x08];
    u8 data30[0x90];
};
static_assert(sizeof(BlurKernel) == 0xA0, "BlurKernel size");

struct BlurShader
{
    u8 pad00[0x20];
    BlurKernel kernels[1]; // stride 0xA0
};

extern "C" ID3D11DeviceContext* g_pD3D11Ctx_14d3f7f10;
extern "C" IMaterialSystem* g_pMatSys_14d40b378;
extern "C" u16 g_BaseTex2_141322df8;
extern "C" u16 g_WhiteTex_14d3f7f28;
extern "C" s16 g_TexBase_141322f68;
extern "C" s16 g_CurTex_14d3f7f30;
extern "C" u8* g_TexPages_167200588[];
extern "C" const char g_StrFullFrame_1413267c0[];
extern "C" const char g_StrTSAA1_14135dd60[];
extern "C" const char g_StrTSAA2_14135dd70[];
extern "C" ITexture* FindNamedTex_1403e5990(const char* name);

static FORCEINLINE u16 GetTexHandle(ITexture* tex, int frame)
{
    typedef u16 (*Fn)(ITexture*, int);
    return reinterpret_cast<Fn>(tex->vtbl[0x158 / 8])(tex, frame);
}

static FORCEINLINE int GetTexWidth(ITexture* tex)
{
    typedef int (*Fn)(ITexture*);
    return reinterpret_cast<Fn>(tex->vtbl[0x18 / 8])(tex);
}

static FORCEINLINE int GetTexHeight(ITexture* tex)
{
    typedef int (*Fn)(ITexture*);
    return reinterpret_cast<Fn>(tex->vtbl[0x20 / 8])(tex);
}

static FORCEINLINE void* MapCB(void* cb)
{
    MappedSubresource mapped;
    typedef int (*Fn)(ID3D11DeviceContext*, void*, u32, u32, u32, MappedSubresource*);
    reinterpret_cast<Fn>(g_pD3D11Ctx_14d3f7f10->vtbl[0x70 / 8])(g_pD3D11Ctx_14d3f7f10, cb, 0, 4, 0, &mapped);
    return mapped.pData;
}

static FORCEINLINE void UnmapCB(void* cb)
{
    typedef void (*Fn)(ID3D11DeviceContext*, void*, u32);
    reinterpret_cast<Fn>(g_pD3D11Ctx_14d3f7f10->vtbl[0x78 / 8])(g_pD3D11Ctx_14d3f7f10, cb, 0);
}

static FORCEINLINE bool IsFullFrameFB(ITexture* tex)
{
    s64 rel = g_CurTex_14d3f7f30 - g_TexBase_141322f68;
    void* entry = g_TexPages_167200588[static_cast<u64>(rel) >> 7] + (rel & 0x7F) * 0x58;
    if (*reinterpret_cast<void**>(static_cast<u8*>(entry) + 0x18) != nullptr)
    {
        typedef ITexture* (*Fn)(IMaterialSystem*, const char*, bool);
        ITexture* fb = reinterpret_cast<Fn>(g_pMatSys_14d40b378->vtbl[0x378 / 8])(g_pMatSys_14d40b378, g_StrFullFrame_1413267c0, true);
        if (tex == fb)
            return true;
    }
    return false;
}

static FORCEINLINE PairF MakePair(float a, float b)
{
    PairF p;
    p.a = a;
    p.b = b;
    return p;
}

} // namespace W8ShaderVfunc11A
using namespace W8ShaderVfunc11A;

// @decomp va=0x140424a70 symbol=TSAA_vfunc_11 status=cleaned name=TSAA::CShader::vfunc_11 subsys=rendering
extern "C" DECOMP_NOINLINE void TSAA_vfunc_11(void* self, ShaderParams* p, DrawCtxPtr* ctx)
{
    (void)self;
    u16* h = ctx->handles78;
    *reinterpret_cast<u64*>(h) = 0;
    *reinterpret_cast<u32*>(h + 4) = 0;
    h[0] = static_cast<u16>(g_BaseTex2_141322df8 + 0x20);
    h[1] = GetTexHandle(p->texAt(0x48), 0);
    h[2] = GetTexHandle(FindNamedTex_1403e5990(g_StrTSAA1_14135dd60), 0);
    h[3] = GetTexHandle(p->texAt(0x50), 0);
    h[4] = GetTexHandle(FindNamedTex_1403e5990(g_StrTSAA2_14135dd70), 0);
    h[5] = g_WhiteTex_14d3f7f28;
    *reinterpret_cast<int*>(h + 6) = p->iAt(0x58);
    *reinterpret_cast<int*>(h + 8) = p->iAt(0x5C);
}
} // namespace detail_shader_vfunc11a

// --- shader_vfunc2 ---
namespace detail_shader_vfunc2
{
namespace W8ShaderVfunc2
{

struct ParamInfo28
{
    u8 data[0x28];
};
static_assert(sizeof(ParamInfo28) == 0x28, "ParamInfo28 size");

extern "C" ParamInfo28 g_BaseParams_14130af60[];
extern "C" ParamInfo28 g_Params_14d403230[];
extern "C" ParamInfo28 g_Params_14d4030a8[];
extern "C" ParamInfo28 g_Params_14d4034e0[];
extern "C" ParamInfo28 g_Params_14d403580[];
extern "C" ParamInfo28 g_Params_14d4035d0[];
extern "C" ParamInfo28 g_Params_14d4036f0[];
extern "C" ParamInfo28 g_Params_14d4035a8[];
extern "C" ParamInfo28 g_Params_14d4038b0[];
extern "C" ParamInfo28 g_Params_14d403980[];
extern "C" ParamInfo28 g_Params_14d403a50[];
extern "C" ParamInfo28 g_Params_14d403b68[];
extern "C" ParamInfo28 g_Params_14d403b90[];
extern "C" ParamInfo28 g_Params_14d403cd0[];
extern "C" ParamInfo28 g_Params_14d403d00[];
extern "C" ParamInfo28 g_Params_14d403e90[];
extern "C" ParamInfo28 g_Params_14d4043e0[];
extern "C" ParamInfo28 g_Params_14d4044d0[];
extern "C" ParamInfo28 g_Params_14d4043b8[];
extern "C" ParamInfo28 g_Params_14d404570[];
extern "C" ParamInfo28 g_Params_14d4044a8[];
extern "C" ParamInfo28 g_Params_14d4045d0[];
extern "C" ParamInfo28 g_Params_14d404ad0[];
extern "C" ParamInfo28 g_Params_14d405390[];
extern "C" ParamInfo28 g_Params_14d4053e0[];
extern "C" ParamInfo28 g_Params_14d4054d0[];
extern "C" ParamInfo28 g_Params_14d4055f0[];
extern "C" ParamInfo28 g_Params_14d405368[];
extern "C" ParamInfo28 g_Params_14d405cd0[];
extern "C" ParamInfo28 g_Params_14d405ca8[];

} // namespace W8ShaderVfunc2
using namespace W8ShaderVfunc2;

#define DEFINE_SHADER_VFUNC2(va, sym, name, tbl) \
    extern "C" DECOMP_NOINLINE ParamInfo28* sym(void* self, int idx) \
    { \
        (void)self; \
        if (idx < 8) \
            return &g_BaseParams_14130af60[idx]; \
        return &tbl[idx - 8]; \
    }

// Returns shader parameter metadata across base (0..7), Basic (8..24), and BasicForceWireframe (25+) tables.
// @decomp va=0x14041c120 symbol=BasicForceWireframe_vfunc_2_14041c120 status=cleaned name=Basic::BasicForceWireframe::CShader::vfunc_2 subsys=rendering
extern "C" DECOMP_NOINLINE ParamInfo28* BasicForceWireframe_vfunc_2_14041c120(void* self, int idx)
{
    (void)self;
    if (idx < 0x19)
    {
        if (idx < 8)
            return &g_BaseParams_14130af60[idx];
        return &g_Params_14d403230[idx - 8];
    }
    return &g_Params_14d4030a8[idx - 0x19];
}
} // namespace detail_shader_vfunc2

