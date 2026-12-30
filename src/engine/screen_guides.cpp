#include "tier1/convar_ref.h"

namespace
{
struct ScreenSize { int height, width; };
struct MaterialSystem
{
    struct Methods
    {
        void* pad[0x1c8 / 8];
        void (*GetBackBufferDimensions)(MaterialSystem*, int&, int&);
    }* methods;
};

struct Surface
{
    struct Methods
    {
        void* pad[0x70 / 8];
        void (*SetColor)(Surface*, int, int, int, int);
        void* pad78[(0xa0 - 0x78) / 8];
        void (*DrawLine)(Surface*, int, int, int, int);
    }* methods;
};

extern "C" ConsoleVariable::ConVar* g_ShowGuides_141742348;
extern "C" MaterialSystem* g_MaterialSystem_14D40B378;
extern "C" Surface* g_Surface_14D40B3B0;
}

// @decomp va=0x140284440 symbol=DrawScreenGuides_140284440 status=cleaned name=DrawScreenGuides subsys=engine_core
extern "C" DECOMP_NOINLINE bool DrawScreenGuides_140284440(ScreenSize size)
{
    if (!g_ShowGuides_141742348->value)
        return false;

    int width;
    g_MaterialSystem_14D40B378->methods->GetBackBufferDimensions(g_MaterialSystem_14D40B378, width, size.height);

    const int y0 = int(size.height * (85.0f / 1080.0f));
    const int y1 = int(size.height * (144.0f / 1080.0f));
    const int y2 = int(size.height * (968.0f / 1080.0f));
    const int y3 = int(size.height * (1028.0f / 1080.0f));

    const int x0 = int(width * (49.0f / 1920.0f));
    const int x1 = int(width * (209.0f / 1920.0f));
    const int x2 = int(width * (256.0f / 1920.0f));
    const int x3 = int(width * (417.0f / 1920.0f));
    const int x4 = int(width * (464.0f / 1920.0f));
    const int x5 = int(width * (625.0f / 1920.0f));
    const int x6 = int(width * (672.0f / 1920.0f));
    const int x7 = int(width * (833.0f / 1920.0f));
    const int x8 = int(width * (881.0f / 1920.0f));
    const int x9 = int(width * (1041.0f / 1920.0f));
    const int x10 = int(width * (1089.0f / 1920.0f));
    const int x11 = int(width * (1249.0f / 1920.0f));
    const int x12 = int(width * (1297.0f / 1920.0f));
    const int x13 = int(width * (1457.0f / 1920.0f));
    const int x14 = int(width * (1505.0f / 1920.0f));
    const int x15 = int(width * (1665.0f / 1920.0f));
    const int x16 = int(width * (1713.0f / 1920.0f));
    const int x17 = int(width * (1873.0f / 1920.0f));

    g_Surface_14D40B3B0->methods->SetColor(g_Surface_14D40B3B0, 0, 255, 255, 255);
    g_Surface_14D40B3B0->methods->DrawLine(g_Surface_14D40B3B0, 0, y0, width, y0);
    g_Surface_14D40B3B0->methods->DrawLine(g_Surface_14D40B3B0, 0, y1, width, y1);
    g_Surface_14D40B3B0->methods->DrawLine(g_Surface_14D40B3B0, 0, y2, width, y2);
    g_Surface_14D40B3B0->methods->DrawLine(g_Surface_14D40B3B0, 0, y3, width, y3);
    g_Surface_14D40B3B0->methods->DrawLine(g_Surface_14D40B3B0, x0, 0, x0, size.height);
    g_Surface_14D40B3B0->methods->DrawLine(g_Surface_14D40B3B0, x1, 0, x1, size.height);
    g_Surface_14D40B3B0->methods->DrawLine(g_Surface_14D40B3B0, x2, 0, x2, size.height);
    g_Surface_14D40B3B0->methods->DrawLine(g_Surface_14D40B3B0, x3, 0, x3, size.height);
    g_Surface_14D40B3B0->methods->DrawLine(g_Surface_14D40B3B0, x4, 0, x4, size.height);
    g_Surface_14D40B3B0->methods->DrawLine(g_Surface_14D40B3B0, x5, 0, x5, size.height);
    g_Surface_14D40B3B0->methods->DrawLine(g_Surface_14D40B3B0, x6, 0, x6, size.height);
    g_Surface_14D40B3B0->methods->DrawLine(g_Surface_14D40B3B0, x7, 0, x7, size.height);
    g_Surface_14D40B3B0->methods->DrawLine(g_Surface_14D40B3B0, x8, 0, x8, size.height);
    g_Surface_14D40B3B0->methods->DrawLine(g_Surface_14D40B3B0, x9, 0, x9, size.height);
    g_Surface_14D40B3B0->methods->DrawLine(g_Surface_14D40B3B0, x10, 0, x10, size.height);
    g_Surface_14D40B3B0->methods->DrawLine(g_Surface_14D40B3B0, x11, 0, x11, size.height);
    g_Surface_14D40B3B0->methods->DrawLine(g_Surface_14D40B3B0, x12, 0, x12, size.height);
    g_Surface_14D40B3B0->methods->DrawLine(g_Surface_14D40B3B0, x13, 0, x13, size.height);
    g_Surface_14D40B3B0->methods->DrawLine(g_Surface_14D40B3B0, x14, 0, x14, size.height);
    g_Surface_14D40B3B0->methods->DrawLine(g_Surface_14D40B3B0, x15, 0, x15, size.height);
    g_Surface_14D40B3B0->methods->DrawLine(g_Surface_14D40B3B0, x16, 0, x16, size.height);
    g_Surface_14D40B3B0->methods->DrawLine(g_Surface_14D40B3B0, x17, 0, x17, size.height);
    return true;
}
