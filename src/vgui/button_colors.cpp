#include "tier0/platform.h"

namespace
{
struct Button
{
    struct Methods
    {
        void* pad[66];
        void (*SetBackground)(Button*, u32);
        void (*SetForeground)(Button*, u32);
        void* pad220[2];
        bool (*IsEnabled)(Button*);
        void* pad238[3];
        void (*SetBorder)(Button*, void*);
        void* pad258[235];
        u32* (*Foreground)(Button*, u32*);
        u32* (*Background)(Button*, u32*);
        void* pad9C0[7];
        void* (*Border)(Button*, bool, bool, bool, bool);
    }* methods;
    byte pad08[0x318];
    u16 flags;
};
extern "C" void UpdateLabel_1404AE010(Button*);
}

// @decomp va=0x1404981a0 symbol=Button_UpdateColors status=cleaned subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Button_UpdateColors(Button* self)
{
    auto methods = self->methods;
    u16 flags = self->flags;
    bool enabled = methods->IsEnabled(self);
    auto border = methods->Border(self, byte(flags >> 1) & 1, flags & 1, byte(flags >> 7) & 1, enabled);
    self->methods->SetBorder(self, border);
    {
        u32 color;
        methods = self->methods;
        methods->SetForeground(self, *methods->Foreground(self, &color));
    }
    {
        u32 color;
        methods = self->methods;
        methods->SetBackground(self, *methods->Background(self, &color));
    }
    UpdateLabel_1404AE010(self);
}
