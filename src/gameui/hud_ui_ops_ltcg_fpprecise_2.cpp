// @decomp-remove-flags /fp:fast
// @decomp-flags /fp:precise
// @decomp-ltcg
// HUD and RUI matched functions (< 400 B).

#include <stdint.h>
#include <math.h>
#include "tier0/platform.h"

namespace AgS4fHud {

struct ColorBuf {
    u8  pad_00[0x18];
    u8* data; // +0x18
};

static __forceinline u8 FloatToByte(float v) {
    float c;
    if (0.0f > v)
        c = 0.0f;
    else if (1.0f < v)
        c = 1.0f;
    else
        c = v;
    return static_cast<u8>(static_cast<s32>(roundf(c * 255.0f)));
}

// @decomp va=0x1409682c0 symbol=sub_1409682c0 status=cleaned name=HudColorBuf_SetPixelRGBA subsys=hud_and_rui
void sub_1409682c0(ColorBuf* buf, s32 x, s32 y, float r, float g, float b, float a) {
    u8 rgba[4];
    rgba[0] = FloatToByte(r);
    rgba[1] = FloatToByte(g);
    rgba[2] = FloatToByte(b);
    rgba[3] = FloatToByte(a);
    *reinterpret_cast<u32*>(buf->data + (static_cast<s64>(x) + static_cast<s64>(y) * 4) * 4 + 0xC) = *reinterpret_cast<u32*>(rgba);
}

} // namespace AgS4fHud
