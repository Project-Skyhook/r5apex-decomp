#include <intrin.h>
// @decomp-flags /fp:precise
#include "tier0/platform.h"

namespace {
struct Control
{
    struct Methods {
        void* pad[72];
        void (*Layout)(Control*, bool, bool);
        void* pad2[248];
        void (*Enable)(Control*, bool);
    }* methods;
};
struct Image
{
    struct Methods {
        void* pad[5];
        void (*SetColor)(Image*, unsigned);
    }* methods;
};
#pragma pack(push, 2)
struct Frame
{
    struct Methods {
        void* pad[66];
        void (*SetBackground)(Frame*, unsigned);
        void* pad2[216];
        void (*Activate)(Frame*);
    }* methods;
    byte pad[0x2da];
    unsigned active, inactive, activeBg, inactiveBg;
    byte pad2[6];
    Image* title;
    byte pad3[0x48];
    Control* buttons[4];
    Control* system;
    byte gap[8];
    float duration, transition;
    byte pad4[0x1c];
    byte flags, options;
};
#pragma pack(pop)
struct Controller;
extern "C" Controller* Controller_1404847A0();
extern "C" void Animate_140487870(Controller*, Frame*, const char*, unsigned, float, float, int, float);
extern "C" void SetActive_1404A37A0(Control*, bool);
static FORCEINLINE void Background(Frame* self, const unsigned& color)
{
    if (self->transition != 0 && !(self->options & 2)) {
        float duration = self->duration;
        Animate_140487870(Controller_1404847A0(), self, "BgColor", color, 0, duration, 0, 0);
    } else {
        self->methods->SetBackground(self, color);
    }
}
}

// @decomp va=0x1404a5640 symbol=Frame_Active_1404A5640 status=cleaned name=vgui::Frame::SetTitleBarActive subsys=vgui_and_input
extern "C" void Frame_Active_1404A5640(Frame* self, bool active)
{
    self->buttons[0]->methods->Enable(self->buttons[0], !active);
    self->buttons[1]->methods->Enable(self->buttons[1], !active);
    self->buttons[3]->methods->Enable(self->buttons[3], !active);
    self->buttons[2]->methods->Enable(self->buttons[2], !active);
    SetActive_1404A37A0(self->system, active);

    self->buttons[0]->methods->Layout(self->buttons[0], false, false);
    self->buttons[1]->methods->Layout(self->buttons[1], false, false);
    self->buttons[2]->methods->Layout(self->buttons[2], false, false);
    self->buttons[3]->methods->Layout(self->buttons[3], false, false);
    self->system->methods->Layout(self->system, false, false);
    auto title = self->title;
    auto methods = title->methods;
    if (active)
        methods->SetColor(title, self->active);
    else
        methods->SetColor(title, self->inactive);

    if (active) {
        Background(self, self->activeBg);
        if (self->flags & 8)
            self->methods->Activate(self);
    } else {
        Background(self, self->inactiveBg);
    }
}
