// Server debug raised line drawing helper.
// @decomp-flags /fp:precise
#include "tier0/platform.h"

namespace DebugLine
{
struct Vector { float x, y, z; };

struct Overlay
{
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Line(const Vector&, const Vector&, int, int, int, bool, float) = 0;
};

extern "C" Overlay* g_overlay_14D4ECC50;
}
using namespace DebugLine;

// @decomp va=0x140d6e830 symbol=DrawRaisedLine_140D6E830 status=cleaned name=DrawRaisedLine subsys=server_and_world
extern "C" DECOMP_NOINLINE void DrawRaisedLine_140D6E830(const Vector* start, const Vector* end, int red, int green, int blue, bool noDepthTest, float duration)
{
    Vector points[2] = {
        { end->x + 0.0f, end->y + 0.0f, end->z + 0.1f },
        { start->x + 0.0f, start->y + 0.0f, start->z + 0.1f },
    };
    if (g_overlay_14D4ECC50)
        g_overlay_14D4ECC50->Line(points[1], points[0], red, green, 0, true, duration);
}
