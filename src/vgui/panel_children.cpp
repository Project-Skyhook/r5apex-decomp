#include "panel_access.h"

using namespace PanelAccess;

// @decomp va=0x1404d3670 symbol=Panel_NotifyChildren status=cleaned subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Panel_NotifyChildren(Panel* self, Panel* target)
{
    for (int i = 0; i != ChildCount(self); ++i)
    {
        Panel* child = Child(self, i);
        if (child)
            child->methods->OnChild(child);
    }
    target->methods->Notify(target);
}

// @decomp va=0x1404cdfd0 symbol=Panel_UpdateChildFlags status=cleaned subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Panel_UpdateChildFlags(Panel* self, bool value)
{
    if (value != bool(self->flags & 0x1000))
    {
        self->flags = value ? self->flags | 0x1000 : self->flags & ~0x1000;
        for (int i = 0; i < ChildCount(self); ++i)
        {
            Panel* child = Child(self, i);
            auto methods = child->methods;
            methods->SetChildFlag(child, self->methods->Check(self));
        }
    }
    self->methods->Invalidate(self, false, 0);
}

namespace
{
struct ChildSlot { Panel* panel; int prev, next; };
struct ChildList { byte pad[0x288]; ChildSlot* slots; byte pad290[16]; int head; };
}

// @decomp va=0x1404b9360 symbol=ChildList_MaxWidth status=cleaned subsys=vgui_and_input
extern "C" DECOMP_NOINLINE int ChildList_MaxWidth(ChildList* list)
{
    int result = 0;
    for (int i = list->head; i != -1; i = list->slots[i].next)
    {
        int w, h;
        GetSize(list->slots[i].panel, w, h);
        if (w > result)
            result = w + 25;
    }
    return result;
}

namespace
{
struct ScrollBar { byte pad[0x280]; Panel* buttons[2]; Panel* slider; };
}

// @decomp va=0x1404e4bb0 symbol=ScrollBar_UpdateButtonOffset status=cleaned subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void ScrollBar_UpdateButtonOffset(ScrollBar* self)
{
    if (!self->slider)
        return;
    int total = 0;
    for (int i = 0; i < 2; ++i)
    {
        if (!self->buttons[i] || !self->buttons[i]->methods->IsVisible(self->buttons[i]))
            continue;
        if (self->slider->methods->IsHorizontal(self->slider))
        {
            int w, h;
            GetSize(self->buttons[i], w, h);
            total += h;
        }
        else
        {
            int width, height;
            GetSize(self->buttons[i], width, height);
            total += width;
        }
    }
    self->slider->methods->SetButtonOffset(self->slider, total);
}

namespace
{
struct InsetPanel : Panel
{
    byte pad[0x280];
    byte drawFlags[4];
    byte pad324[0x53];
    bool active;
};
extern "C" void PaintBase_1404ABBC0(Panel*);
}

// @decomp va=0x1404980f0 symbol=Panel_DrawInset status=cleaned subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Panel_DrawInset(InsetPanel* self)
{
    if (!self->active)
        return;
    PaintBase_1404ABBC0(self);
    if (!self->methods->IsEnabled(self) || !self->methods->CanDraw(self) || !(self->drawFlags[1] & 1))
        return;
    int w, h;
    GetSize(self, w, h);
    self->methods->Draw(self, 3, 3, w - 4, h - 2);
}

namespace
{
struct Input
{
    struct Methods
    {
        void* pad[64];
        void* (*Modal)(Input*);
        void* pad208;
        bool (*IncludeModal)(Input*);
    }* methods;
};
extern "C" Input* g_Input_14D40B3B8;
}

// @decomp va=0x1404c5740 symbol=Panel_IsModalAllowed status=cleaned subsys=vgui_and_input
extern "C" DECOMP_NOINLINE bool Panel_IsModalAllowed(void* panel)
{
    auto input = g_Input_14D40B3B8;
    if (!input->methods->Modal(input))
        return true;
    bool result = false;
    input = g_Input_14D40B3B8;
    auto modal = input->methods->Modal(input);
    if (!modal)
        result = true;
    else if (g_Manager_14D40B358->methods->IsAncestor(g_Manager_14D40B358, panel, modal))
        result = true;
    input = g_Input_14D40B3B8;
    if (!input->methods->IncludeModal(input))
        result = !result;
    return result;
}
