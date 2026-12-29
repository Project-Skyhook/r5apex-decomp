// VGUI: moves focus to the next or previous sibling vgui::RadioButton.
#include "tier0/platform.h"

namespace
{
struct Button
{
    struct Methods
    {
        void* (*Handle)(Button*);
        void* slots[4];
        void (*Repaint)(Button*);
        void* slots1[9];
        void (*RequestFocus)(Button*, int);
        void* slots2[30];
        Button* (*Parent)(Button*);
        void* slots3[25];
        void (*InvalidateLayout)(Button*, bool, bool);
        void* slots4[249];
        int (*Position)(Button*);
        void* reserved;
        int (*Group)(Button*);
    }* methods;
    byte pad[0x478];
    int group;
    int checked;
    int position;
};
struct Panels
{
    struct Methods
    {
        void* slots[33];
        int (*Count)(Panels*, void*);
        void* (*Child)(Panels*, void*, int);
        void* slots2[43];
        void* (*Panel)(Panels*, void*, const char*);
    }* methods;
};
extern "C" Panels* g_Panels_14D40B358;
extern "C" char g_Module_167F4FAF0[];
extern "C" byte g_PanelType_1428825B0[];
extern "C" byte g_RadioButtonType_142887128[];
extern "C" Button* DynamicCast_14119FA5C(void*, int, byte*, byte*, int);

static FORCEINLINE int ChildCount(Button* parent)
{
    auto panels = g_Panels_14D40B358;
    if (panels)
    {
        auto methods = panels->methods;
        return methods->Count(panels, parent->methods->Handle(parent));
    }
    return 0;
}
}

// @decomp va=0x1404d9a60 symbol=RadioButton_MoveFocus_1404D9A60 status=cleaned name=vgui::RadioButton::MoveFocus subsys=vgui_and_input
extern "C" DECOMP_NOINLINE Button* RadioButton_MoveFocus_1404D9A60(Button* self, int direction)
{
    Button* next = nullptr;
    int highest = 0;
    Button* parent = self->methods->Parent(self);
    if (parent)
    {
        for (int i = 0; i < ChildCount(parent); ++i)
        {
            auto panels = g_Panels_14D40B358;
            auto methods = panels->methods;
            auto handle = methods->Child(panels, parent->methods->Handle(parent), i);
            auto panel = methods->Panel(panels, handle, g_Module_167F4FAF0);
            auto button = DynamicCast_14119FA5C(panel, 0, g_PanelType_1428825B0, g_RadioButtonType_142887128, 0);
            if (!button || button->methods->Group(button) != self->group)
                continue;
            if (button->methods->Position(button) == self->position + direction)
            {
                next = button;
                break;
            }
            if (button->methods->Position(button) == 0 && direction == 1)
                next = button;
            else if (button->methods->Position(button) > highest && direction == -1)
            {
                next = button;
                highest = button->methods->Position(button);
            }
            else if (!next)
                next = button;
        }
        if (next)
            next->methods->RequestFocus(next, 0);
        self->methods->InvalidateLayout(self, false, false);
        self->methods->Repaint(self);
    }
    return next;
}
