#include "tier0/platform.h"

namespace
{
struct RadioButton
{
    struct Methods
    {
        void* pad[5];
        void (*Layout)(RadioButton*);
        void* pad30[16];
        int (*TabPosition)(RadioButton*);
        void* padB8[49];
        void (*Invalidate)(RadioButton*, bool, int);
        void (*SetTabPosition)(RadioButton*, int);
        void* pad250[211];
        void (*Update)(RadioButton*);
        void* pad8F0[23];
        void (*Notify)(RadioButton*, int, int);
    }* methods;
    byte pad08[0x318];
    u16 flags;
    byte pad322[0x15e];
    int group;
};
}

// @decomp va=0x1404d98c0 symbol=RadioButton_OnGroupChange status=cleaned subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RadioButton_OnGroupChange(RadioButton* self, int group)
{
    if (group != self->group)
        return;
    if (self->methods->TabPosition(self))
        self->group = self->methods->TabPosition(self);
    self->methods->SetTabPosition(self, 0);
    self->methods->Invalidate(self, false, 0);
    self->methods->Layout(self);
    if (byte(self->flags >> 7) & 1)
    {
        self->flags &= ~0x80;
        self->methods->Update(self);
        self->methods->Invalidate(self, false, 0);
        self->methods->Notify(self, 4, 0);
    }
}
