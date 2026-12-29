#include "tier0/platform.h"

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

