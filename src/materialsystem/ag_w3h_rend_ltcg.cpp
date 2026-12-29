// @decomp-ltcg
// Rendering helpers with LTCG dead-arg elimination.

#include <stddef.h>
#include <stdint.h>

typedef unsigned char u8;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef int s32;

#define DECOMP_NOINLINE __declspec(noinline)

struct RcSrc_w3h_rtl {
    u64 p00;
    s32 w08;
    s32 pad0c;
    s32 f10;
};

struct RcOff_w3h_rtl {
    s32 x;
    s32 y;
};

static volatile u64 g_sink_w3h_rtl;

static DECOMP_NOINLINE void RenderCtx_CopySubres_w3h_rtl(
    void* rtA, u64 src, s32 w, void* dst, s32 f10, u64 /*z1*/, u64 /*z2*/, void* rtB,
    s32 ox, s32 oy, void* pExtra, u64 /*z3*/, u64 pA0, s32 a8) {
    g_sink_w3h_rtl += reinterpret_cast<u64>(rtA) + src + w + reinterpret_cast<u64>(dst) + f10
                    + reinterpret_cast<u64>(rtB) + ox + oy + reinterpret_cast<u64>(pExtra) + pA0 + a8;
}

extern "C" __declspec(dllexport) void Keep_w3h_rtl() {
    RenderCtx_CopySubres_w3h_rtl(nullptr, 0, 0, nullptr, 0, 0, 0, nullptr, 0, 0, nullptr, 0, 0, 0);
}

extern "C" {
extern void* g_pRenderTargetA_w3h_rtl;
extern void* g_pRenderTargetB_w3h_rtl;
}

// @decomp va=0x1403d0970 size=91 status=cleaned symbol=CMatRenderContext_vfunc93_w3h
extern "C" DECOMP_NOINLINE void CMatRenderContext_vfunc93_w3h(void* self, RcSrc_w3h_rtl* src, RcOff_w3h_rtl* off, void* dst, u64 pA0, s32 a8) {
    (void)self;
    RenderCtx_CopySubres_w3h_rtl(
        g_pRenderTargetA_w3h_rtl, src->p00, src->w08, dst,
        src->f10, 0, 0, g_pRenderTargetB_w3h_rtl,
        off->x, off->y, dst, 0, pA0, a8);
}
