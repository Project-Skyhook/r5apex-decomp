// VGUI: updates the active mouse cursor shape for vgui::Panel.
#include "tier0/platform.h"

namespace
{
struct Drag
{
    bool enabled;
    byte reserved;
    bool dragging, moved;
};
struct Panel
{
    struct Methods
    {
        void* (*Handle)(Panel*);
        void* pad[38];
        bool (*Visible)(Panel*);
        void* pad2[7];
        void* (*Parent)(Panel*);
        void* pad3[2];
        bool (*HasParent)(Panel*, void*);
        void* pad4[18];
        int (*Cursor)(Panel*);
        void* pad5[13];
        bool (*BuildMode)(Panel*);
    }* methods;
    byte pad[0x28];
    Drag* drag;
    byte pad2[0xb0];
    unsigned group;
};
struct Group
{
    struct Methods
    {
        void* slots[25];
        int (*Cursor)(Group*, Panel*);
    }* methods;
};
struct Entry
{
    int serial;
    Group* value;
};
extern "C" Entry* g_Entries_1641E4F28;
extern "C" unsigned g_Count_1641E4F40;
struct Surface
{
    struct Methods
    {
        void* slots[9];
        void* (*Root)(Surface*);
        void* slots2[57];
        void (*SetCursor)(Surface*, int);
    }* methods;
};
extern "C" Surface* g_Surface_14D40B3B0;
struct Input
{
    struct Methods
    {
        void* slots[15];
        int (*Override)(Input*);
    }* methods;
};
extern "C" Input* g_Input_14D40B3B8;
struct Panels
{
    struct Methods
    {
        void* slots[31];
        bool (*Visible)(Panels*, void*);
        void* slots1[7];
        void* (*Parent)(Panels*, void*);
        void* slots2[38];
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

// @decomp va=0x1404c68c0 symbol=Panel_UpdateCursor_1404C68C0 status=cleaned name=vgui::Panel::UpdateCursor subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Panel_UpdateCursor_1404C68C0(Panel* self)
{
    bool visible = self->methods->Visible(self);
    if (!visible || self->drag->dragging || Current())
        return;
    for (void* parent = self->methods->Parent(self); parent; parent = g_Panels_14D40B358->methods->Parent(g_Panels_14D40B358, parent))
        visible &= g_Panels_14D40B358->methods->Visible(g_Panels_14D40B358, parent);
    if (visible)
    {
        auto methods = self->methods;
        if (!methods->HasParent(self, g_Surface_14D40B3B0->methods->Root(g_Surface_14D40B3B0)))
            return;
        int cursor = self->methods->Cursor(self);
        if (self->methods->BuildMode(self))
        {
            auto group = Resolve(self->group);
            cursor = group->methods->Cursor(group, self);
        }
        if (g_Input_14D40B3B8->methods->Override(g_Input_14D40B3B8))
            cursor = g_Input_14D40B3B8->methods->Override(g_Input_14D40B3B8);
        g_Surface_14D40B3B0->methods->SetCursor(g_Surface_14D40B3B0, cursor);
    }
}
