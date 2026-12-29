// VGUI: dispatches internal cursor-moved events for vgui::Panel.
#include "tier0/platform.h"

namespace
{
struct Drag
{
    bool enabled;
    byte reserved;
    bool dragging, moved;
};
struct Panel;
struct Tooltip
{
    struct Methods
    {
        void* unused;
        void (*SetText)(Tooltip*, const char*);
        void* unused2;
        void (*Show)(Tooltip*, Panel*);
    }* methods;
};
struct Panel
{
    struct Methods
    {
        void* (*Handle)(Panel*);
        void* s0[14];
        void (*Focus)(Panel*, int);
        void* s1[67];
        bool (*BuildMode)(Panel*);
        bool (*Blocked)(Panel*);
        void* s2[22];
        void (*CursorMoved)(Panel*, int, int);
        void* s3[36];
        bool (*MouseEnabled)(Panel*);
        void* s4[19];
        Drag* (*DragInfo)(Panel*);
        void* s5[42];
        void (*UpdateDrag)(Panel*);
        void (*EndDrag)(Panel*, bool, int, bool);
    }* methods;
    byte pad[0x38];
    Tooltip* tooltip;
    byte pad2[0xa0];
    unsigned group;
    byte pad3[0x3c];
    const char* text;
};
struct Group
{
    struct Methods
    {
        void* slots[19];
        bool (*CursorMoved)(Group*, int, int, Panel*);
    }* methods;
};
struct Entry
{
    int serial;
    Group* value;
};
extern "C" Entry* g_Entries_1641E4F28;
extern "C" unsigned g_Count_1641E4F40;
struct Input
{
    struct Methods
    {
        void* slots[18];
        bool (*Down)(Input*, int);
    }* methods;
};
extern "C" Input* g_Input_14D40B3B8;
struct Panels
{
    struct Methods
    {
        void* slots[19];
        void (*Pos)(Panels*, void*, int&, int&);
        void* slots2[58];
        Panel* (*Resolve)(Panels*, void*, const char*);
    }* methods;
};
struct VGui
{
    struct Methods
    {
        void* slots[19];
        void* (*FromHandle)(VGui*, s64);
    }* methods;
};
extern "C" VGui* g_VGui_14D40B3C0;
extern "C" Panels* g_Panels_14D40B358;
extern "C" s64 g_DraggingSlider_1417386C8;
extern "C" char g_Module_167F4FAF0[];

extern "C" bool CheckPanel_1404C5740(void*);
static bool g_Focus_14D410872;
extern "C" bool g_ForceFocus_14D410873;
static FORCEINLINE Panel* Current()
{
    if (g_DraggingSlider_1417386C8 != -1)
    {
        auto handle = g_VGui_14D40B3C0->methods->FromHandle(g_VGui_14D40B3C0, g_DraggingSlider_1417386C8);
        if (handle)
            return g_Panels_14D40B358->methods->Resolve(g_Panels_14D40B358, handle, g_Module_167F4FAF0);
    }
    return nullptr;
}

static FORCEINLINE Group* Resolve(unsigned id)
{
    if (id != ~0u)
    {
        unsigned index = id & 0xfffff;
        if (index < g_Count_1641E4F40)
        {
            auto& entry = g_Entries_1641E4F28[index];
            if ((entry.serial & 0x7fffffff) == (id >> 20) && entry.serial >= 0)
                return entry.value;
        }
    }
    return nullptr;
}
}

// @decomp va=0x1404c5290 symbol=Panel_CursorMoved_1404C5290 status=cleaned name=vgui::Panel::InternalCursorMoved subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Panel_CursorMoved_1404C5290(Panel* self, int x, int y)
{
    if (Current())
    {
        auto old = Current();
        bool moved = old->methods->DragInfo(old)->moved;
        old = Current();
        old->methods->UpdateDrag(old);
        if (moved)
        {
            if (g_Input_14D40B3B8->methods->Down(g_Input_14D40B3B8, 70))
            {
                old = Current();
                old->methods->EndDrag(old, true, -1, true);
            }
            return;
        }
    }
    if (!CheckPanel_1404C5740(self->methods->Handle(self)) || self->methods->Blocked(self) || !self->methods->MouseEnabled(self))
        return;
    if (self->methods->BuildMode(self))
    {
        auto group = Resolve(self->group);
        if (group->methods->CursorMoved(group, x, y, self))
            return;
    }
    if (self->tooltip)
    {
        if (self->text)
            self->tooltip->methods->SetText(self->tooltip, self->text);
        self->tooltip->methods->Show(self->tooltip, self);
    }
    if (g_Focus_14D410872 || g_ForceFocus_14D410873)
    {
        g_Focus_14D410872 = false;
        self->methods->Focus(self, 0);
    }
    int left, top;
    auto panels = g_Panels_14D40B358;
    auto methods = panels->methods;
    methods->Pos(panels, self->methods->Handle(self), left, top);
    x -= left;
    y -= top;
    self->methods->CursorMoved(self, x, y);
}
