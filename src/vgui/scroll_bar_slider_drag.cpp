// @decomp-ltcg
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct ScrollBarSliderVtbl {
    void* pad0[72];
    void (*Repaint)(void* self, bool b, s32 a3);                   // +0x240
    void* pad73[8];
    void (*GetSize)(void* self, s32* w, s32* h);                    // +0x288
    void* pad82[157];
    void (*SetValue)(void* self, s32 val);                          // +0x778
    void* pad240[13];
    void (*vfunc_253)(void* self);                                  // +0x7e8
    void (*vfunc_254)(void* self);                                  // +0x7f0
};

struct ScrollBarSlider {
    ScrollBarSliderVtbl* vtbl;
    u8 pad08[0x273];
    u8 bVertical;            // +0x27b
    u8 bDragging;            // +0x27c
    u8 pad27d[3];
    s32 nobPos0;             // +0x280
    s32 nobPos1;             // +0x284
    s32 dragStartNob0;       // +0x288
    s32 dragStartNob1;       // +0x28c
    s32 dragStartX;          // +0x290
    s32 dragStartY;          // +0x294
    s32 pad298;
    s32 rangeMax;            // +0x29c
    s32 pad2a0;
    s32 rangeWindow;         // +0x2a4
};
}

// @decomp va=0x1404e5c90 symbol=ScrollBarSlider_OnCursorMoved_1404E5C90 status=cleaned name=vgui::ScrollBarSlider::OnCursorMoved subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void ScrollBarSlider_OnCursorMoved_1404E5C90(ScrollBarSlider* self, s32 x, s32 y) {
    if (!self->bDragging)
        return;

    s32 wide, tall;
    self->vtbl->GetSize(self, &wide, &tall);
    if (self->bVertical) {
        self->nobPos0 = self->dragStartNob0 + (y - self->dragStartY);
        self->nobPos1 = self->dragStartNob1 + (y - self->dragStartY);
        if (self->nobPos1 > tall) {
            s32 pos = self->nobPos0 - self->nobPos1 + tall;
            self->nobPos1 = tall;
            s32 maximum = self->rangeMax;
            static_cast<volatile ScrollBarSlider*>(self)->nobPos0 = pos;

            static_cast<volatile ScrollBarSlider*>(self)->vtbl->SetValue(self, maximum - self->rangeWindow);
        }
    } else {
        self->nobPos0 = self->dragStartNob0 + (x - self->dragStartX);
        self->nobPos1 = self->dragStartNob1 + (x - self->dragStartX);
        if (self->nobPos1 > wide) {
            self->nobPos0 += wide - self->nobPos1;
            self->nobPos1 = wide;
        }
    }

    if (self->nobPos0 < 0) {
        self->nobPos1 -= self->nobPos0;
        static_cast<volatile ScrollBarSlider*>(self)->nobPos0 = 0;

        static_cast<volatile ScrollBarSlider*>(self)->vtbl->SetValue(self, 0);
    }

    self->vtbl->Repaint(self, false, 0);
    self->vtbl->vfunc_253(self);
    self->vtbl->vfunc_254(self);
}
