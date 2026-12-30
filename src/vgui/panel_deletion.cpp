#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Panel
{
    struct Methods
    {
        void* (*Handle)(Panel*);
        void* pad08[36];
        void (*SetFlag)(Panel*, int);
    }* methods;
    byte pad08[0x90];
    u32 flags;
};
struct Gui
{
    struct Methods
    {
        void* pad00[10];
        bool (*IsRunning)(Gui*);
        void* pad58[9];
        void (*MarkForDeletion)(Gui*, void*);
    }* methods;
};
extern "C" Gui* g_Gui_14D40B3C0;
}

// @decomp va=0x1404c9550 symbol=Panel_MarkForDeletion status=cleaned subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Panel_MarkForDeletion(Panel* self)
{
    if (!(byte(self->flags) & 1))
    {
        self->flags |= 1;
        _ReadBarrier();
        self->flags &= ~0x40u;
        auto gui = g_Gui_14D40B3C0;
        if (gui->methods->IsRunning(gui))
        {
            gui = g_Gui_14D40B3C0;
            gui->methods->MarkForDeletion(gui, self->methods->Handle(self));
        }
        else
            self->methods->SetFlag(self, 1);
    }
}
