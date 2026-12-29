#include "tier0/platform.h"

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
