// Source Engine game/shared: DrawZiplinePath implementation.
#include "tier0/platform.h"

namespace
{
struct Vector { float x, y, z; };
struct Color { byte red, green, blue, alpha; };

struct Path
{
    byte pad[0xf50];
    int count;
    Vector points[1];
};

struct Overlay
{
    struct Methods
    {
        void* pad[5];
        void (*Line)(Overlay*, const Vector&, const Vector&, int, int, int, bool, float);
    }* methods;
};

extern "C" Color g_Color_141F06DEC;
extern "C" Overlay* g_Overlay_14D4ECC50;
extern "C" void DrawCross_140B78B90(const Vector&, float, int, int, int, bool, float);
}

// @decomp va=0x140fd2ba0 symbol=DrawZiplinePath_140FD2BA0 status=cleaned name=DrawZiplinePath subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void DrawZiplinePath_140FD2BA0(const Path* path, float duration)
{
    const int count = path->count;
    Color& color = g_Color_141F06DEC;
    for (int i = 1; i < count; ++i)
    {
        Vector start = path->points[i - 1];
        Vector end = path->points[i];
        if (g_Overlay_14D4ECC50)
            g_Overlay_14D4ECC50->methods->Line(g_Overlay_14D4ECC50, start, end, color.red, color.green, color.blue, false, duration);
    }
    for (int i = 0; i < count; ++i)
    {
        Vector point = path->points[i];
        DrawCross_140B78B90(point, 10.f, color.red, color.green, color.blue, false, duration);
    }
}
