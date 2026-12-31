// Source Engine: Creates standard fallback and procedural textures (error, white, black, grey, cockpitscreen, shroud, showfps).

#include <intrin.h>
#include "tier0/platform.h"

struct Allocator
{
    void* vtable;
};

struct Texture
{
    void* vtable;
};

struct ColorRGBA
{
    u8 r;
    u8 g;
    u8 b;
    u8 a;

    FORCEINLINE ColorRGBA() {}
    FORCEINLINE ColorRGBA(int _r, int _g, int _b, int _a)
    {
        r = static_cast<u8>(_r);
        g = static_cast<u8>(_g);
        b = static_cast<u8>(_b);
        a = static_cast<u8>(_a);
    }
};

struct CheckerGenerator
{
    void* vtable;      // 0x00
    int m_nSize;       // 0x08
    ColorRGBA m_c0;    // 0x0c
    ColorRGBA m_c1;    // 0x10
    u32 pad14;         // 0x14
};
static_assert(sizeof(CheckerGenerator) == 0x18, "CheckerGenerator size");

struct ShowFpsGenerator
{
    void* vtable;      // 0x00
    u64 pad08;         // 0x08
};
static_assert(sizeof(ShowFpsGenerator) == 0x10, "ShowFpsGenerator size");

extern "C" Allocator* g_Global_14D40B538;
extern "C" int g_Global_141986BC4;
extern "C" int g_Global_141986BC0;
extern "C" void* g_VTable_14135DFE0[];
extern "C" void* g_VTable_14135DFB0[];
extern "C" CheckerGenerator* g_Global_141986DC8;
extern "C" u8 g_Global_141986B60[];
extern "C" Texture* g_Global_14C1DF3A8;
extern "C" Texture* g_Global_141986BD0;
extern "C" Texture* g_Global_141986BC8;
extern "C" Texture* g_Global_141986BD8;
extern "C" Texture* g_Global_141986BE0;
extern "C" Texture* g_Global_141986BE8;
extern "C" Texture* g_Global_141986BF0;
extern "C" Texture* g_Global_141986BF8;

extern "C" Allocator* GetAllocator_140462930();
extern "C" Texture* CreateTexture_1403D5620(const char* name, int type, int w, int h, int depth, int format, int flags);
extern "C" __declspec(noalias) void RegisterTexture_1403E6A30(void* map, void* key, Texture** pTex);
extern "C" void FillChecker_1403E2680(Texture* tex, int checkSize, ColorRGBA c0, ColorRGBA c1);
extern "C" void FillSolid_1403E2DF0(Texture* tex, ColorRGBA c);

static FORCEINLINE void** VT(void* p) { return *reinterpret_cast<void***>(p); }

static FORCEINLINE void* Alloc(size_t size)
{
    Allocator* a = g_Global_14D40B538;
    if (!a)
    {
        a = GetAllocator_140462930();
        g_Global_14D40B538 = a;
    }
    return reinterpret_cast<void* (*)(Allocator*, size_t)>(VT(a)[1])(a, size);
}

static FORCEINLINE Texture* CreateProceduralTexture(const char* name, int w, int h, int format, int flags)
{
    Texture* tex = CreateTexture_1403D5620(name, 10, w, h, 1, format, flags);
    if (!tex)
        return nullptr;
    void* key = reinterpret_cast<void* (*)(Texture*)>(VT(tex)[0])(tex);
    RegisterTexture_1403E6A30(g_Global_141986B60, key, &tex);
    reinterpret_cast<void (*)(Texture*, int, int, int)>(VT(tex)[0x88 / 8])(tex, 0, 0, 0);
    return tex;
}

// @decomp va=0x1403e2e60 symbol=CreateStandardTexturePlaceholders_1403E2E60 status=matched name=CreateStandardTexturePlaceholders subsys=rendering
extern "C" DECOMP_NOINLINE u64 CreateStandardTexturePlaceholders_1403E2E60(int mode)
{
    g_Global_141986BC4 = mode;
    g_Global_141986BC0 = 0x1000;

    ColorRGBA dark;
    dark.g = 0;
    dark.b = 0;
    dark.r = 0;
    dark.a = 0x80;
    ColorRGBA magenta = ColorRGBA(0xff, 0x00, 0xff, 0xff);

    CheckerGenerator* gen = reinterpret_cast<CheckerGenerator*>(Alloc(0x18));
    if (gen)
    {
        gen->vtable = g_VTable_14135DFE0;
        gen->m_nSize = 4;
        gen->m_c0 = dark;
        gen->m_c1 = magenta;
        g_Global_141986DC8 = gen;
        _WriteBarrier();
    }
    else
    {
        g_Global_141986DC8 = nullptr;
    }

    Texture* errorTex = CreateProceduralTexture("error", 0x20, 0x20, 0, 0xc0100);
    g_Global_14C1DF3A8 = errorTex;
    FillChecker_1403E2680(errorTex, 4, dark, magenta);

    Texture* whiteTex = CreateProceduralTexture("white", 1, 1, 0, 0xc0100);
    g_Global_141986BD0 = whiteTex;
    ColorRGBA color = ColorRGBA(0xff, 0xff, 0xff, 0xff);
    FillSolid_1403E2DF0(whiteTex, color);

    Texture* blackTex = CreateProceduralTexture("black", 1, 1, 0, 0xc0100);
    g_Global_141986BC8 = blackTex;
    color.g = 0;
    color.b = 0;
    color.r = 0;
    FillSolid_1403E2DF0(blackTex, color);

    Texture* greyTex = CreateProceduralTexture("grey", 1, 1, 0, 0xc0100);
    g_Global_141986BD8 = greyTex;
    color.g = 0x80;
    color.b = 0x80;
    color.r = 0x80;
    color.a = 0xff;
    FillSolid_1403E2DF0(greyTex, color);

    Texture* greyAlphaTex = CreateProceduralTexture("greyalphazero", 1, 1, 0, 0xc0100);
    g_Global_141986BE0 = greyAlphaTex;
    color.g = 0x80;
    color.b = 0x80;
    color.r = 0x80;
    color.a = 0;
    FillSolid_1403E2DF0(greyAlphaTex, color);

    Texture* cockpitTex = CreateProceduralTexture("cockpitscreen", 4, 4, 0, 0x4010d);
    g_Global_141986BE8 = cockpitTex;
    FillChecker_1403E2680(cockpitTex, 1, color, magenta);

    Texture* shroudTex = CreateProceduralTexture("shroud", 0x100, 0x100, 5, 0xc030c);
    g_Global_141986BF0 = shroudTex;
    FillChecker_1403E2680(shroudTex, 1, color, magenta);

    Texture* fpsTex = CreateProceduralTexture("showfps", 0x183, 0x0f, 0, 0xc030c);
    g_Global_141986BF8 = fpsTex;
    ShowFpsGenerator* fpsGen = reinterpret_cast<ShowFpsGenerator*>(Alloc(0x10));
    if (fpsGen)
        fpsGen->vtable = g_VTable_14135DFB0;
    else
        fpsGen = nullptr;
    return reinterpret_cast<u64 (*)(Texture*, ShowFpsGenerator*, bool)>(VT(fpsTex)[0x80 / 8])(fpsTex, fpsGen, true);
}
