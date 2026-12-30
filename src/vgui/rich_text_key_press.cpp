#include "tier0/platform.h"

namespace
{
struct Panel
{
    struct Methods
    {
        void* pad00[0x5b8 / 8];
        void (*PreviousPage)(Panel*);
        void (*NextPage)(Panel*);
        void* pad5C8[(0x848 - 0x5c8) / 8];
        void (*ScrollLines)(Panel*, int);
    }* methods;
};
extern "C" void PanelKey_1404C72B0(Panel*, int);
}

// @decomp va=0x1404dde70 symbol=RichText_OnKeyCodePressed_1404DDE70 status=cleaned name=vgui::RichTextCommon::OnKeyCodePressed subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RichText_OnKeyCodePressed_1404DDE70(Panel* self, int code)
{
    switch (code)
    {
    case 243:
    case 268:
        self->methods->ScrollLines(self, 3);
        return;
    case 245:
    case 267:
        self->methods->ScrollLines(self, -3);
        return;
    case 262:
        self->methods->PreviousPage(self);
        return;
    case 261:
        self->methods->NextPage(self);
        return;
    default:
        PanelKey_1404C72B0(self, code);
        return;
    }
}
