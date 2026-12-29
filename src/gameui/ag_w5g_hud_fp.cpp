// @decomp-flags /fp:strict
// HUD FOV slider label formatting compiled with strict floating-point semantics.

#include <stdint.h>
#include <stddef.h>
#include "tier0/platform.h"

typedef uint8_t u8;
typedef uint32_t u32;
typedef int32_t s32;

namespace AgW5gHudFp {

struct VirtualObj {
    void** vtbl;
};

extern "C" {
    void V_snprintf_22f1c0_w5g_fp(char* buf, size_t sz, const char* fmt, s32 val);
}

static FORCEINLINE void** VT(void* p) {
    return *reinterpret_cast<void***>(p);
}

} // namespace AgW5gHudFp

using namespace AgW5gHudFp;

// @decomp va=0x1409acd60 size=159 status=cleaned symbol=UpdateFovLabel_9acd60_w5g
extern "C" DECOMP_NOINLINE void UpdateFovLabel_9acd60_w5g(u8* self) {
    if (self[0x7A7]) {
        return;
    }
    self[0x7A7] = 1;
    u8* slider = *reinterpret_cast<u8**>(self + 0x4A0);
    float raw = *reinterpret_cast<float*>(slider + 0x320);
    s32 step = static_cast<s32>(static_cast<double>((raw - 1.0f) / 0.027499998f) + 0.5);
    s32 fov = static_cast<s32>(static_cast<float>(step) * 2.0f + 70.0f);
    char buf[16];
    V_snprintf_22f1c0_w5g_fp(buf, sizeof(buf), "%d", fov);
    VirtualObj* label = *reinterpret_cast<VirtualObj**>(self + 0x4A8);
    reinterpret_cast<void (*)(void*, const char*)>(VT(label)[0x778 / 8])(label, buf);
    self[0x7A7] = 0;
}
