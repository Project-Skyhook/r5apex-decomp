// Source Engine engine: CIVDebugOverlay::AddCoordFrameOverlay implementation.
#include "tier0/platform.h"

namespace
{
struct Vector
{
    float x, y, z;
};
struct RGB
{
    int r, g, b;
};
struct Matrix
{
    float row[3][4];
};
extern "C" __declspec(dllimport) void EnterCriticalSection(void*);
extern "C" __declspec(dllimport) __declspec(noalias) void LeaveCriticalSection(void*);
extern "C" byte g_OverlayLock_160676D40[];
extern "C" const RGB g_DefaultAxes_1427D7A20[3];
extern "C" void AddLine_140207B90(const Vector*, const Vector*, int, int, int, int, bool, float);
}

// @decomp va=0x1402090e0 symbol=AddCoordFrameOverlay_1402090E0 status=cleaned name=CIVDebugOverlay::AddCoordFrameOverlay subsys=engine_core
extern "C" DECOMP_NOINLINE void AddCoordFrameOverlay_1402090E0(void*, const Matrix* m, float scale, const RGB* colors)
{
    EnterCriticalSection(g_OverlayLock_160676D40);
    Vector origin = { m->row[0][3], m->row[1][3], m->row[2][3] };
    if (!colors)
        colors = g_DefaultAxes_1427D7A20;
    for (int i = 0; i < 3; ++i)
    {
        Vector end = {
            scale * m->row[0][i] + m->row[0][3],
            scale * m->row[1][i] + m->row[1][3],
            scale * m->row[2][i] + m->row[2][3]
        };
        AddLine_140207B90(&origin, &end, colors[i].r, colors[i].g, colors[i].b, 255, true, 0.01023f);
    }
    LeaveCriticalSection(g_OverlayLock_160676D40);
}
