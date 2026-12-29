// @decomp-remove-flags /fp:fast
// @decomp-flags /fp:precise
// VGUI ScrollBarSlider thumb layout requiring /fp:precise.

#include <stdint.h>
#include "tier0/platform.h"

typedef uint8_t u8;
typedef int32_t s32;

namespace AgW5eVguiFp {

struct ScrollBarSlider {
    struct Vtbl {
        void* pad0[5];
        void (*Repaint)(ScrollBarSlider*);
        void* pad1[75];
        void (*GetSize)(ScrollBarSlider*, s32&, s32&);
    }* vtbl;
    u8 pad08[0x273];
    bool m_bHorizontal;
    s32 m_nPadding;
    s32 m_nThumbStart;
    s32 m_nThumbEnd;
    u8 pad288[0x10];
    s32 m_nMin;
    s32 m_nMax;
    s32 m_nValue;
    s32 m_nPageSize;
};

struct Slider {
    void** vtbl;
    u8 pad08[0x274];
    s32 m_nStart27C;
    s32 m_nEnd280;
    u8 pad284[0x10];
    s32 m_range294[2];
    s32 m_clamp29C[2];
    u8 pad2A4[0x1C];
    float m_flThumbSize2C0;
    u8 pad2C4[0x2C];
    u8 m_flags2F0;
};

static FORCEINLINE float MaxF(float a, float b) {
    return a > b ? a : b;
}

} // namespace AgW5eVguiFp

using namespace AgW5eVguiFp;

// @decomp va=0x1404e54c0 size=267 status=cleaned symbol=ScrollBarSlider__vfunc_252_vf
extern "C" DECOMP_NOINLINE void ScrollBarSlider__vfunc_252_vf(ScrollBarSlider* self) {
    s32 height, width;
    self->vtbl->GetSize(self, height, width);
    float range = static_cast<float>(self->m_nMax - self->m_nMin);
    const float pageSize = static_cast<float>(self->m_nPageSize);
    const s32 trackH = height - 1;
    const s32 trackW = width - 1;
    const float ratio = (range == pageSize) ? 0.0f : static_cast<float>(self->m_nValue - self->m_nMin) / (range - pageSize);

    if (pageSize > 0.0f) {
        if (range <= 0.0f) {
            range = 1.0f;
        }
        s32 axis = trackH;
        s32 cross = trackW;
        if (self->m_bHorizontal) {
            cross = trackH;
            axis = trackW;
        }
        const float length = static_cast<float>(axis);
        const float minThumb = static_cast<float>(cross);
        const float thumb = MaxF(minThumb, pageSize / range * length);
        const float avail = length - thumb;
        const float start = avail * ratio;
        self->m_nThumbStart = static_cast<s32>(start);
        self->m_nThumbEnd = static_cast<s32>(start + thumb);
        if (static_cast<float>(self->m_nThumbEnd) > length) {
            self->m_nThumbStart = static_cast<s32>(avail);
            self->m_nThumbEnd = static_cast<s32>(length);
        }
    }
    self->vtbl->Repaint(self);
}

// @decomp va=0x1404ec9d0 size=231 status=cleaned symbol=Slider__vfunc_262_vf
extern "C" DECOMP_NOINLINE void Slider__vfunc_262_vf(Slider* self, s32 val, float* out) {
    s32 x, y, w, h;
    using GetTrack = void (__fastcall*)(void*, s32*, s32*, s32*, s32*);
    reinterpret_cast<GetTrack>(self->vtbl[0x828 / 8])(self, &x, &y, &w, &h);
    s32* range = self->m_range294;
    float fval = static_cast<float>(val);
    if (self->m_flags2F0 & 2) {
        range = self->m_clamp29C;
        s32 clamped = val;
        if (val < range[0]) {
            clamped = range[0];
        } else if (val > self->m_clamp29C[1]) {
            clamped = self->m_clamp29C[1];
        }
        fval = static_cast<float>(clamped);
    }
    float fw = static_cast<float>(w);
    float span = static_cast<float>(range[1] - range[0]);
    float t = (span == 0.0f) ? 0.0f : (fval - static_cast<float>(range[0])) / span;
    if (self->m_flags2F0 & 4) {
        t = 1.0f - t;
    }
    *out = (fw - self->m_flThumbSize2C0) * t + static_cast<float>(x) + 0.5f;
}
