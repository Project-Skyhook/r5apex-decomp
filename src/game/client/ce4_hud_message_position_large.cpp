// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: HudMessage_XPosition, HudMessage_YPosition.
// ---------------------------------------------------------------------------

namespace
{
struct ScreenSize { int width, height; };
struct Surface
{
    struct Methods
    {
        void* slots[53];
        void (*GetScreenSize)(Surface*, int&, int&);
    }* methods;
};
extern "C" Surface* g_Surface_14D40B3B0;

template<bool horizontal>
static FORCEINLINE int Dimension(int& width, int& height)
{
    g_Surface_14D40B3B0->methods->GetScreenSize(g_Surface_14D40B3B0, width, height);
    return horizontal ? width : height;
}
}

// @decomp va=0x140725ef0 symbol=HudMessage_XPosition_140725EF0 status=cleaned name=HudMessage_XPosition subsys=client_entities
extern "C" DECOMP_NOINLINE int HudMessage_XPosition_140725EF0(ScreenSize scratch, float x, int width, int totalWidth)
{
    int pos;
    int w1, w2, w4, h1, h2, h3, h4;
    if (x == -1)
        pos = (Dimension<true>(w1, h1) - width) / 2;
    else if (x < 0)
        pos = int((1.0 + x) * Dimension<true>(w2, h2) - totalWidth);
    else
        pos = int(x * Dimension<true>(scratch.width, h3));

    if (pos + width > Dimension<true>(w4, h4))
        return Dimension<true>(w1, w2) - width;
    return pos < 0 ? 0 : pos;
}

// @decomp va=0x140726020 symbol=HudMessage_YPosition_140726020 status=cleaned name=HudMessage_YPosition subsys=client_entities
extern "C" DECOMP_NOINLINE int HudMessage_YPosition_140726020(ScreenSize scratch, float y, int height)
{
    int pos;
    int h1, h2, h4, w1, w2, w3, w4;
    if (y == -1)
        pos = int((Dimension<false>(w1, h1) - height) * 0.5);
    else if (y < 0)
        pos = int((1.0 + y) * Dimension<false>(w2, h2) - height);
    else
        pos = int(y * Dimension<false>(w3, scratch.width));

    if (pos + height > Dimension<false>(w4, h4))
        return Dimension<false>(h2, h1) - height;
    return pos < 0 ? 0 : pos;
}
