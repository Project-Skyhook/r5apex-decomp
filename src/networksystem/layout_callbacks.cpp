#include "tier0/platform.h"

#include <intrin.h>

namespace
{
struct LayoutContext
{
    void* owner;
    void* data;
};
}

extern "C" byte g_DrawMask_14C03F147;

// @decomp va=0x1402fe3d0 size=20 symbol=SetDrawMask status=cleaned
extern "C" DECOMP_NOINLINE void SetDrawMask(byte mask, bool enabled)
{
    if (enabled)
        g_DrawMask_14C03F147 |= mask;
    else
        g_DrawMask_14C03F147 &= ~mask;
}

// @decomp va=0x1402de4e0 size=4 symbol=GetZeroVector_1402DE4E0 status=cleaned
extern "C" DECOMP_NOINLINE __m128 GetZeroVector_1402DE4E0()
{
    return _mm_setzero_ps();
}

// @decomp va=0x1402de4f0 size=13 symbol=ScaleLayoutVector status=cleaned
extern "C" DECOMP_NOINLINE __m128 ScaleLayoutVector(const float* scales, const __m128* value)
{
    return _mm_mul_ps(_mm_set1_ps(scales[11]), *value);
}

extern "C" void RunLayout_1402E4DD0(LayoutContext*, void*, const u16*);

// @decomp va=0x1402e4d50 size=12 symbol=LayoutCallback_2e4d50 status=cleaned
extern "C" DECOMP_NOINLINE void LayoutCallback_2e4d50(LayoutContext* self, const u16* code)
{
    RunLayout_1402E4DD0(self, self->data, code);
}

extern "C" void RunLayout_1402E5910(LayoutContext*, void*, const u16*);

// @decomp va=0x1402e4d60 size=12 symbol=LayoutCallback_2e4d60 status=cleaned
extern "C" DECOMP_NOINLINE void LayoutCallback_2e4d60(LayoutContext* self, const u16* code)
{
    RunLayout_1402E5910(self, self->data, code);
}

extern "C" void RunLayout_1402E64A0(LayoutContext*, void*, const u16*);

// @decomp va=0x1402e4d70 size=12 symbol=LayoutCallback_2e4d70 status=cleaned
extern "C" DECOMP_NOINLINE void LayoutCallback_2e4d70(LayoutContext* self, const u16* code)
{
    RunLayout_1402E64A0(self, self->data, code);
}

extern "C" void RunLayout_1402E6A30(LayoutContext*, void*, const u16*);

// @decomp va=0x1402e4d80 size=12 symbol=LayoutCallback_2e4d80 status=cleaned
extern "C" DECOMP_NOINLINE void LayoutCallback_2e4d80(LayoutContext* self, const u16* code)
{
    RunLayout_1402E6A30(self, self->data, code);
}

extern "C" void RunLayout_1402E7010(LayoutContext*, void*, const u16*);

// @decomp va=0x1402e4d90 size=12 symbol=LayoutCallback_2e4d90 status=cleaned
extern "C" DECOMP_NOINLINE void LayoutCallback_2e4d90(LayoutContext* self, const u16* code)
{
    RunLayout_1402E7010(self, self->data, code);
}

extern "C" void RunLayout_1402E75F0(LayoutContext*, void*, const u16*);

// @decomp va=0x1402e4da0 size=12 symbol=LayoutCallback_2e4da0 status=cleaned
extern "C" DECOMP_NOINLINE void LayoutCallback_2e4da0(LayoutContext* self, const u16* code)
{
    RunLayout_1402E75F0(self, self->data, code);
}

extern "C" void RunLayout_1402E7B80(LayoutContext*, void*, const u16*);

// @decomp va=0x1402e4db0 size=12 symbol=LayoutCallback_2e4db0 status=cleaned
extern "C" DECOMP_NOINLINE void LayoutCallback_2e4db0(LayoutContext* self, const u16* code)
{
    RunLayout_1402E7B80(self, self->data, code);
}

extern "C" void RunLayout_1402E8710(LayoutContext*, void*, const u16*);

// @decomp va=0x1402e4dc0 size=12 symbol=LayoutCallback_2e4dc0 status=cleaned
extern "C" DECOMP_NOINLINE void LayoutCallback_2e4dc0(LayoutContext* self, const u16* code)
{
    RunLayout_1402E8710(self, self->data, code);
}

extern "C" void RunLayout_1402E92B0(LayoutContext*, const u16*);

// @decomp va=0x1402e9270 size=5 symbol=LayoutCallback_2e9270 status=cleaned
extern "C" DECOMP_NOINLINE void LayoutCallback_2e9270(LayoutContext* self, const u16* code)
{
    RunLayout_1402E92B0(self, code);
}

extern "C" void RunLayout_1402E9570(LayoutContext*, const u16*);

// @decomp va=0x1402e9280 size=5 symbol=LayoutCallback_2e9280 status=cleaned
extern "C" DECOMP_NOINLINE void LayoutCallback_2e9280(LayoutContext* self, const u16* code)
{
    RunLayout_1402E9570(self, code);
}

extern "C" void RunLayout_1402E9870(LayoutContext*, const u16*);

// @decomp va=0x1402e9290 size=5 symbol=LayoutCallback_2e9290 status=cleaned
extern "C" DECOMP_NOINLINE void LayoutCallback_2e9290(LayoutContext* self, const u16* code)
{
    RunLayout_1402E9870(self, code);
}

extern "C" void RunLayout_1402E9B30(LayoutContext*, const u16*);

// @decomp va=0x1402e92a0 size=5 symbol=LayoutCallback_2e92a0 status=cleaned
extern "C" DECOMP_NOINLINE void LayoutCallback_2e92a0(LayoutContext* self, const u16* code)
{
    RunLayout_1402E9B30(self, code);
}

namespace
{
struct LayoutTransform
{
    float basis[4];
    float translation[4];
};

struct LayoutState
{
    const byte* pc;
    u32 index;
    byte pad0c[0x3e90 - 12];
    float source[203][4];
    LayoutTransform transforms[203];
};
struct LayoutOwner
{
    byte pad[0x18];
    LayoutState* state;
};
}
extern "C" __m128 g_LayoutMask_163FEA5E0;

// @decomp va=0x1402f1d90 size=60 symbol=PushLayoutBasis status=cleaned
extern "C" DECOMP_NOINLINE void PushLayoutBasis(LayoutOwner* owner)
{
    auto state = owner->state;
    size_t index = state->index++;
    auto& target = state->transforms[index];
    _mm_storeu_ps(target.basis, _mm_and_ps(_mm_loadu_ps(state->source[index]), g_LayoutMask_163FEA5E0));
    _mm_storeu_ps(target.translation, _mm_setzero_ps());
}
