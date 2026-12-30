#include "tier0/platform.h"
#include <intrin.h>
#include "tier0/memalloc.h"

namespace
{
struct ShaderParams {
    u8 pad00[0x20];
    u32 flags;
    u16 options;
    u8 pad26[0x12];
    u64 state;
    const char* psName;
    const char* vsName;
    u8 pad50[0x20];
    u32 combination;
    u32 reserved;
};

struct ShaderObj {
    u8 pad00[0x08];
    u64 flags;
    u8 pad10[0x68];
    float* constants;
};

struct ShaderCfg {
    u8 pad00[0x60];
    s32 mode0;
    s32 mode1;
    s32 mode2;
};
}

// @decomp va=0x140424980 size=233 status=cleaned subsys=rendering name=TSAA::InitShader symbol=TSAA_InitShader_140424980
extern "C" DECOMP_NOINLINE s32 TSAA_InitShader_140424980(void* self, ShaderCfg** ppCfg, ShaderObj* obj, ShaderParams* params) {
    (void)self;
    ShaderCfg* cfg = *ppCfg;
    obj->flags = 0;
    s32 m0 = cfg->mode0;
    u16 f = params->options;
    f = (f & ~0x10u) | (m0 ? 0x10u : 0u);
    f = (f & ~1u) | (m0 ? 1u : 0u);
    params->options = f;
    if (m0) {
        params->options = f | 0xeu;
    } else {
        params->flags &= ~4u;
    }
    s32 m2 = cfg->mode2;
    _ReadBarrier();
    params->state = 0x2000001ULL;
    params->vsName = "downsample_vs40";
    s32 m1 = cfg->mode1;
    params->reserved = 0;

    params->combination = static_cast<u32>((m0 + (_mm_cvtsi128_si32(_mm_cvtsi32_si128(m1)) + m2 * 2) * 2) * 2);
    _ReadBarrier();
    params->psName = "tsaa_ps50";
    obj->flags = 0x80000000ULL;
    if (!obj->constants) {
        IMemAlloc* mem = MemAlloc_Get();
        float* buf = reinterpret_cast<float*>(mem->AllocImpl(0x1c));
        obj->constants = buf;
        buf[6] = 1.0f;
        buf[5] = 1.0f;
    }
    return 1;
}
