// @decomp-remove-flags /fp:fast
// @decomp-flags /fp:precise
#include "tier0/platform.h"

namespace
{
extern "C" u8 g_polyTable_167F4FE60[];
static FORCEINLINE void** VT(void* self) { return *reinterpret_cast<void***>(self); }
}

// @decomp va=0x14052b0e0 size=246 status=cleaned symbol=VPanel_ContainsPoint_14052B0E0 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE bool VPanel_ContainsPoint_14052B0E0(u8* self, s32 px, s32 py)
{
    const size_t offset = size_t(self[0x84]) * 0xB0;
    s32 ax, ay, w, h;
    reinterpret_cast<void (*)(u8*, s32*, s32*)>(VT(self)[0xC8 / 8])(self, &ax, &ay);
    reinterpret_cast<void (*)(u8*, s32*, s32*)>(VT(self)[0x90 / 8])(self, &w, &h);
    float u = static_cast<float>(px - ax) / static_cast<float>(w);
    float v = static_cast<float>(py - ay) / static_cast<float>(h);
    if (u < 0.0f || u > 1.0f || v < 0.0f || v > 1.0f) {
        return false;
    }
    u8* poly = g_polyTable_167F4FE60 + offset;
    s64 n = *reinterpret_cast<s32*>(poly + 0x64);
    if (n <= 0)
        return true;
    s64 i = 0;
    const float* p = reinterpret_cast<const float*>(poly + 0x34);
    do {
        float d = u * p[0] + v * p[1];
        if (d < p[0x4C / 4] || d > p[0x50 / 4]) {
            return false;
        }
        ++i;
        p += 2;
    } while (i < n);
    return true;
}
