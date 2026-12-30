#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Layout
{
    struct Methods
    {
        void* pad00[5];
        void (*Solve)(Layout*);
    }* methods;
};
struct Panel
{
    struct Methods
    {
        void* pad00[39];
        bool (*IsVisible)(Panel*);
        void* pad140[66];
        void (*Repaint)(Panel*);
        void* pad358[32];
        void (*PerformLayout)(Panel*);
    }* methods;
    byte pad08[0x38];
    Layout* layout;
    byte pad48[0x50];
    u32 flags;
};
}

// @decomp va=0x1404c40c0 symbol=Panel_SolveLayout status=cleaned subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Panel_SolveLayout(Panel* self)
{
    if (self->methods->IsVisible(self))
    {
        if (self->layout)
            self->layout->methods->Solve(self->layout);
        u32 flags = self->flags;
        if (byte(flags >> 7) & 1)
        {
            static_cast<volatile Panel*>(self)->flags = (flags & ~0x80u) | 0x800u;
            static_cast<volatile Panel*>(self)->methods->PerformLayout(self);
            self->flags &= ~0x800u;
            _ReadBarrier();
        }
    }
    self->methods->Repaint(self);
}
