#pragma once

#include "tier0/platform.h"

namespace PanelAccess
{
struct Panel
{
    struct Methods
    {
        void* (*Handle)(Panel*);
        void* pad08[14];
        void (*SetDragging)(Panel*, bool);
        void* pad80;
        void (*RequestFocus)(Panel*, int);
        void* pad90[3];
        void* (*CurrentFocus)(Panel*);
        void* padB0[5];
        bool (*Check)(Panel*);
        void* padE0[11];
        bool (*IsVisible)(Panel*);
        void* pad140[6];
        Panel* (*Parent)(Panel*);
        void* pad178[16];
        bool (*CanDraw)(Panel*);
        void* pad200[6];
        bool (*IsEnabled)(Panel*);
        bool (*AcceptDrop)(Panel*, Panel*);
        void (*Invalidate)(Panel*, bool, int);
        void* pad248[15];
        Panel* (*Hotkey)(Panel*, u16);
        void* pad2C8[33];
        void (*OnPressed)(Panel*, int, int);
        bool (*ConsumePress)(Panel*, int, int);
        void* pad3E0[17];
        void (*SetChildFlag)(Panel*, bool);
        void* pad470;
        void (*SetEnabled)(Panel*, bool);
        void* pad480;
        bool (*AcceptInput)(Panel*);
        void* pad490[41];
        void (*Notify)(Panel*);
        void (*OnChild)(Panel*);
        void (*NotifyFocus)(Panel*, Panel*);
        void* pad5F0[51];
        bool (*IsHorizontal)(Panel*);
        void* pad790[7];
        void (*SetButtonOffset)(Panel*, int);
        void* pad7D0[68];
        void (*Draw)(Panel*, int, int, int, int);
    }* methods;
    byte reserved[0x28];
    struct DragSettings { int mode, distance; }* drag;
    byte pad38[4];
    u32 color;
    byte pad40[0x58];
    u32 flags;
};

struct PanelManager
{
    struct Methods
    {
        void* pad[2];
        void (*SetPosition)(PanelManager*, void*, int, int);
        void (*GetPosition)(PanelManager*, void*, int*, int*);
        void* pad20[7];
        void (*SetSize)(PanelManager*, void*, int, int);
        void (*GetSize)(PanelManager*, void*, int*, int*);
        void* pad68[6];
        void (*GetAbsPos)(PanelManager*, void*, int*, int*);
        void* padA0;
        void (*GetClipRect)(PanelManager*, void*, int*, int*, int*, int*);
        void* padB0[5];
        bool (*IsPopup)(PanelManager*, void*);
        void* padE0;
        bool (*Contains)(PanelManager*, void*, int, int);
        void* padF0[3];
        int (*ChildCount)(PanelManager*, void*);
        void* (*Child)(PanelManager*, void*, int);
        void* (*Children)(PanelManager*, void*);
        void* pad120[6];
        bool (*IsAncestor)(PanelManager*, void*, void*);
        void* pad158[2];
        bool (*Visible)(PanelManager*, void*);
        void* pad170[6];
        void (*SetEnabled)(PanelManager*, void*, bool);
        void* pad1A8[9];
        void (*PostMessage)(PanelManager*, void*, void*, void*);
        void* pad1F8[3];
        void* (*Traverse)(PanelManager*, void*, int, int, bool);
        void* pad218[11];
        Panel* (*Resolve)(PanelManager*, void*, const char*);
    }* methods;
};
extern "C" PanelManager* g_Manager_14D40B358;
extern "C" char g_Module_167F4FAF0[];

static FORCEINLINE void GetSize(Panel* panel, int& w, int& h)
{
    auto mgr = g_Manager_14D40B358;
    auto methods = mgr->methods;
    methods->GetSize(mgr, panel->methods->Handle(panel), &w, &h);
}

static FORCEINLINE void GetAbsPos(Panel* panel, int& x, int& y)
{
    auto mgr = g_Manager_14D40B358;
    auto methods = mgr->methods;
    methods->GetAbsPos(mgr, panel->methods->Handle(panel), &x, &y);
}

static FORCEINLINE int ChildCount(Panel* panel)
{
    auto mgr = g_Manager_14D40B358;
    return mgr ? mgr->methods->ChildCount(mgr, panel->methods->Handle(panel)) : 0;
}

static FORCEINLINE Panel* Child(Panel* panel, int index)
{
    auto mgr = g_Manager_14D40B358;
    auto methods = mgr->methods;
    auto handle = methods->Child(mgr, panel->methods->Handle(panel), index);
    return methods->Resolve(mgr, handle, g_Module_167F4FAF0);
}
}
