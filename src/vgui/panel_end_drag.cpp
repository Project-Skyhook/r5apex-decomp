// @decomp-ltcg
#include "panel_access.h"

using namespace PanelAccess;

namespace
{
struct CursorManager
{
    struct Methods { void* pad[9]; void (*Restore)(CursorManager*, void**); }* methods;
};
struct Surface
{
    struct Methods { void* pad[69]; void (*SetCursor)(Surface*, void*); }* methods;
};
struct Input
{
    struct Methods { void* pad[4]; void* (*Focus)(Input*); }* methods;
};
struct CommandLine
{
    struct Methods
    {
        void* pad[4];
        const char* (*ParmValue)(CommandLine*, const char*, const char*);
    }* methods;
};
extern "C" CursorManager* g_CursorManager_14D40B350;
extern "C" Input* g_Input_14D40B3B8;
extern "C" Surface* g_Surface_14D40B3B0;
extern "C" CommandLine g_CommandLine_141F07600;
extern "C" bool g_Ready_167208B0D;
extern "C" bool g_Dragging_14D410873;
extern "C" bool g_Notify_14D4108BC;
extern "C" void* g_Cursor_14D4108C0;
}

// @decomp va=0x1404c7150 symbol=Panel_EndDrag status=cleaned subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Panel_EndDrag(Panel* self)
{
    if (g_Dragging_14D410873)
    {
        if (g_Cursor_14D4108C0)
        {
            auto cursor = g_CursorManager_14D40B350;
            cursor->methods->Restore(cursor, &g_Cursor_14D4108C0);
            auto surface = g_Surface_14D40B3B0;
            surface->methods->SetCursor(surface, nullptr);
        }
        g_Dragging_14D410873 = false;
        self->methods->SetDragging(self, false);
    }
    auto command = !g_Ready_167208B0D ? nullptr : &g_CommandLine_141F07600;
    if (command->methods->ParmValue(command, "-tools", nullptr) || !g_Notify_14D4108BC)
        return;

    auto input = g_Input_14D40B3B8;
    auto manager = g_Manager_14D40B358;
    auto methods = manager->methods;
    auto focus = methods->Resolve(manager, input->methods->Focus(input), "ClientDLL");
    if (!focus || focus->methods->AcceptDrop(focus, self))
        self->methods->Notify(self);
}
