#include "tier0/platform.h"
#include <emmintrin.h>
#include <cstring>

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

// @decomp va=0x140424a70 symbol=TSAA_vfunc_11 status=matched name=TSAA::CShader::vfunc_11 subsys=rendering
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

