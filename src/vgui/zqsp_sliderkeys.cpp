#include "tier0/platform.h"

namespace
{
struct Panel
{
    struct Methods
    {
        byte pad0[0x778 - 0x0];
        void (*SetValue)(Panel*, int, bool);
        int (*Value)(Panel*);
        byte pad788[0x790 - 0x788];
        void (*Range)(Panel*, int&, int&);
    }* methods;
    byte pad[0x2e8 - 8];
    int steps;
};
extern "C" void BaseKey_1404C76A0(Panel*, int);
}

// @decomp va=0x1404ede10 symbol=SliderKey_1404EDE10 status=cleaned name=Slider::OnKeyCodeTyped subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void SliderKey_1404EDE10(Panel* self, int key)
{
    int value;
    switch (key)
    {
    case 89:
    case 90:
        value = self->methods->Value(self);
        self->methods->SetValue(self, value - 1, true);
        return;
    case 88:
    case 91:
        value = self->methods->Value(self);
        self->methods->SetValue(self, value + 1, true);
        return;
    case 77:
    {
        int low, high;
        self->methods->Range(self, low, high);
        float page = (float(high) - float(low)) / float(self->steps);
        value = self->methods->Value(self);
        self->methods->SetValue(self, value - int(page), true);
        return;
    }
    case 76:
    {
        int low, high;
        self->methods->Range(self, low, high);
        float page = (float(high) - float(low)) / float(self->steps);
        value = self->methods->Value(self);
        self->methods->SetValue(self, value + int(page), true);
        return;
    }
    case 74:
    {
        int low, high;
        self->methods->Range(self, low, high);
        self->methods->SetValue(self, low, true);
        return;
    }
    case 75:
    {
        int low, high;
        self->methods->Range(self, low, high);
        self->methods->SetValue(self, high, true);
        return;
    }
    default:
        BaseKey_1404C76A0(self, key);
        return;
    }
}
