#include "tier0/platform.h"

namespace
{
struct Color
{
    byte r, g, b, a;
};

#define BUTTON_SLOT(n) virtual void Reserved##n() = 0;
#define BUTTON_TEN(n) BUTTON_SLOT(n##0) BUTTON_SLOT(n##1) BUTTON_SLOT(n##2) BUTTON_SLOT(n##3) BUTTON_SLOT(n##4) \
                      BUTTON_SLOT(n##5) BUTTON_SLOT(n##6) BUTTON_SLOT(n##7) BUTTON_SLOT(n##8) BUTTON_SLOT(n##9)

struct Button
{
    BUTTON_TEN(0) BUTTON_TEN(1) BUTTON_TEN(2) BUTTON_TEN(3) BUTTON_TEN(4) BUTTON_TEN(5)
    BUTTON_SLOT(60) BUTTON_SLOT(61) BUTTON_SLOT(62) BUTTON_SLOT(63) BUTTON_SLOT(64) BUTTON_SLOT(65)
    virtual void SetBackground(Color) = 0;
    virtual void SetForeground(Color) = 0;
    BUTTON_SLOT(68) BUTTON_SLOT(69)
    virtual bool IsEnabled() = 0;
    BUTTON_SLOT(71) BUTTON_SLOT(72) BUTTON_SLOT(73)
    virtual void SetBorder(void*) = 0;
    BUTTON_SLOT(75) BUTTON_SLOT(76) BUTTON_SLOT(77) BUTTON_SLOT(78) BUTTON_SLOT(79)
    BUTTON_TEN(8) BUTTON_TEN(9) BUTTON_TEN(10) BUTTON_TEN(11) BUTTON_TEN(12)
    BUTTON_TEN(13) BUTTON_TEN(14) BUTTON_TEN(15) BUTTON_TEN(16) BUTTON_TEN(17)
    BUTTON_TEN(18) BUTTON_TEN(19) BUTTON_TEN(20) BUTTON_TEN(21) BUTTON_TEN(22)
    BUTTON_TEN(23) BUTTON_TEN(24) BUTTON_TEN(25) BUTTON_TEN(26) BUTTON_TEN(27)
    BUTTON_SLOT(280) BUTTON_SLOT(281) BUTTON_SLOT(282) BUTTON_SLOT(283)
    BUTTON_SLOT(284) BUTTON_SLOT(285) BUTTON_SLOT(286)
    virtual bool IsActive() = 0;
    BUTTON_SLOT(288) BUTTON_SLOT(289)
    BUTTON_TEN(29) BUTTON_TEN(30)
    virtual Color Foreground() = 0;
    virtual Color Background() = 0;
    BUTTON_SLOT(312) BUTTON_SLOT(313) BUTTON_SLOT(314) BUTTON_SLOT(315)
    BUTTON_SLOT(316) BUTTON_SLOT(317) BUTTON_SLOT(318)
    virtual void* Border(bool, bool, bool, bool) = 0;

    byte pad08[0x318];
    u16 flags;
    byte pad322[0x162];
    Color color;
};
#undef BUTTON_TEN
#undef BUTTON_SLOT
extern "C" void UpdateLabel_1404AE010(Button*);
}

// @decomp va=0x1404981a0 symbol=Button_UpdateColors status=cleaned subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Button_UpdateColors(Button* self)
{
    u16 flags = self->flags;
    auto border = self->Border(byte(flags >> 1) & 1, flags & 1, byte(flags >> 7) & 1, self->IsEnabled());
    self->SetBorder(border);
    self->SetForeground(self->Foreground());
    self->SetBackground(self->Background());
    UpdateLabel_1404AE010(self);
}

// @decomp va=0x1404d95d0 symbol=Button_ApplyTextColor status=cleaned subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Button_ApplyTextColor(Button* self)
{
    if (self->IsActive())
        self->SetForeground(self->color);
    else
        self->SetForeground(self->Foreground());
    Button_UpdateColors(self);
}
