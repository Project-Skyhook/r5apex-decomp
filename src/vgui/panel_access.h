#pragma once

#include "tier0/platform.h"

namespace PanelAccess
{
struct Panel
{
    struct Methods
    {
        void* (*Handle)(Panel*);
        void* pad08[16];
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
        void* pad238;
        void (*Invalidate)(Panel*, bool, int);
        void* pad248[68];
        void (*SetChildFlag)(Panel*, bool);
        void* pad470;
        void (*SetEnabled)(Panel*, bool);
        void* pad480[43];
        void (*Notify)(Panel*);
        void (*OnChild)(Panel*);
        void* pad5E8[52];
        bool (*IsHorizontal)(Panel*);
        void* pad790[7];
        void (*SetButtonOffset)(Panel*, int);
        void* pad7D0[68];
        void (*Draw)(Panel*, int, int, int, int);
    }* methods;
    byte reserved[0x90];
    u32 flags;
};

struct PanelManager
{
    struct Methods
    {
        void* pad[12];
        void (*GetSize)(PanelManager*, void*, int*, int*);
        void* pad68[8];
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
        void* pad1A8[13];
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
