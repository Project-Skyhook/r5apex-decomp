#include "tier0/platform.h"

namespace
{
struct ISurface {
    struct Methods {
        void* pad0[13];
        void (*DrawSetColor)(ISurface*, s32);
        void* pad70[2];
        void (*DrawFilledRect)(ISurface*, s32, s32, s32, s32);
        void* pad88[7];
        void (*DrawSetTextColor)(ISurface*, s32);
    }* vtbl;
};
extern "C" ISurface* g_pISurface_14d40b3b0;

struct IImage {
    struct Methods {
        void (*Paint)(IImage*);
        void (*SetPos)(IImage*, s32, s32);
        void* pad10;
        void (*GetSize)(IImage*, s32*, s32*);
        void* pad20;
        void (*SetColor)(IImage*, s32);
    }* vtbl;
};

struct IBorder {
    struct Methods {
        void* pad[2];
        void (*Paint)(IBorder*, s32, s32, s32, s32);
    }* vtbl;
};

struct Slider {
    struct Methods {
        void* pad0[5];
        void (*Invalidate)(Slider*);
        void* pad30[(0x1F8 - 0x30) / 8];
        bool (*IsEnabled)(Slider*);
        void* pad200[(0x828 - 0x200) / 8];
        void (*GetSliderBounds)(Slider*, s32*, s32*, s32*, s32*);
        void (*GetRangePos)(Slider*, s32, float*);
    }* vtbl;
    u8 pad08[0xD8];
    s32 m_FgColor;
    u8 padE4[0x198];
    s32 m_nMinPos;
    s32 m_nMaxPos;
    u8 pad284[0x20];
    s32 m_nValue;
    u8 pad2A8[8];
    IBorder* m_pBorder;
    u8 pad2B8[8];
    float m_flKnobW;
    s32 pad2C4;
    IImage* leftLabel;
    IImage* rightLabel;
    s32 enabledColor;
    s32 pad2DC;
    s32 disabledColor;
};
}

// @decomp va=0x1404ed520 symbol=Slider_PaintLabels_1404ED520 status=cleaned name=vgui::Slider::PaintLabels subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Slider_PaintLabels_1404ED520(Slider* self) {
    s32 left, top, right, bottom;
    self->vtbl->GetSliderBounds(self, &left, &top, &right, &bottom);
    top += 12;
    bool enabled = self->vtbl->IsEnabled(self);
    auto surface = g_pISurface_14d40b3b0;

    if (enabled)
        static_cast<volatile ISurface*>(surface)->vtbl->DrawSetTextColor(surface, self->enabledColor);
    else
        static_cast<volatile ISurface*>(surface)->vtbl->DrawSetTextColor(surface, self->disabledColor);
    if (self->leftLabel) {
        self->leftLabel->vtbl->SetPos(self->leftLabel, 0, top);
        bool active = self->vtbl->IsEnabled(self);
        auto label = self->leftLabel;
        auto setColor = label->vtbl->SetColor;
        if (active)
            setColor(label, self->enabledColor);
        else
            setColor(label, self->disabledColor);
        self->leftLabel->vtbl->Paint(self->leftLabel);
    }
    if (self->rightLabel) {
        s32 w, h;
        self->rightLabel->vtbl->GetSize(self->rightLabel, &w, &h);
        self->rightLabel->vtbl->SetPos(self->rightLabel, right - w, top);
        bool active = self->vtbl->IsEnabled(self);
        auto label = self->rightLabel;
        auto setColor = label->vtbl->SetColor;
        if (active)
            setColor(label, self->enabledColor);
        else
            setColor(label, self->disabledColor);
        self->rightLabel->vtbl->Paint(self->rightLabel);
    }
}
