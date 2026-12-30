#include "tier0/platform.h"

namespace
{
struct RadioButton
{
    struct Methods
    {
        void* pad00[287];
        bool (*IsSelected)(RadioButton*);
    }* methods;
};
extern "C" void BaseKeyCode_1404C76A0(RadioButton*, int);
extern "C" void RadioSelect_1404D9330(RadioButton*, bool);
extern "C" RadioButton* RadioNext_1404D9A60(RadioButton*, int);
}

// @decomp va=0x1404d9990 symbol=RadioButton_OnKeyCode status=cleaned subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RadioButton_OnKeyCode(RadioButton* self, int code)
{
    switch (code)
    {
    case 0x40:
    case 0x41:
        if (!self->methods->IsSelected(self))
            RadioSelect_1404D9330(self, true);
        else
            BaseKeyCode_1404C76A0(self, code);
        break;
    case 0x5a:
    case 0x5b:
        if (auto next = RadioNext_1404D9A60(self, 1))
            RadioSelect_1404D9330(next, true);
        break;
    case 0x58:
    case 0x59:
        if (auto next = RadioNext_1404D9A60(self, -1))
            RadioSelect_1404D9330(next, true);
        break;
    default:
        BaseKeyCode_1404C76A0(self, code);
        break;
    }
}
