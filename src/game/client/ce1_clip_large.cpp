// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: ClipScreenPositionToBox.
// ---------------------------------------------------------------------------

// @decomp va=0x1405c4ca0 symbol=ClipScreenPositionToBox status=cleaned name=ClipScreenPositionToBox subsys=client_entities
extern "C" DECOMP_NOINLINE bool ClipScreenPositionToBox(int& x, int& y, int left, int right, int top, int bottom)
{
    float centerX = (left + right) * 0.5f;
    float centerY = (top + bottom) * 0.5f;
    float dx = x - centerX;
    float dy = y - centerY;
    float xMin = left - centerX;
    float xMax = right - centerX;
    float yMin = top - centerY;
    float yMax = bottom - centerY;
    bool clipped = false;
    if (dx < xMin)
    {
        dy *= xMin / dx;
        dx = xMin;
        clipped = true;
    }
    else if (dx > xMax)
    {
        dy *= xMax / dx;
        dx = xMax;
        clipped = true;
    }
    if (dy < yMin)
    {
        dx *= yMin / dy;
        dy = yMin;
        clipped = true;
    }
    else if (dy > yMax)
    {
        dx *= yMax / dy;
        dy = yMax;
        clipped = true;
    }
    if (clipped)
    {
        x = int(dx + centerX + 0.5f);
        y = int(dy + centerY + 0.5f);
    }
    return clipped;
}
