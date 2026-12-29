#include "tier0/platform.h"

namespace {
struct Panel {
    struct Methods {
        void* (*Handle)(Panel*);
        void* slot1[4];
        void (*PerformLayout)(Panel*);
        void* slot6[56];
        void (*SetEnabled)(Panel*, bool);
        void* slot63[9];
        void (*InvalidateLayout)(Panel*, bool, bool);
        void* slot73[166];
        void (*SetValue)(Panel*, int);
        int (*GetValue)(Panel*);
        void (*SetRange)(Panel*, int, int);
        void (*GetRange)(Panel*, int&, int&);
        void (*SetRangeWindow)(Panel*, int);
        int (*GetRangeWindow)(Panel*);
        void* slot245[6];
        void (*SetStep)(Panel*, int);
        void* slot252[14];
        void (*SetScrollbarVisible)(Panel*, bool);
    }* methods;
};
struct PanelSystem {
    struct Methods {
        void* slots[2];
        void (*SetPos)(PanelSystem*, void*, int, int);
        void* slots3[8];
        void (*SetSize)(PanelSystem*, void*, int, int);
        void (*GetSize)(PanelSystem*, void*, int&, int&);
    }* methods;
};
struct Surface {
    struct Methods {
        void* slots[54];
        void (*GetScreenSize)(Surface*, int&, int&);
    }* methods;
};
struct RichText : Panel {
    byte pad[0x278];
    Panel* scroll;
    byte flags[3];
    bool autoHide;
    byte pad2[0x3c];
    int lines;
    byte pad3[0x2c];
    bool dirty;
    byte pad4[0x27];
    int fontHeight;
    int minimumHeight;
    byte pad5[0x5c];
    int spacing;
};
}
extern "C" PanelSystem* panels_14D40B358;
extern "C" Surface* surface_14D40B3B0;

// @decomp va=0x1404dd620 symbol=RichText_Scroll_1404DD620 status=cleaned name=vgui::RichTextCommon::LayoutVerticalScrollBar subsys=vgui_and_input
extern "C" void RichText_Scroll_1404DD620(RichText* self)
{
    self->dirty = false;
    const int value = self->scroll->methods->GetValue(self->scroll);
    bool atEnd = false;
    int minimum, maximum;
    self->scroll->methods->GetRange(self->scroll, minimum, maximum);
    if (maximum && self->scroll->methods->GetRangeWindow(self->scroll) + minimum + value == maximum)
        atEnd = true;

    PanelSystem* system;
    int w, h, sw, sh, width, height;
    system = panels_14D40B358;
    system->methods->GetSize(system, self->methods->Handle(self), w, h);
    system = panels_14D40B358;
    system->methods->GetSize(system, self->scroll->methods->Handle(self->scroll), sw, sh);
    const int x = w - sw;
    system = panels_14D40B358;
    system->methods->SetPos(system, self->scroll->methods->Handle(self->scroll), x, 0);
    system = panels_14D40B358;
    system->methods->GetSize(system, self->scroll->methods->Handle(self->scroll), width, height);
    const int scrollHeight = h;
    system = panels_14D40B358;
    const int scrollWidth = width;
    Panel* scroll = self->scroll;
    PanelSystem* panels = system;
    panels->methods->SetSize(panels, scroll->methods->Handle(scroll), scrollWidth, scrollHeight);

    int screenWidth, screenHeight;
    surface_14D40B3B0->methods->GetScreenSize(surface_14D40B3B0, screenWidth, screenHeight);
    int minHeight = self->minimumHeight;
    int lineHeight = self->fontHeight * screenHeight / 1080;
    lineHeight = lineHeight < minHeight ? minHeight : lineHeight;
    int count = self->lines;
    int window = h / (lineHeight + self->spacing);
    if (count <= window)
    {
        self->scroll->methods->SetEnabled(self->scroll, false);
        self->scroll->methods->SetRange(self->scroll, 0, count);
        self->scroll->methods->SetRangeWindow(self->scroll, count);
        self->scroll->methods->SetValue(self->scroll, 0);
        if (self->autoHide)
            self->methods->SetScrollbarVisible(self, false);
        return;
    }
    if (self->autoHide)
        self->methods->SetScrollbarVisible(self, true);
    self->scroll->methods->SetRange(self->scroll, 0, count);
    self->scroll->methods->SetRangeWindow(self->scroll, window);
    self->scroll->methods->SetEnabled(self->scroll, true);
    self->scroll->methods->SetStep(self->scroll, 1);
    if (atEnd)
        self->scroll->methods->SetValue(self->scroll, count - window);
    self->scroll->methods->InvalidateLayout(self->scroll, false, false);
    self->scroll->methods->PerformLayout(self->scroll);
}
