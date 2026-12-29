// VGui: compact panel pair, lookup, child count, scroll, forward, and vector helpers.
#include "tier0/platform.h"

namespace
{
struct Panel
{
    struct Methods
    {
        void* (*Handle)(Panel*);
        void (*Update)(Panel*, int);
        void* slots0[44];
        Panel* (*Target)(Panel*);
        void* slots1[165];
        void (*Dispatch)(Panel*, void*, void*);
        void* slots2[26];
        void (*SetValue)(Panel*, int);
        int (*GetValue)(Panel*);
    }* methods;
};

struct Manager
{
    struct Methods
    {
        void* slots0[33];
        int (*ChildCount)(Manager*, void*);
        void* slots1[44];
        Panel* (*Resolve)(Manager*, void*, const char*);
    }* methods;
};

struct Gui
{
    struct Methods
    {
        void* slots[19];
        void* (*HandleToPanel)(Gui*, s64);
    }* methods;
};

extern "C" Gui* g_Gui_14D40B3C0;
extern "C" Manager* g_PanelManager_14D40B358;
extern "C" char g_Module_167F4FAF0[];

FORCEINLINE Panel* Lookup(s64 handle)
{
    if (handle != -1)
    {
        auto gui = g_Gui_14D40B3C0;
        if (auto panel = gui->methods->HandleToPanel(gui, handle))
        {
            auto manager = g_PanelManager_14D40B358;
            return manager->methods->Resolve(manager, panel, g_Module_167F4FAF0);
        }
    }
    return nullptr;
}

FORCEINLINE void UpdatePair(byte* self, int value)
{
    auto current = reinterpret_cast<Panel**>(self + 0x150);
    for (size_t i = 0; i < 2; ++i, ++current)
        if (*current)
            (*current)->methods->Update(*current, value);
}

struct ListView
{
    byte pad[0x280];
    Panel* scroll;
};

struct Vector
{
    int* data;
    s64 capacity, grow;
    int size;
};
extern "C" void UtlMem4_Grow(Vector*, s64);
}

// @decomp va=0x140496e30 symbol=Panel_UpdatePair_140496E30 status=cleaned name=Panel_UpdatePair subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Panel_UpdatePair_140496E30(byte* self, int value)
{
    UpdatePair(self, value);
}

// @decomp va=0x1404c9500 symbol=Panel_EnablePair_1404C9500 status=cleaned name=Panel_EnablePair subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Panel_EnablePair_1404C9500(byte* self)
{
    UpdatePair(self, 1);
}

// @decomp va=0x1404cdea0 symbol=Panel_Lookup_1404CDEA0 status=cleaned name=Panel_Lookup subsys=vgui_and_input
extern "C" DECOMP_NOINLINE Panel* Panel_Lookup_1404CDEA0(s64* handle)
{
    return Lookup(*handle);
}

// @decomp va=0x1404ebab0 symbol=List_HasPanel_1404EBAB0 status=cleaned name=List_HasPanel subsys=vgui_and_input
extern "C" DECOMP_NOINLINE bool List_HasPanel_1404EBAB0(byte* self)
{
    return Lookup(*reinterpret_cast<s64*>(self + 0x348)) != nullptr;
}

// @decomp va=0x1404c8430 symbol=Panel_ChildCount_1404C8430 status=cleaned name=Panel_ChildCount subsys=vgui_and_input
extern "C" DECOMP_NOINLINE int Panel_ChildCount_1404C8430(Panel* panel)
{
    auto manager = g_PanelManager_14D40B358;
    return manager ? manager->methods->ChildCount(manager, panel->methods->Handle(panel)) : 0;
}

// @decomp va=0x1404b9320 symbol=ListView_Scroll_1404B9320 status=cleaned name=ListView_Scroll subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void ListView_Scroll_1404B9320(ListView* view, int delta)
{
    auto scroll = view->scroll;
    int value = scroll->methods->GetValue(scroll) - delta;
    view->scroll->methods->SetValue(view->scroll, value);
}

// @decomp va=0x1404c85b0 symbol=Panel_Forward_1404C85B0 status=cleaned name=Panel_Forward subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Panel_Forward_1404C85B0(Panel* self, void* a, void* b)
{
    if (auto target = self->methods->Target(self))
        target->methods->Dispatch(target, a, b);
}

// @decomp va=0x140490020 symbol=Vector_Append_140490020 status=cleaned name=Vector_Append subsys=vgui_and_input
extern "C" DECOMP_NOINLINE int Vector_Append_140490020(Vector* list)
{
    int index = list->size;
    s64 needed = index + 1 - list->capacity;
    if (needed > 0)
        UtlMem4_Grow(list, needed);
    ++list->size;
    return index;
}


