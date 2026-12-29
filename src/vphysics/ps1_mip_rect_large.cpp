// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
// Source Engine vphysics: CTexture::ComputeMipLevelSubRect implementation.
#include "tier0/platform.h"
#include <math.h>

namespace
{
struct Rect
{
    int x, y, width, height;
};
}

// @decomp va=0x1405a3690 symbol=ComputeMipLevelSubRect_1405A3690 status=cleaned name=CTexture::ComputeMipLevelSubRect subsys=physics
extern "C" DECOMP_NOINLINE void ComputeMipLevelSubRect_1405A3690(void*, const Rect& src, int mip, Rect& dst)
{
    if (mip == 0)
    {
        dst = src;
        return;
    }
    float scale = 1.0f / (1 << mip);
    dst.x = static_cast<int>(src.x * scale);
    dst.y = static_cast<int>(src.y * scale);
    dst.width = static_cast<int>(ceilf((src.x + src.width) * scale)) - dst.x;
    dst.height = static_cast<int>(ceilf((src.y + src.height) * scale)) - dst.y;
}
