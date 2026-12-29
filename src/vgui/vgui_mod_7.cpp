// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <emmintrin.h>
#include <intrin.h>
#include <string.h>
#include "tier1/utl_buffer_purge.h"
#include <cstring>
#include <float.h>

// --- Merged from zqui_panel.cpp ---
namespace src_m0 {
// VGui: panel sibling navigation, width/height setters, and EditablePanel traversal.

namespace
{
struct FocusGroup
{
    struct Methods
    {
        void* slots[6];
        bool (*Next)(FocusGroup*, void*);
        bool (*Previous)(FocusGroup*, void*);
    }* methods;
};

struct Panel
{
    struct Methods
    {
        void* (*Handle)(Panel*);
        void* slots0[31];
        const char* (*Module)(Panel*);
        void* slots1[14];
        void* (*Parent)(Panel*);
        void* slots2[135];
        void (*Next)(Panel*);
        void (*Previous)(Panel*);
    }* methods;
    byte reserved[0x100];
    byte flags;
    byte pad[0x17f];
    FocusGroup group;
};

struct PanelManager
{
    struct Methods
    {
        void* slots0[11];
        void (*SetSize)(PanelManager*, void*, int, int);
        void (*GetSize)(PanelManager*, void*, int&, int&);
        void* slots1[59];
        void* (*Next)(PanelManager*, void*, void*);
        void* (*Previous)(PanelManager*, void*, void*);
        void* slots2[4];
        Panel* (*Resolve)(PanelManager*, void*, const char*);
    }* methods;
};
extern "C" PanelManager* g_PanelManager_14D40B358;
}


// @decomp va=0x1404C8480 symbol=Panel_Next_1404C8480 status=cleaned name=Panel_Next subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void* Panel_Next_1404C8480(Panel* panel)
{
    auto parent = panel->methods->Parent(panel);
    if (parent)
    {
        auto manager = g_PanelManager_14D40B358;
        return manager->methods->Next(manager, panel->methods->Parent(panel), panel->methods->Handle(panel));
    }
    return parent;
}

// @decomp va=0x1404C8500 symbol=Panel_Previous_1404C8500 status=cleaned name=Panel_Previous subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void* Panel_Previous_1404C8500(Panel* panel)
{
    auto parent = panel->methods->Parent(panel);
    if (parent)
    {
        auto manager = g_PanelManager_14D40B358;
        return manager->methods->Previous(manager, panel->methods->Parent(panel), panel->methods->Handle(panel));
    }
    return parent;
}

// @decomp va=0x1404C8CD0 symbol=Panel_SetWide_1404C8CD0 status=cleaned name=Panel_SetWide subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Panel_SetWide_1404C8CD0(Panel* panel, int value)
{
    int wide, tall;
    auto manager = g_PanelManager_14D40B358;
    manager->methods->GetSize(manager, panel->methods->Handle(panel), wide, tall);
    const int original = tall;
    manager->methods->SetSize(manager, panel->methods->Handle(panel), value, original);
}

// @decomp va=0x1404C8D80 symbol=Panel_SetTall_1404C8D80 status=cleaned name=Panel_SetTall subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Panel_SetTall_1404C8D80(Panel* panel, int value)
{
    int wide, tall;
    auto manager = g_PanelManager_14D40B358;
    manager->methods->GetSize(manager, panel->methods->Handle(panel), wide, tall);
    const int original = wide;
    manager->methods->SetSize(manager, panel->methods->Handle(panel), original, value);
}

// @decomp va=0x14049F770 symbol=EditablePanel_Previous_14049F770 status=cleaned name=EditablePanel_Previous subsys=vgui_and_input
extern "C" DECOMP_NOINLINE bool EditablePanel_Previous_14049F770(Panel* panel, void* handle)
{
    bool result = panel->group.methods->Previous(&panel->group, handle);
    if (!result && (panel->flags & 8) && handle)
    {
        auto manager = g_PanelManager_14D40B358;
        auto child = manager->methods->Resolve(manager, handle, panel->methods->Module(panel));
        child->methods->Previous(child);
    }
    return result;
}

// @decomp va=0x14049F810 symbol=EditablePanel_Next_14049F810 status=cleaned name=EditablePanel_Next subsys=vgui_and_input
extern "C" DECOMP_NOINLINE bool EditablePanel_Next_14049F810(Panel* panel, void* handle)
{
    bool result = panel->group.methods->Next(&panel->group, handle);
    if (!result && (panel->flags & 8) && handle)
    {
        auto manager = g_PanelManager_14D40B358;
        auto child = manager->methods->Resolve(manager, handle, panel->methods->Module(panel));
        child->methods->Next(child);
    }
    return result;
}
} // namespace src_m0

// --- Merged from zqui_panel_access.cpp ---
namespace src_m1 {
// VGui: panel string, notification, setting, caption grip, parent, and menu bar helpers.

namespace
{
struct Panel
{
    struct Methods
    {
        void* (*Handle)(Panel*);
        void* slot1;
        void (*Notify)(Panel*, void*);
        void* slots0[96];
        void (*Apply)(Panel*, void*);
        void* slots1[197];
        void (*Release)(Panel*);
    }* methods;
};

struct System
{
    struct Methods
    {
        void* slots0[6];
        int (*Time)(System*);
        void* slots1[9];
        void* (*Lookup)(System*, void*, int);
    }* methods;
};
extern "C" System* g_System_14D40B370;

struct PanelManager
{
    struct Methods
    {
        void* slots0[12];
        void (*GetSize)(PanelManager*, void*, int&, int&);
        void* slots1[29];
        bool (*HasParent)(PanelManager*, void*, void*);
    }* methods;
};
extern "C" PanelManager* g_PanelManager_14D40B358;

struct StringBuffer
{
    char* data;
    volatile s64 capacity;
    s64 growSize;
    s64 length;
};
extern "C" void UtlMem1_Grow(StringBuffer*, s64);

struct Tooltip
{
    byte pad[0x30];
    int deadline, delay;
    byte flags;
};
struct CaptionGrip
{
    byte pad0[0x40];
    Tooltip* tooltip;
    byte pad1[0x230];
    Panel* parent;
    byte pad2[8];
    bool dragging;
};
struct MenuBar : Panel
{
    byte pad[0x298];
    int width;
};
struct Editable : Panel
{
    byte pad[0x2b8];
    void* key;
    int index;
};
}

// @decomp va=0x1404c3750 symbol=Panel_GetString_1404C3750 status=cleaned name=Panel_GetString subsys=vgui_and_input
extern "C" DECOMP_NOINLINE char* Panel_GetString_1404C3750(byte* panel)
{
    auto text = reinterpret_cast<StringBuffer*>(panel + 0x70);
    if (!text->length)
    {
        static_cast<volatile s64&>(text->length) = 1;
        const s64 capacity = text->capacity;
        if (capacity < 1)
        {
            UtlMem1_Grow(text, 1 - capacity);
            const s64 size = text->capacity;
            if (size < 1)
                text->length = size;
        }
        text->data[0] = 0;
    }
    return text->data;
}

// @decomp va=0x1404cc640 symbol=Panel_NotifyPair_1404CC640 status=cleaned name=Panel_NotifyPair subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Panel_NotifyPair_1404CC640(byte* self, void* event)
{
    auto current = reinterpret_cast<Panel**>(self + 0x150);
    for (size_t i = 0; i < 2; ++i, ++current)
        if (*current)
            (*current)->methods->Notify(*current, event);
}

// @decomp va=0x14049f320 symbol=Panel_ApplySetting_14049F320 status=cleaned name=Panel_ApplySetting subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Panel_ApplySetting_14049F320(Editable* panel)
{
    if (panel->key)
    {
        auto system = g_System_14D40B370;
        if (auto value = system->methods->Lookup(system, panel->key, panel->index))
            panel->methods->Apply(panel, value);
    }
}

// @decomp va=0x1404a2920 symbol=CaptionGrip_Release_1404A2920 status=cleaned name=CaptionGrip_Release subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void CaptionGrip_Release_1404A2920(CaptionGrip* grip)
{
    if (grip->tooltip)
    {
        auto system = g_System_14D40B370;
        auto tip = grip->tooltip;
        tip->flags |= 4;
        tip->deadline = system->methods->Time(system) + tip->delay;
    }
    grip->dragging = false;
    grip->parent->methods->Release(grip->parent);
}

// @decomp va=0x1404c4cd0 symbol=Panel_HasParent_1404C4CD0 status=cleaned name=Panel_HasParent subsys=vgui_and_input
extern "C" DECOMP_NOINLINE bool Panel_HasParent_1404C4CD0(Panel* panel, void* parent)
{
    if (!parent)
        return false;
    auto manager = g_PanelManager_14D40B358;
    return manager->methods->HasParent(manager, panel->methods->Handle(panel), parent);
}

// @decomp va=0x1404bb310 symbol=MenuBar_GetContentSize_1404BB310 status=cleaned name=MenuBar_GetContentSize subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void MenuBar_GetContentSize_1404BB310(MenuBar* bar, int& __restrict width, int& height)
{
    int w, h;
    width = bar->width + 2;
    auto manager = g_PanelManager_14D40B358;
    manager->methods->GetSize(manager, bar->methods->Handle(bar), w, h);
    height = h;
}
} // namespace src_m1

// --- Merged from zqui_panel_cursor.cpp ---
namespace src_m2 {
// VGUI: updates the active mouse cursor shape for vgui::Panel.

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
} // namespace src_m2

// --- Merged from zqui_panel_cursor_moved.cpp ---
namespace src_m3 {
// VGUI: dispatches internal cursor-moved events for vgui::Panel.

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
} // namespace src_m3

// --- Merged from zqui_panel_helpers.cpp ---
namespace src_m4 {
// VGui: compact panel pair, lookup, child count, scroll, forward, and vector helpers.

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
} // namespace src_m4

// --- Merged from zqui_panel_hit.cpp ---
namespace src_m5 {
// VGUI: performs recursive hit-testing across child panels and popups.

namespace
{
struct Panel
{
    struct Methods
    {
        void* (*Handle)(Panel*);
        void* slots[38];
        bool (*Visible)(Panel*);
        void* slots2[104];
        bool (*MouseEnabled)(Panel*);
    }* methods;
    byte pad[0x90];
    unsigned flags;
};
struct Children
{
    void** items;
    byte pad[16];
    int count;
};
struct Panels
{
    struct Methods
    {
        void* slots[35];
        Children* (*List)(Panels*, void*);
        void* slots2[7];
        bool (*Popup)(Panels*, void*);
        void* slots3[22];
        void* (*Traverse)(Panels*, void*, int, int, bool);
    }* methods;
};
extern "C" Panels* g_Panels_14D40B358;
extern "C" bool Contains_1404C7F00(Panel*, int, int);
static FORCEINLINE Children* List(Panel* self)
{
    auto panels = g_Panels_14D40B358;
    auto methods = panels->methods;
    return methods->List(panels, self->methods->Handle(self));
}
static FORCEINLINE void* Hit(Children* children, int last, int x, int y, bool popup, bool traversePopups)
{
    for (int i = last; i >= 0; --i)
    {
        auto child = children->items[i];
        bool isPopup = g_Panels_14D40B358->methods->Popup(g_Panels_14D40B358, child);
        if (popup ? isPopup : !isPopup)
        {
            if (auto hit = g_Panels_14D40B358->methods->Traverse(g_Panels_14D40B358, child, x, y, traversePopups))
                return hit;
        }
    }
    return nullptr;
}
}

// @decomp va=0x1404c7fd0 symbol=Panel_IsWithinTraverse_1404C7FD0 status=cleaned name=vgui::Panel::IsWithinTraverse subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void* Panel_IsWithinTraverse_1404C7FD0(Panel* self, int x, int y, bool popups)
{
    if (!self->methods->Visible(self) || !self->methods->MouseEnabled(self))
        return nullptr;
    if (popups)
    {
        auto children = List(self);
        int last = children->count - 1;
        if (auto hit = Hit(children, last, x, y, true, true))
            return hit;
        if (auto hit = Hit(children, last, x, y, false, true))
            return hit;
        if (!((byte)(self->flags >> 15) & 1) && Contains_1404C7F00(self, x, y))
            return self->methods->Handle(self);
    }
    else if (Contains_1404C7F00(self, x, y))
    {
        auto children = List(self);
        if (auto hit = Hit(children, children->count - 1, x, y, false, false))
            return hit;
        if (!((byte)(self->flags >> 15) & 1))
            return self->methods->Handle(self);
    }
    return nullptr;
}
} // namespace src_m5

// --- Merged from zqui_panel_keycode.cpp ---
namespace src_m6 {
// VGUI: posts a KeyCodeTyped message for internal key input on vgui::Panel.

namespace
{
struct Panel
{
    struct Methods
    {
        void* (*Handle)(Panel*);
        void* slots[82];
        bool (*BuildMode)(Panel*);
        void* slots2[38];
        bool (*Binding)(Panel*, int, int);
        void* slots3[6];
        void (*OnKeyCodeTyped)(Panel*, int);
        void* slots4[15];
        bool (*KeyboardEnabled)(Panel*);
    }* methods;
    byte pad[0xe0];
    unsigned group;
};
struct Group
{
    struct Methods
    {
        void* slots[21];
        void (*OnKeyCodeTyped)(Group*, int, Panel*);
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
        void* slots[18];
        bool (*Down)(Input*, int);
        void* slots2[42];
        void (*Unhandled)(Input*, int);
    }* methods;
};
extern "C" Input* g_Input_14D40B3B8;
struct KeySystem
{
    struct Methods
    {
        void* slot;
        void* (*Allocate)(KeySystem*, size_t);
    }* methods;
};
static bool g_Dispatch_14D410871;
extern "C" KeySystem g_KeySystem_141F105C0;
struct KeyValues
{
    byte reserved[0x50];
    FORCEINLINE static void* operator new(size_t size)
    {
        return g_KeySystem_141F105C0.methods->Allocate(&g_KeySystem_141F105C0, size);
    }
    KeyValues(const char*, const char*, int); // 0x140472fb0
};
extern "C" void PostPanelMessage_1404C4FB0(Panel*, void*);
extern "C" bool CheckPanel_1404C5740(void*);
static FORCEINLINE bool Down(int key)
{
    return g_Input_14D40B3B8->methods->Down(g_Input_14D40B3B8, key);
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

// @decomp va=0x1404c6350 symbol=Panel_KeyCodeTyped_1404C6350 status=cleaned name=vgui::Panel::InternalKeyCodeTyped subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Panel_KeyCodeTyped_1404C6350(Panel* self, int code)
{
    if (!CheckPanel_1404C5740(self->methods->Handle(self)))
    {
        g_Input_14D40B3B8->methods->Unhandled(g_Input_14D40B3B8, code);
        return;
    }
    if (self->methods->KeyboardEnabled(self))
    {
        bool shift = Down(79) || Down(80);
        bool control = Down(83) || Down(84);
        bool alt = Down(81) || Down(82);
        int modifiers = 0;
        if (shift) modifiers |= 1;
        if (control) modifiers |= 2;
        if (alt) modifiers |= 4;
        if (self->methods->BuildMode(self))
        {
            auto group = Resolve(self->group);
            group->methods->OnKeyCodeTyped(group, code, self);
            return;
        }
        if (!g_Dispatch_14D410871 && self->methods->Binding(self, code, modifiers))
            return;
        bool previous = g_Dispatch_14D410871;
        g_Dispatch_14D410871 = true;
        self->methods->OnKeyCodeTyped(self, code);
        g_Dispatch_14D410871 = previous;
    }
    else
    {
        auto root = g_Surface_14D40B3B0->methods->Root(g_Surface_14D40B3B0);
        if (self->methods->Handle(self) == root)
            g_Input_14D40B3B8->methods->Unhandled(g_Input_14D40B3B8, code);
        auto message = new KeyValues("KeyCodeTyped", "code", code);
        PostPanelMessage_1404C4FB0(self, message);
    }
}
} // namespace src_m6

// --- Merged from zqui_panel_nav.cpp ---
namespace src_m7 {
// VGui: resolves panel navigation targets.

namespace
{
struct Panel;
struct Handle
{
    s64 id;
    Panel* Get() const;
};
struct Navigation
{
    const char* text;
    s64 capacity, grow, size;
    Handle target;

    FORCEINLINE const char* Name() const
    {
        const char* name = "";
        if (size)
            name = text;
        return name;
    }
};
struct Panel
{
    struct Methods
    {
        void* slots[39];
        bool (*IsVisible)(Panel*);
        void* reserved[6];
        Panel* (*Parent)(Panel*);
        void* extra[16];
        bool (*IsEnabled)(Panel*);
    }* methods;
    byte pad[0x158];
    Navigation links[6];
};
struct Gui
{
    struct Methods
    {
        void* slots[19];
        void* (*Resolve)(Gui*, s64);
    }* methods;
};
struct Panels
{
    struct Methods
    {
        void* slots[78];
        Panel* (*GetPanel)(Panels*, void*, const char*);
    }* methods;
};
extern "C" Gui* g_VGui_14D40B3C0;
extern "C" Panels* g_Panels_14D40B358;
extern "C" char g_ModuleName_167F4FAF0[];
extern "C" Panel* Panel_FindChildByName_1404C4D30(Panel*, const char*, bool);
extern "C" void SetPanel_1404CDEF0(Handle*, Panel*);

FORCEINLINE Panel* Handle::Get() const
{
    void* raw = id == -1 ? nullptr : g_VGui_14D40B3C0->methods->Resolve(g_VGui_14D40B3C0, id);
    return !raw ? nullptr : g_Panels_14D40B358->methods->GetPanel(g_Panels_14D40B358, raw, g_ModuleName_167F4FAF0);
}

static FORCEINLINE bool Visible(Handle& h)
{
    Panel* p = h.Get();
    return p->methods->IsVisible(p);
}

static FORCEINLINE bool Enabled(Handle& h)
{
    Panel* p = h.Get();
    const Panel::Methods* methods = reinterpret_cast<Panel*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128((uintptr_t)p)))->methods;
    return methods->IsEnabled(p);
}


template<int N>
static FORCEINLINE Panel* Resolve(Panel* self, Handle& handle)
{
    Navigation& link = self->links[N];
    if (!handle.Get() && link.size && link.size - 1 > 0)
    {
        Panel* parent = self->methods->Parent(self);
        Panel* found = Panel_FindChildByName_1404C4D30(parent, link.Name(), true);
        if (!found)
        {
            parent = parent->methods->Parent(parent);
            found = Panel_FindChildByName_1404C4D30(parent, link.Name(), true);
        }
        if (found)
            SetPanel_1404CDEF0(&handle, found);
    }
    return handle.Get();
}
}

// @decomp va=0x1404d3bf0 symbol=GetNavTarget_1404D3BF0 status=cleaned name=GetNavTarget_4D3BF0 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE Panel* GetNavTarget_1404D3BF0(Panel* self, int depth)
{
    Handle& handle = self->links[2].target;
    Panel* next = Resolve<2>(self, handle);
    if (handle.Get() && (!Visible(handle) || !Enabled(handle)) && depth < 100)
        next = GetNavTarget_1404D3BF0(next, depth + 1);
    return next;
}

// @decomp va=0x1404d3e40 symbol=GetNavTarget_1404D3E40 status=cleaned name=GetNavTarget_4D3E40 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE Panel* GetNavTarget_1404D3E40(Panel* self, int depth)
{
    Handle& handle = self->links[3].target;
    Panel* next = Resolve<3>(self, handle);
    if (handle.Get() && (!Visible(handle) || !Enabled(handle)) && depth < 100)
        next = GetNavTarget_1404D3E40(next, depth + 1);
    return next;
}
} // namespace src_m7

// --- Merged from zqui_panel_paint_bg.cpp ---
namespace src_m8 {
// VGUI: paints the background rectangle for vgui::Panel.

namespace
{
struct Color { byte r, g, b, a; };
struct Panel
{
    struct Methods
    {
        void* (*Handle)(Panel*);
        void* slots[38];
        bool (*Visible)(Panel*);
        void* slots2[106];
        void (*Rounded)(Panel*, int, int, int, int, Color, float);
        void (*RoundedBox)(Panel*, int, int, int, int, Color, float, bool, bool);
        void* slots3[2];
        void (*Corners)(Panel*, int, int, int, int, Color, float);
        void* slots4[28];
        void (*PaintAround)(Panel*, Color, int, int, int, int, Panel*);
        int (*Mode)(Panel*);
        void (*Inset)(Panel*, int&, int&);
    }* methods;
    byte pad[0x48];
    s64 skip;
    byte pad2[0x8c];
    Color background;
    byte pad3[0x124];
    int mode;
};
struct Surface
{
    struct Methods
    {
        void* slots[13];
        void (*SetColor)(Surface*, Color);
        void* slots2[2];
        void (*Fill)(Surface*, int, int, int, int);
    }* methods;
};
extern "C" Surface* g_Surface_14D40B3B0;
extern "C" Panel* ResolveHandle_1404CDEA0(s64*);
struct Panels
{
    struct Methods
    {
        void* slots[12];
        void (*Size)(Panels*, void*, int&, int&);
        void* other[65];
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
extern "C" char g_Module_167F4FAF0[];
static FORCEINLINE Panel* Resolve(s64 sibling)
{
    if (sibling != -1)
    {
        auto handle = g_VGui_14D40B3C0->methods->FromHandle(g_VGui_14D40B3C0, sibling);
        if (handle)
            return g_Panels_14D40B358->methods->Resolve(g_Panels_14D40B358, handle, g_Module_167F4FAF0);
    }
    return nullptr;
}
}

// @decomp va=0x1404c4590 symbol=Panel_PaintBackground_1404C4590 status=cleaned name=vgui::Panel::PaintBackground subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Panel_PaintBackground_1404C4590(Panel* self)
{
    int width, height;
    auto panels = g_Panels_14D40B358;
    auto table = panels->methods;
    table->Size(panels, self->methods->Handle(self), width, height);
    if (Resolve(self->skip))
    {
        auto child = Resolve(self->skip);
        if (child->methods->Visible(child))
        {
            if (self->methods->Mode(self) == 2)
            {
                int x, y;
                self->methods->Inset(self, x, y);
                self->methods->Corners(self, 0, 0, width, height, self->background, 1.f);
                width -= 2 * x;
                height -= 2 * y;
                Color color = self->background;
                auto methods = self->methods;
                methods->PaintAround(self, color, x, y, width, height, ResolveHandle_1404CDEA0(&self->skip));
            }
            else
            {
                Color color = self->background;
                auto methods = self->methods;
                methods->PaintAround(self, color, 0, 0, width, height, ResolveHandle_1404CDEA0(&self->skip));
            }
            return;
        }
    }
    Color bg = self->background;
    switch (self->mode)
    {
    case 1:
        self->methods->Rounded(self, 0, 0, width, height, bg, 1.f);
        break;
    case 2:
        self->methods->RoundedBox(self, 0, 0, width, height, bg, 1.f, false, true);
        break;
    default:
        g_Surface_14D40B3B0->methods->SetColor(g_Surface_14D40B3B0, bg);
        g_Surface_14D40B3B0->methods->Fill(g_Surface_14D40B3B0, 0, 0, width, height);
        break;
    }
}
} // namespace src_m8

// --- Merged from zqui_panel_pin.cpp ---
namespace src_m9 {
// VGUI: updates sibling pin constraints for vgui::Panel.

namespace
{
struct Panel
{
    struct Methods
    {
        void* (*Handle)(Panel*);
    }* methods;
    byte pad[0x108];
    const char* siblingName;
    byte siblingCorner, corner;
    byte pad2[6];
    s64 sibling;
};
struct Panels
{
    struct Methods
    {
        void* slots[78];
        Panel* (*Resolve)(Panels*, void*, const char*);
        void* slots2[6];
        void (*Pin)(Panels*, void*, void*, byte, byte);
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
extern "C" char g_Module_167F4FAF0[];
extern "C" Panel* FindSibling_1404C4E20(Panel*, const char*);
extern "C" void AssignHandle_1404CDEF0(s64*, Panel*);

static FORCEINLINE Panel* Resolve(s64 sibling)
{
    if (sibling != -1)
    {
        auto handle = g_VGui_14D40B3C0->methods->FromHandle(g_VGui_14D40B3C0, sibling);
        if (handle)
            return g_Panels_14D40B358->methods->Resolve(g_Panels_14D40B358, handle, g_Module_167F4FAF0);
    }
    return nullptr;
}
}

// @decomp va=0x1404c9710 symbol=Panel_UpdateSibling_1404C9710 status=cleaned name=vgui::Panel::UpdateSiblingPin subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Panel_UpdateSibling_1404C9710(Panel* self)
{
    if (!self->siblingName)
    {
        auto panels = g_Panels_14D40B358;
        auto methods = panels->methods;
        methods->Pin(panels, self->methods->Handle(self), nullptr, 0, 0);
        return;
    }

    if (!Resolve(self->sibling))
        AssignHandle_1404CDEF0(&self->sibling, FindSibling_1404C4E20(self, self->siblingName));
    if (Resolve(self->sibling))
    {
        auto sibling = Resolve(self->sibling);
        auto panels = g_Panels_14D40B358;
        auto methods = panels->methods;
        auto target = sibling->methods->Handle(sibling);
        methods->Pin(panels, self->methods->Handle(self), target, self->corner, self->siblingCorner);
        return;
    }

    auto panels = g_Panels_14D40B358;
    auto methods = panels->methods;
    methods->Pin(panels, self->methods->Handle(self), nullptr, 0, 0);
}
} // namespace src_m9

// --- Merged from zqui_panel_update.cpp ---
namespace src_m10 {
// VGui: pair disable, tooltip reset, build-mode text copy, and property setter.

extern "C" size_t strlen(const char*);
namespace
{
struct Panel
{
    struct Methods
    {
        void* slot0;
        void (*Update)(Panel*, int);
        void* slots[70];
        void (*Invalidate)(Panel*, bool, bool);
    }* methods;
    byte pad[0x364];
    int property;
};

struct System
{
    struct Methods
    {
        void* slots0[6];
        int (*Time)(System*);
        void* slots1[2];
        void (*Clipboard)(System*, const char*, size_t);
    }* methods;
};
extern "C" System* g_System_14D40B370;

struct Tooltip
{
    byte pad[0x30];
    int deadline, delay;
    byte flags;
};
}

// @decomp va=0x1404c94c0 symbol=Panel_DisablePair_1404C94C0 status=cleaned name=Panel_DisablePair subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Panel_DisablePair_1404C94C0(byte* self)
{
    auto current = reinterpret_cast<Panel**>(self + 0x150);
    for (size_t i = 0; i < 2; ++i, ++current)
        if (*current)
            (*current)->methods->Update(*current, 0);
}

// @decomp va=0x1404c8650 symbol=Panel_ResetTooltip_1404C8650 status=cleaned name=Panel_ResetTooltip subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Panel_ResetTooltip_1404C8650(byte* self)
{
    if (auto tip = *reinterpret_cast<Tooltip**>(self + 0x40))
    {
        auto system = g_System_14D40B370;
        tip->flags |= 4;
        tip->deadline = system->methods->Time(system) + tip->delay;
    }
}

// @decomp va=0x140495990 symbol=BuildMode_CopyText_140495990 status=cleaned name=BuildMode_CopyText subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void BuildMode_CopyText_140495990(void*, const char* text)
{
    auto system = g_System_14D40B370;
    system->methods->Clipboard(system, text, strlen(text));
}

// @decomp va=0x1404989a0 symbol=Panel_SetProperty_1404989A0 status=cleaned name=Panel_SetProperty subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Panel_SetProperty_1404989A0(Panel* self, int property)
{
    if (self->property != property)
    {
        static_cast<volatile int&>(self->property) = property;
        static_cast<volatile Panel*>(self)->methods->Invalidate(self, false, false);
    }
}
} // namespace src_m10

// --- Merged from zqui_pool.cpp ---
namespace src_m11 {
// VGUI fixed memory allocation.


struct IMemAlloc_VGui
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;
    virtual void v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0;
    virtual void v4() = 0;
    virtual void Free(void* p) = 0;
};

extern "C" IMemAlloc_VGui* g_pMemAlloc;
extern "C" IMemAlloc_VGui* CreateGlobalMemAlloc();
extern "C" void OutOfMem_140464c60(const char* msg);

static FORCEINLINE IMemAlloc_VGui* GetMemAlloc_VGui()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc;
}

struct PoolBlob_VGui
{
    PoolBlob_VGui* m_pPrev;
    s64 m_NumBlocks;
};

struct MemPool48_VGui
{
    PoolBlob_VGui* m_pHead;
    s64 m_NumAllocated;
    s64 m_BlocksPerBlob;
};

// Allocates a new 48-byte-block memory slab rounded up to the pool growth step and appends it to the blob chain.
// @decomp va=0x140481920 symbol=MemPool48_AddBlob_481920 status=cleaned name=MemPool48::AddBlob subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void MemPool48_AddBlob_481920(MemPool48_VGui* self, s64 numBlocks)
{
    s64 b = self->m_BlocksPerBlob;
    if (!b)
        b = self->m_NumAllocated ? self->m_NumAllocated : 1;
    s64 step = b;
    if (b < numBlocks)
    {
        s64 a = numBlocks - 1;
        b += a;
        b = b - b % step;
    }
    self->m_NumAllocated += b;
    PoolBlob_VGui* pBlob = (PoolBlob_VGui*)GetMemAlloc_VGui()->Alloc(sizeof(PoolBlob_VGui) + (size_t)b * 48);
    if (!pBlob)
        OutOfMem_140464c60("CUtlFixedMemory overflow!\n");
    PoolBlob_VGui* head = self->m_pHead;
    pBlob->m_pPrev = nullptr;
    pBlob->m_NumBlocks = b;
    if (!head)
    {
        self->m_pHead = pBlob;
        return;
    }
    PoolBlob_VGui* cur = head;
    PoolBlob_VGui* next = cur->m_pPrev;
    if (next)
    {
        do
        {
            cur = next;
            next = next->m_pPrev;
        } while (next);
    }
    cur->m_pPrev = pBlob;
}
} // namespace src_m11

// --- Merged from zqui_pool_node.cpp ---
namespace src_m12 {
// Source Engine vgui: NewTreeNode implementation.

namespace
{
using Index = unsigned short;
struct Node
{
    Index left, right, parent, tag;
    int value;
};
struct Iterator
{
    Index index;
    Iterator(Index i) : index(i) {}
};
struct Tree
{
    void* compare;
    Node* memory;
    long long capacity;
    long long growSize;
    Index root, count, firstFree;
    Iterator last;
    Node* elements;

    bool Valid(const Iterator& it) const { return it.index < (Index)capacity; }
    Iterator Next(const Iterator& it) const
    {
        Index next = it.index + 1;
        return Valid(next) ? Iterator(next) : Iterator(0xffff);
    }
    Iterator First() const { return Valid(0) ? Iterator(0) : Iterator(0xffff); }
};
struct Allocator
{
    virtual void Reserved0() = 0;
    virtual Node* Allocate(unsigned long long size) = 0;
    virtual void Reserved2() = 0;
    virtual Node* Reallocate(Node* memory, unsigned long long size) = 0;
};
}
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc();

static __forceinline void Grow(Tree& list)
{
    long long step = list.growSize;
    if (step < 0)
        return;
    long long requested = list.capacity + 1;
    long long capacity = list.capacity;
    if (step)
    {
        capacity = requested - 1;
        capacity -= capacity % step;
        unsigned __int64 result;
        _addcarry_u64(0, capacity, step, &result);
        capacity = result;
    }
    else
    {
        if (!capacity)
            capacity = 3;
        while (capacity < requested)
            capacity *= 2;
    }
    if ((Index)capacity < requested)
    {
        if (!(Index)capacity && requested <= 0xffff)
            --capacity;
        else
        {
            if ((Index)requested != requested)
                return;
            while ((Index)capacity < requested)
            {
                unsigned __int64 sum;
                _addcarry_u64(0, capacity, requested, &sum);
                capacity = (long long)sum / 2;
            }
        }
    }

    list.capacity = capacity;
    if (list.memory)
    {
        Allocator* allocator = g_Allocator_14D40B538;
        Node* memory = list.memory;
        long long size = list.capacity;
        if (!allocator)
        {
            allocator = CreateGlobalMemAlloc();
            size = list.capacity;
            memory = list.memory;
            g_Allocator_14D40B538 = allocator;
        }
        list.memory = allocator->Reallocate(memory, size * sizeof(Node));
    }
    else
    {
        unsigned long long size = list.capacity * sizeof(Node);
        Allocator* allocator = g_Allocator_14D40B538;
        if (!allocator)
            g_Allocator_14D40B538 = allocator = CreateGlobalMemAlloc();
        list.memory = allocator->Allocate(size);
    }
}

// @decomp va=0x140481de0 symbol=NewTreeNode_140481DE0 status=cleaned name=NewTreeNode subsys=vgui_and_input
extern "C" Index NewTreeNode_140481DE0(Tree* tree)
{
    Index index;
    if (tree->firstFree == 0xffff)
    {
        Iterator it = tree->Valid(tree->last) ? tree->Next(tree->last) : tree->First();
        if (!tree->Valid(it))
        {
            Grow(*tree);
            it = tree->Valid(tree->last) ? tree->Next(tree->last) : tree->First();
        }
        tree->last = it;
        index = tree->last.index;
    }
    else
    {
        index = tree->firstFree;
        tree->firstFree = tree->memory[tree->firstFree].right;
    }
    tree->elements = tree->memory;
    return index;
}
} // namespace src_m12

// --- Merged from zqui_popups.cpp ---
namespace src_m13 {
namespace
{
struct KeySystem
{
    struct Methods
    {
        void* slot;
        void* (*Allocate)(KeySystem*, size_t);
        void* slots[8];
        int (*InternName)(KeySystem*, int*, const char*, bool);
    }* methods;
};
extern "C" KeySystem g_KeySystem_141F105C0;

struct KeyValues
{
    u32 keyName;
    u32 reserved;
    void* narrowValue;
    void* wideValue;
    void* data;
    u64 reserved2;
    u32 type;
    u32 reserved3;
    KeyValues* child;
    KeyValues* sibling;
    KeyValues* chain;
    u64 reserved4;

    FORCEINLINE static void* operator new(size_t size)
    {
        return g_KeySystem_141F105C0.methods->Allocate(&g_KeySystem_141F105C0, size);
    }

    FORCEINLINE void Init(const char* name)
    {
        keyName &= 0xff000000u;
        reinterpret_cast<byte*>(&keyName)[3] = 0;
        type = 0;
        sibling = nullptr;
        child = nullptr;
        chain = nullptr;
        narrowValue = nullptr;
        wideValue = nullptr;
        data = nullptr;
        int foldedSymbol = -1;
        int symbol = g_KeySystem_141F105C0.methods->InternName(&g_KeySystem_141F105C0, &foldedSymbol, name, true);
        keyName = (keyName & 0xff000000u) | (foldedSymbol & 0xffffff);
        reinterpret_cast<byte*>(&keyName)[3] = static_cast<byte>(symbol);
        reinterpret_cast<u16*>(&type)[1] = static_cast<u16>(symbol >> 8);
    }
};


static FORCEINLINE KeyValues* CreateMove()
{
    KeyValues* message = static_cast<KeyValues*>(KeyValues::operator new(sizeof(KeyValues)));
    if (message)
        message->Init("Move");
    else
        message = reinterpret_cast<KeyValues*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128((u64)message)));
    return message;
}
struct Rect { int left, top, right, bottom; };
struct Window { void* handle; };
extern "C" int (*ShowWindow_141296C38)(void*, int);
extern "C" int (*GetWindowLongA_141296BB8)(void*, int);
extern "C" int (*SetWindowPos_141296C70)(void*, void*, int, int, int, int, unsigned);
extern "C" int (*GetWindowRect_141296C90)(void*, Rect*);
struct Panel
{
    struct Methods
    {
        void* start[2];
        Window* (*GetWindow)(Panel*);
        void* gap[9];
        void (*GetPos)(Panel*, int*, int*);
        void* gap2[5];
        void (*GetSize)(Panel*, int*, int*);
        void* gap3[19];
        bool (*Visible)(Panel*);
    }* methods;
};
struct Surface
{
    struct Methods
    {
        void* gap[9];
        Panel* (*Root)(Surface*);
        void* pad[94];
        int (*Count)(Surface*);
        Panel* (*Popup)(Surface*, int);
        void* slot;
        void (*Invalidate)(Surface*, Panel*);
    }* methods;
};
struct Manager
{
    struct Methods
    {
        void* gap[23];
        void (*Post)(Manager*, Panel*, KeyValues*, Panel*, float);
    }* methods;
};
extern "C" Manager manager_1641E5740;
}

// @decomp va=0x140517BB0 symbol=Surface_Popups_140517BB0 status=cleaned name=vgui::Surface::UpdatePopupWindows subsys=vgui_and_input
extern "C" void Surface_Popups_140517BB0(Surface* self)
{
    int i = _mm_cvtsi128_si32(_mm_cvtsi32_si128(0));
    if (self->methods->Count(self) <= 0)
        return;
    do
    {
        Panel* panel = self->methods->Popup(self, i);
        if (!panel->methods->GetWindow(panel))
            continue;
        Window* window = panel->methods->GetWindow(panel);
        if (panel == self->methods->Root(self))
        {
            ShowWindow_141296C38(window->handle, 0);
            continue;
        }
        if (!panel->methods->Visible(panel))
        {
            ShowWindow_141296C38(window->handle, 0);
            continue;
        }
        Rect rect;
        GetWindowRect_141296C90(window->handle, &rect);
        int left = rect.left, top = rect.top;
        int width = rect.right - left, height = rect.bottom - top;
        int x, y, w, h;
        panel->methods->GetPos(panel, &x, &y);
        panel->methods->GetSize(panel, &w, &h);
        if (x != left || y != top || w != width || h != height)
        {
            SetWindowPos_141296C70(window->handle, nullptr, x, y, w, h, 0x114);
            if (left > 0 || top > 0)
                manager_1641E5740.methods->Post(&manager_1641E5740, panel, CreateMove(), nullptr, 0.0f);
        }
        if (GetWindowLongA_141296BB8(window->handle, -16) & 0x10000000)
        {
            if (!panel->methods->Visible(panel))
                ShowWindow_141296C38(window->handle, 0);
        }
        else if (panel->methods->Visible(panel))
            ShowWindow_141296C38(window->handle, 8);
        if ((w != width || h != height) && panel->methods->Visible(panel))
            self->methods->Invalidate(self, panel);
    } while (++i < self->methods->Count(self));
}
} // namespace src_m13

// --- Merged from zqui_radio_focus.cpp ---
namespace src_m14 {
// VGUI: moves focus to the next or previous sibling vgui::RadioButton.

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
} // namespace src_m14

// --- Merged from zqui_radio_init.cpp ---
namespace src_m15 {
// VGUI: constructs a vgui::RadioButton control and registers its default handlers.

namespace
{
using ClassNameFn = const char* (*)();

struct Messages
{
    byte reserved[0x28];
    Messages* base;
    ClassNameFn className;
};
extern "C" void* GetMessages_1404D4770();
extern "C" Messages* FindMessages_1404D4190(void*, const char*);

struct Animations
{
    byte reserved[0x20];
    Animations* base;
    ClassNameFn className;
};
extern "C" void* GetAnimations_140489E10();
extern "C" Animations* FindAnimations_140489AF0(void*, const char*);

struct Variables
{
    byte reserved[0x28];
    Variables* base;
    byte pad[0x40];
    ClassNameFn className;
};
extern "C" void* GetVariables_1404D4800();
extern "C" Variables* FindVariables_1404D4540(void*, const char*);

struct PanelMethod
{
    void (*callback)();
    int adjustment;
    int vbptrOffset;
    int vbaseOffset;
};

struct PanelMessage
{
    const char* name;
    int id;
    PanelMethod method;
    int count;
    int type1;
    const char* key1;
    int type2;
    const char* key2;
    unsigned short index1;
    unsigned short index2;
    unsigned short index3;
    unsigned short index4;
    unsigned short flags;
    byte reservedLo, reservedHi;
};

extern "C" void AddMessage_1402227B0(void*, PanelMessage*);

static FORCEINLINE void Install(bool& installed, const char* panel, const char* event, void (*handler)(), const char* key = nullptr)
{
    if (installed)
        return;
    installed = true;
    PanelMethod raw = {handler, 0, 0, 0};
    auto* map = FindMessages_1404D4190(GetMessages_1404D4770(), panel);
    PanelMessage message;
    message.name = event;
    message.method = raw;
    message.count = key ? 1 : 0;
    message.type1 = key ? 2 : 0;
    message.key1 = key;
    message.type2 = 0;
    message.key2 = nullptr;
    message.index1 = message.index2 = 0;
    message.index3 = message.index4 = 0;
    message.flags = message.reservedLo = message.reservedHi = 0;
    AddMessage_1402227B0(map, &message);
}

struct Toggle;
struct Image;
struct Methods
{
    void* pad[5];
    void (*update)(Toggle*);
    void* pad1[0x42];
    void (*layout)(Toggle*, bool, bool);
    void* pad2[0xcd];
    void (*ensure)(Toggle*, int);
};
struct ImageSlot
{
    Image* image;
    short spacing;
    byte pad[6];
};
struct Toggle
{
    Methods* methods;
    byte pad[0x278];
    int alignment;
    int unused;
    Image* text;
    ImageSlot* images;
    byte pad1[0x2c];
    int textIndex;
    byte pad2[0x68];
    int activation;
    byte pad3[0x140];
    bool checkable;
    byte pad4[3];
    Image* mark;
    int tabPosition;
    unsigned checked[1];
    int group;
};
struct Memory
{
    virtual void unused() = 0;
    virtual void* alloc(size_t) = 0;
};
extern "C" Memory* g_Allocator_14D40B538;
extern "C" Memory* GetAllocator_140462930();
static FORCEINLINE Memory* Allocator()
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = GetAllocator_140462930();
    return g_Allocator_14D40B538;
}
extern "C" void ToggleButton_Init_140501920(Toggle*, void*, const char*, const char*);
struct Color
{
    byte r, g, b, a;
};
struct ImageMethods
{
    void* slots[26];
    void (*update)(Image*, unsigned);
};
struct Image
{
    ImageMethods* methods;
    int x, y, width, height;
    Color color;
    Toggle* owner;
    unsigned colors[5];
};
extern "C" ImageMethods g_ImageMethods_141379DE8;
extern "C" ImageMethods g_RadioImageMethods_141385A08;
extern "C" Methods g_Methods_141385B28;
extern "C" const char* ClassName_1404D8BC0();
static bool g_MessagesRegistered_1696CCA60;
static bool g_AnimationsRegistered_1696CCA79;
static bool g_VariablesRegistered_1696CCA68;
extern "C" void Checked_140496C00();
static bool g_Checked_1696CCA78;
}

// @decomp va=0x1404d8e50 symbol=RadioButton_Init_1404D8E50 status=cleaned name=RadioButton::RadioButton subsys=vgui_and_input
extern "C" DECOMP_NOINLINE Toggle* RadioButton_Init_1404D8E50(Toggle* self, void* parent, const char* name, const char* text)
{
    ToggleButton_Init_140501920(self, parent, name, text);
    self->methods = &g_Methods_141385B28;
    if (!g_MessagesRegistered_1696CCA60)
    {
        g_MessagesRegistered_1696CCA60 = true;
        auto entry = FindMessages_1404D4190(GetMessages_1404D4770(), "RadioButton");
        entry->className = ClassName_1404D8BC0;
        entry->base = FindMessages_1404D4190(GetMessages_1404D4770(), "ToggleButton");
    }

    if (!g_AnimationsRegistered_1696CCA79)
    {
        g_AnimationsRegistered_1696CCA79 = true;
        auto entry = FindAnimations_140489AF0(GetAnimations_140489E10(), "RadioButton");
        entry->className = ClassName_1404D8BC0;
        entry->base = FindAnimations_140489AF0(GetAnimations_140489E10(), "ToggleButton");
    }

    if (!g_VariablesRegistered_1696CCA68)
    {
        g_VariablesRegistered_1696CCA68 = true;
        auto entry = FindVariables_1404D4540(GetVariables_1404D4800(), "RadioButton");
        entry->className = ClassName_1404D8BC0;
        entry->base = FindVariables_1404D4540(GetVariables_1404D4800(), "ToggleButton");
    }

    Install(g_Checked_1696CCA78, "RadioButton", "RadioButtonChecked", Checked_140496C00, "tabposition");
    self->checked[0] = 0;
    self->alignment = 3;
    self->methods->update(self);
    Image* mark = (Image*)Allocator()->alloc(sizeof(Image));
    if (mark)
    {
        volatile Color white = {255, 255, 255, 255};
        unsigned packed = *reinterpret_cast<const volatile unsigned*>(&white);
        mark->methods = &g_ImageMethods_141379DE8;
        *reinterpret_cast<__unaligned unsigned long long*>(&mark->height) = 0;
        mark->x = 0;
        mark->y = 0;
        mark->width = 0;
        *reinterpret_cast<volatile unsigned*>(&mark->color) = packed;
        static_cast<volatile Image*>(mark)->methods->update(mark, packed);
        mark->methods = &g_RadioImageMethods_141385A08;
        mark->colors[0] = 0;
        mark->colors[1] = 0;
        mark->colors[2] = 0;
        mark->colors[3] = 0;
        mark->owner = self;
        mark->colors[4] = 0;
        mark->width = 20;
        mark->height = 13;
    }
    else
        mark = nullptr;

    self->mark = mark;
    self->tabPosition = 0;
    self->group = 0;
    if (self->textIndex != 1)
    {
        self->methods->ensure(self, 1);
        if (self->textIndex >= 0)
            self->images[self->textIndex].image = nullptr;
        self->images[1].image = self->text;
        mark = self->mark;
        self->textIndex = 1;
    }
    self->methods->ensure(self, 0);
    if (self->images[0].image != mark || self->images[0].spacing != 0)
    {
        self->images[0].image = mark;
        self->images[0].spacing = 0;
        self->methods->layout(self, false, false);
    }
    self->activation = 1;
    return self;
}
} // namespace src_m15

// --- Merged from zqui_radio_select.cpp ---
namespace src_m16 {
// VGUI: updates selection state and broadcasts RadioButtonChecked for vgui::RadioButton.

namespace
{
struct KeySystem
{
    struct Methods
    {
        void* slot;
        void* (*Allocate)(KeySystem*, size_t);
        void* slots[8];
        int (*InternName)(KeySystem*, int*, const char*, bool);
    }* methods;
};
extern "C" KeySystem g_KeySystem_141F105C0;

struct KeyValues
{
    u32 keyName;
    u32 reserved;
    void* narrowValue;
    void* wideValue;
    void* data;
    u64 reserved2;
    u32 type;
    u32 reserved3;
    KeyValues* child;
    KeyValues* sibling;
    KeyValues* chain;
    u64 reserved4;

    FORCEINLINE static void* operator new(size_t size)
    {
        return g_KeySystem_141F105C0.methods->Allocate(&g_KeySystem_141F105C0, size);
    }

    FORCEINLINE KeyValues(const char* name)
    {
        keyName &= 0xff000000u;
        reinterpret_cast<byte*>(&keyName)[3] = 0;
        type = 0;
        sibling = nullptr;
        child = nullptr;
        chain = nullptr;
        narrowValue = nullptr;
        wideValue = nullptr;
        data = nullptr;
        int foldedSymbol = -1;
        int symbol = g_KeySystem_141F105C0.methods->InternName(&g_KeySystem_141F105C0, &foldedSymbol, name, true);
        keyName = (keyName & 0xff000000u) | (foldedSymbol & 0xffffff);
        reinterpret_cast<byte*>(&keyName)[3] = static_cast<byte>(symbol);
        reinterpret_cast<u16*>(&type)[1] = static_cast<u16>(symbol >> 8);
    }
};

struct VGui
{
    struct Methods
    {
        void* slots0[18];
        s64 (*MakeHandle)(VGui*, void*);
        void* slots1[4];
        void (*PostMessage)(VGui*, void*, KeyValues*, void*, float);
    }* methods;
};
extern "C" VGui* g_VGui_14D40B3C0;
extern "C" KeyValues* FindKey_1404744E0(KeyValues*, const char*, bool);


struct Button
{
    struct Methods
    {
        void* (*Handle)(Button*);
        void* slots1[4];
        void (*Repaint)(Button*);
        void* slots2[9];
        void (*SetDefault)(Button*, bool);
        void* slots3[6];
        int (*GetTabPosition)(Button*);
        void* slots4[24];
        void* (*Parent)(Button*);
        void* slots5[8];
        void (*PostAction)(Button*, KeyValues*);
        void* slots6[6];
        bool (*IsEnabled)(Button*);
        void* slots7[8];
        void (*InvalidateLayout)(Button*, bool, bool);
        void (*SetTabPosition)(Button*, int);
    }* methods;
    byte pad[0x478];
    int tabPosition;
};
struct PanelSystem
{
    struct Methods
    {
        void* slots[33];
        int (*ChildCount)(PanelSystem*, void*);
        void* (*Child)(PanelSystem*, void*, int);
    }* methods;
};
extern "C" PanelSystem* g_Panels_14D40B358;
extern "C" KeyValues* CopyAction_140475760(KeyValues*);
extern "C" void Button_SetSelected_140497B30(Button*, bool);
}

// @decomp va=0x1404d9330 symbol=RadioButton_SetSelected_1404D9330 status=cleaned name=vgui::RadioButton::SetSelected subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RadioButton_SetSelected_1404D9330(Button* self, bool selected)
{
    if (selected == true)
    {
        if (!self->methods->IsEnabled(self))
            return;
        self->methods->SetTabPosition(self, self->tabPosition);
        auto message = new KeyValues("RadioButtonChecked");
        if (auto value = FindKey_1404744E0(message, "panel", true))
        {
            value->data = self;
            reinterpret_cast<byte*>(&value->type)[0] = 4;
        }
        int position = self->tabPosition;
        if (auto value = FindKey_1404744E0(message, "tabposition", true))
        {
            *reinterpret_cast<int*>(&value->data) = position;
            reinterpret_cast<byte*>(&value->type)[0] = 2;
        }
        if (auto parent = self->methods->Parent(self))
        {
            for (int i = 0; i < g_Panels_14D40B358->methods->ChildCount(g_Panels_14D40B358, parent); ++i)
            {
                auto child = g_Panels_14D40B358->methods->Child(g_Panels_14D40B358, parent, i);
                if (child != self->methods->Handle(self))
                {
                    auto vgui = g_VGui_14D40B3C0;
                    auto methods = vgui->methods;
                    auto sender = self->methods->Handle(self);
                    methods->PostMessage(vgui, child, CopyAction_140475760(message), sender, 0.f);
                }
            }
        }
        self->methods->SetDefault(self, false);
        self->methods->PostAction(self, message);
    }
    else
    {
        if (self->methods->GetTabPosition(self))
            self->tabPosition = self->methods->GetTabPosition(self);
        self->methods->SetTabPosition(self, 0);
    }
    self->methods->InvalidateLayout(self, false, false);
    self->methods->Repaint(self);
    Button_SetSelected_140497B30(self, selected);
}
} // namespace src_m16

// --- Merged from zqui_range_select.cpp ---
namespace src_m17 {
namespace {
struct Row {
    struct Methods {
        void* a[5];
        void (*Repaint)(Row*);
        void* b[9];
        void (*State)(Row*, bool);
        void* c[56];
        void (*Invalidate)(Row*, bool, bool);
    }* methods;
    byte pad[0x340];
    byte selected;
};
struct Entry {
    Row* row;
    int prev, next;
};
struct Vector;
extern "C" void Grow_1401E9C50(Vector*, s64);
struct Vector {
    int* data;
    s64 capacity, grow;
    int count;
    FORCEINLINE void Append(const int& id)
    {
        int index = count;
        s64 extra = (index + 1) - capacity;
        if (extra > 0)
            Grow_1401E9C50(this, extra);
        ++count;
        data[index] = id;
    }
    FORCEINLINE int Find(int id)
    {
        int size = count;
        for (int i = 0; i < size; ++i)
            if (data[i] == id)
                return i;
        return -1;
    }
};
struct List {
    struct Methods {
        void* slots[255];
        void (*Clear)(List*);
    }* methods;
    byte pad[0x280];
    Entry* rows;
    unsigned limit;
    byte reserved[12];
    int first;
    byte gap[16];
    int last;
    byte spare[8];
    Vector visible;
    byte space[0x18];
    Vector selection;
    int current, anchor;
    FORCEINLINE bool Valid(int id)
    {
        return unsigned(id) < limit && id <= last && (rows[id].prev != id || rows[id].next == id);
    }
};
struct Input {
    struct Methods {
        void* slots[18];
        bool (*Down)(Input*, int);
    }* methods;
};
extern "C" Input* input_14D40B3B8;
extern "C" void Update_1404B7C00(Row*);
}

// @decomp va=0x1404b9950 symbol=List_Select_1404B9950 status=cleaned name=vgui::ListPanel::SelectRange subsys=vgui_and_input
extern "C" void List_Select_1404B9950(List* self, int id)
{
    if (!self->Valid(self->anchor))
        self->anchor = self->first;
    _ReadWriteBarrier();
    int start = -1, end = -1;
    for (int i = 0; i < self->visible.count; ++i)
    {
        int item = self->visible.data[i];
        if (item == id)
        {
            start = i;
            end = self->visible.Find(self->anchor);
            break;
        }
        if (item == self->anchor)
        {
            start = self->visible.Find(self->anchor);
            end = i;
            break;
        }
    }
    if (!input_14D40B3B8->methods->Down(input_14D40B3B8, 83) && !input_14D40B3B8->methods->Down(input_14D40B3B8, 84))
        self->methods->Clear(self);
    for (int i = start; i <= end; ++i)
    {
        auto row = self->rows[self->visible.data[i]].row;
        if (row->selected != 1)
        {
            row->selected = true;
            row->methods->State(row, false);
            Update_1404B7C00(row);
            row->methods->Invalidate(row, false, false);
            row->methods->Repaint(row);
        }
        self->selection.Append(self->visible.data[i]);
        self->current = id;
    }
}
} // namespace src_m17

// --- Merged from zqui_record_pool.cpp ---
namespace src_m18 {
// Source Engine VGUI: DestroyPool implementation.

namespace
{
struct Allocator
{
    struct Methods
    {
        void* reserved;
        void* (*Alloc)(Allocator*, size_t);
        void* unused[3];
        void (*Free)(Allocator*, void*);
    }* methods;
};

static Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();

static FORCEINLINE Allocator* Memory()
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = CreateAllocator_140462930();
    return g_Allocator_14D40B538;
}

template<class T>
struct Array
{
    T* base;
    s64 capacity, grow;

    FORCEINLINE void Purge()
    {
        if (grow < 0)
            return;
        if (base)
        {
            Memory();
            g_Allocator_14D40B538->methods->Free(g_Allocator_14D40B538, base);
            base = nullptr;
        }
        capacity = 0;
    }
};

struct Entry
{
    void* data[2];
    u16 prev, next;
    u32 flags;
};
struct List
{
    u16 first, last, count;
    u16 prev, next;
};
struct Pool
{
    Array<Entry> entries;
    Array<List> lists;
    u16 first, last, freeList, count, allocated, end;
    byte reserved[12];
    void* data;
    u16 freeEntry, used;
    int size;
};
}

// @decomp va=0x140480d40 symbol=DestroyPool_140480D40 status=cleaned name=DestroyPool subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void DestroyPool_140480D40(Pool* pool)
{
    const u16 invalid = 0xffff;
    if (pool->size)
    {
        u16 next = invalid;
        int i = pool->size;
        while (--i >= 0)
        {
            unsigned index = u16(i);
            pool->entries.base[index].next = next;
            pool->entries.base[index].prev = u16(index);
            next = u16(index);
        }
        pool->freeEntry = 0;
        for (u16 i = pool->first; i != invalid; i = pool->lists.base[i].next)
        {
            pool->lists.base[i].first = invalid;
            pool->lists.base[i].last = invalid;
            pool->lists.base[i].count = 0;
        }
        pool->used = 0;
    }
    if (pool->data)
    {
        Memory();
        g_Allocator_14D40B538->methods->Free(g_Allocator_14D40B538, pool->data);
    }
    if (pool->end != invalid)
    {
        for (u16 i = pool->first; i != invalid;)
        {
            List& list = pool->lists.base[i];
            u16 next = list.next;
            _ReadWriteBarrier();
            list.prev = i;
            list.next = next == invalid ? pool->freeList : next;
            i = next;
        }
        if (pool->first != invalid)
            pool->freeList = pool->first;
        pool->first = pool->last = invalid;
        pool->count = 0;
    }
    pool->lists.Purge();
    pool->entries.Purge();
}
} // namespace src_m18

// --- Merged from zqui_records_dtor.cpp ---
namespace src_m19 {
// Destroys VGUI RecordStorage by destroying records in reverse order and releasing auxiliary vectors.

namespace
{
struct List
{
    BufferCleanup::Buffer storage;
    int count;

    FORCEINLINE void Release()
    {
        BufferCleanup::Purge(storage);
        BufferCleanup::Purge(storage);
    }

    FORCEINLINE void Destroy()
    {
        count = 0;
        Release();
    }
};

struct SizedBuffer
{
    BufferCleanup::Buffer storage;
    s64 size;

    FORCEINLINE void Destroy()
    {
        size = 0;
        BufferCleanup::Purge(storage);
    }
};

struct Record
{
    void* methods;
    void* owner;
    SizedBuffer first, second;

    FORCEINLINE void Destroy()
    {
        second.Destroy();
        first.Destroy();
    }
};

struct RecordStorage
{
    Record header;
    byte gap[0x28];
    List entries;
    byte extra[0x10];
    List keys;
    byte padding[0x18];
    List indices;
    List records;
};
extern "C" void* Methods_141399878[];
}

// @decomp va=0x140524100 symbol=RecordStorage_Destroy_140524100 status=cleaned name=RecordStorage_Dtor subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RecordStorage_Destroy_140524100(RecordStorage* self)
{
    auto& records = self->records;
    for (int i = records.count - 1; i >= 0; --i)
        static_cast<Record*>(records.storage.data)[i].Destroy();
    records.Destroy();
    self->indices.Destroy();
    self->keys.Destroy();
    self->entries.Destroy();
    self->header.Destroy();
    self->header.methods = Methods_141399878;
}
} // namespace src_m19

// --- Merged from zqui_remove_index.cpp ---
namespace src_m20 {
// Remove a panel index from its vector.

namespace
{
struct IndexVector
{
    int* elements;
    size_t capacity;
    size_t growSize;
    int count;

    FORCEINLINE int Find(int const& key) const
    {
        for (int i = 0; i < count; ++i)
        {
            if (elements[i] == key)
                return i;
        }
        return -1;
    }

    FORCEINLINE void Remove(int i)
    {
        ptrdiff_t move = count - i - 1;
        if (move > 0)
            memmove(&elements[i], &elements[i + 1], move * sizeof(int));
        --count;
    }
};
}

// @decomp va=0x1404b61f0 symbol=RemovePanelIndex_1404B61F0 status=cleaned subsys=vgui_and_input
extern "C" DECOMP_NOINLINE bool RemovePanelIndex_1404B61F0(IndexVector* vector, int const& key)
{
    int index = vector->Find(key);
    if (index == -1)
        return false;
    vector->Remove(index);
    return true;
}
} // namespace src_m20

// --- Merged from zqui_rich_scroll.cpp ---
namespace src_m21 {
namespace {
struct Panel {
    struct Methods {
        void* (*Handle)(Panel*);
        void* slot1[4];
        void (*PerformLayout)(Panel*);
        void* slot6[56];
        void (*SetEnabled)(Panel*, bool);
        void* slot63[9];
        void (*InvalidateLayout)(Panel*, bool, bool);
        void* slot73[166];
        void (*SetValue)(Panel*, int);
        int (*GetValue)(Panel*);
        void (*SetRange)(Panel*, int, int);
        void (*GetRange)(Panel*, int&, int&);
        void (*SetRangeWindow)(Panel*, int);
        int (*GetRangeWindow)(Panel*);
        void* slot245[6];
        void (*SetStep)(Panel*, int);
        void* slot252[14];
        void (*SetScrollbarVisible)(Panel*, bool);
    }* methods;
};
struct PanelSystem {
    struct Methods {
        void* slots[2];
        void (*SetPos)(PanelSystem*, void*, int, int);
        void* slots3[8];
        void (*SetSize)(PanelSystem*, void*, int, int);
        void (*GetSize)(PanelSystem*, void*, int&, int&);
    }* methods;
};
struct Surface {
    struct Methods {
        void* slots[54];
        void (*GetScreenSize)(Surface*, int&, int&);
    }* methods;
};
struct RichText : Panel {
    byte pad[0x278];
    Panel* scroll;
    byte flags[3];
    bool autoHide;
    byte pad2[0x3c];
    int lines;
    byte pad3[0x2c];
    bool dirty;
    byte pad4[0x27];
    int fontHeight;
    int minimumHeight;
    byte pad5[0x5c];
    int spacing;
};
}
extern "C" PanelSystem* panels_14D40B358;
extern "C" Surface* surface_14D40B3B0;

// @decomp va=0x1404dd620 symbol=RichText_Scroll_1404DD620 status=cleaned name=vgui::RichTextCommon::LayoutVerticalScrollBar subsys=vgui_and_input
extern "C" void RichText_Scroll_1404DD620(RichText* self)
{
    self->dirty = false;
    const int value = self->scroll->methods->GetValue(self->scroll);
    bool atEnd = false;
    int minimum, maximum;
    self->scroll->methods->GetRange(self->scroll, minimum, maximum);
    if (maximum && self->scroll->methods->GetRangeWindow(self->scroll) + minimum + value == maximum)
        atEnd = true;

    PanelSystem* system;
    int w, h, sw, sh, width, height;
    system = panels_14D40B358;
    system->methods->GetSize(system, self->methods->Handle(self), w, h);
    system = panels_14D40B358;
    system->methods->GetSize(system, self->scroll->methods->Handle(self->scroll), sw, sh);
    const int x = w - sw;
    system = panels_14D40B358;
    system->methods->SetPos(system, self->scroll->methods->Handle(self->scroll), x, 0);
    system = panels_14D40B358;
    system->methods->GetSize(system, self->scroll->methods->Handle(self->scroll), width, height);
    const int scrollHeight = h;
    system = panels_14D40B358;
    const int scrollWidth = width;
    Panel* scroll = self->scroll;
    PanelSystem* panels = system;
    panels->methods->SetSize(panels, scroll->methods->Handle(scroll), scrollWidth, scrollHeight);

    int screenWidth, screenHeight;
    surface_14D40B3B0->methods->GetScreenSize(surface_14D40B3B0, screenWidth, screenHeight);
    int minHeight = self->minimumHeight;
    int lineHeight = self->fontHeight * screenHeight / 1080;
    lineHeight = lineHeight < minHeight ? minHeight : lineHeight;
    int count = self->lines;
    int window = h / (lineHeight + self->spacing);
    if (count <= window)
    {
        self->scroll->methods->SetEnabled(self->scroll, false);
        self->scroll->methods->SetRange(self->scroll, 0, count);
        self->scroll->methods->SetRangeWindow(self->scroll, count);
        self->scroll->methods->SetValue(self->scroll, 0);
        if (self->autoHide)
            self->methods->SetScrollbarVisible(self, false);
        return;
    }
    if (self->autoHide)
        self->methods->SetScrollbarVisible(self, true);
    self->scroll->methods->SetRange(self->scroll, 0, count);
    self->scroll->methods->SetRangeWindow(self->scroll, window);
    self->scroll->methods->SetEnabled(self->scroll, true);
    self->scroll->methods->SetStep(self->scroll, 1);
    if (atEnd)
        self->scroll->methods->SetValue(self->scroll, count - window);
    self->scroll->methods->InvalidateLayout(self->scroll, false, false);
    self->scroll->methods->PerformLayout(self->scroll);
}
} // namespace src_m21

// --- Merged from zqui_rulers.cpp ---
namespace src_m22 {
namespace {
struct Label;
struct Methods
{
    void* (*Handle)(Label*);
    void* slots[4];
    void (*Repaint)(Label*);
    void* slots2[66];
    void (*Layout)(Label*, bool, bool);
    void* slots3[168];
    void (*Content)(Label*, int&, int&);
    void* pad3[7];
    void (*Size)(Label*, bool);
    void* slots250[6];
    void (*SetHotkey)(Label*, u16);
    void* slots4[15];
    u16 (*FindWide)(Label*, const wchar_t*);
    u16 (*FindNarrow)(Label*, const char*);
};
struct Localize
{
    struct Table
    {
        void* slots[11];
        const wchar_t* (*Find)(Localize*, const char*);
        void* unused;
        int (*Convert)(Localize*, const char*, wchar_t*, int);
    }* methods;
};
extern "C" Localize* g_Localize_14D40B388;
struct Image;
struct Label
{
    Methods* methods;
    byte pad[0x280];
    Image* text;
    void* images;
    s64 capacity, grow;
    int count;
    byte pad2[12];
    void* font;
    int style;
    int index;
    void* unused;
    s64 target;
    byte pad3[0x21];
    bool wrap, currentWrap, center, currentCenter;
};
extern "C" void SetText_1404FEE10(Image*, const char*, const char**, int);
extern "C" int Format_14047CBE0(char*, int, const char*, ...);
static FORCEINLINE void Update(Label* label, const char* token, const char** args, int count)
{
    SetText_1404FEE10(label->text, token, args, count);
    auto methods = label->methods;
    methods->SetHotkey(label, *token == '#'
        ? label->methods->FindWide(label, g_Localize_14D40B388->methods->Find(g_Localize_14D40B388, token))
        : label->methods->FindNarrow(label, token));
    label->currentWrap = label->wrap;
    label->currentCenter = label->center;
    label->methods->Layout(label, false, false);
    label->methods->Repaint(label);
}
struct Group
{
    struct Table {
        void* pad[16];
        void (*Show)(Group*, bool);
    }* methods;
    byte pad[0x48];
    Label* selected;
    byte pad2[0x38];
    Label* root;
    byte pad3[0x68];
    Label* indicator[4];
    bool rulers;
};
struct Panels
{
    struct Table {
        void* pad[2];
        void (*Position)(Panels*, void*, int, int);
        void (*Pos)(Panels*, void*, int&, int&);
        void* pad2[8];
        void (*Size)(Panels*, void*, int&, int&);
        void* pad3[6];
        void (*Absolute)(Panels*, void*, int&, int&);
    }* methods;
};
struct Surface
{
    struct Table {
        void* pad[11];
        void (*Push)(Surface*, void*, bool);
        void (*Pop)(Surface*, void*);
        void* unused;
        void (*Color)(Surface*, int, int, int, int);
        void* unused2;
        void (*Fill)(Surface*, int, int, int, int);
    }* methods;
};
extern "C" Surface* surface_14D40B3B0;
extern "C" Panels* panels_14D40B358;
extern "C" void SetSize_1404C3890(Label*, int, int);
extern "C" void SetPos_1404C37E0(Label*, int, int);
static FORCEINLINE void Bounds(Label* label, int& x, int& y, int& w, int& h)
{
    auto panels = panels_14D40B358;
    panels->methods->Pos(panels, label->methods->Handle(label), x, y);
    panels = panels_14D40B358;
    panels->methods->Size(panels, label->methods->Handle(label), w, h);
}
static FORCEINLINE void Position(Label* label, int x, int y)
{
    auto panels = panels_14D40B358;
    panels->methods->Position(panels, label->methods->Handle(label), x, y);
}
static FORCEINLINE void Fill(int x, int y, int right, int bottom)
{
    auto surface = surface_14D40B3B0;
    surface->methods->Fill(surface, x, y, right, bottom);
}
}

// @decomp va=0x14048c120 symbol=Build_Rulers_14048C120 status=cleaned name=vgui::BuildGroup::DrawRulers subsys=vgui_and_input
extern "C" void Build_Rulers_14048C120(Group* self)
{
    if (!self->rulers)
        return;
    if (self->root == self->selected) {
        self->methods->Show(self, false);
        return;
    }
    self->methods->Show(self, true);
    int a, b, W, H;
    Bounds(self->root, a, b, W, H);
    int u, v;
    auto root = self->root;
    auto panels = panels_14D40B358;
    panels->methods->Absolute(panels, root->methods->Handle(root), u, v);
    auto control = static_cast<volatile Group*>(self)->selected;
    a -= u;
    b -= v;
    int x, y, w, h;
    Bounds(control, x, y, w, h);
    auto surface = surface_14D40B3B0;
    surface->methods->Push(surface, self->root->methods->Handle(self->root), false);
    surface_14D40B3B0->methods->Color(surface_14D40B3B0, 255, 255, 255, 255);
    Fill(0, y, x, y + 1);
    Fill(w + x, y, W, y + 1);
    Fill(0, y + h - 1, x, y + h);
    Fill(w + x, y + h - 1, W, y + h);
    Fill(x, 0, x + 1, y);
    Fill(x + w - 1, 0, x + w, y);
    Fill(x, h + y, x + 1, H);
    Fill(x + w - 1, y + h, x + w, H);
    surface = surface_14D40B3B0;
    surface->methods->Pop(surface, self->root->methods->Handle(self->root));

    char buffer[20];
    int lw, lh;
    Label* label;

    Format_14047CBE0(buffer, sizeof(buffer), "%d", x);
    Update(self->indicator[0], buffer, nullptr, 0);
    label = self->indicator[0];
    label->methods->Content(label, lw, lh);
    SetSize_1404C3890(self->indicator[0], lw, lh);
    SetPos_1404C37E0(self->indicator[0], x / 2 - lw / 2, y - lh + 3);

    Format_14047CBE0(buffer, sizeof(buffer), "%d", y);
    Update(self->indicator[1], buffer, nullptr, 0);
    label = self->indicator[1];
    label->methods->Content(label, lw, lh);
    SetSize_1404C3890(self->indicator[1], lw, lh);
    label = self->indicator[1];
    panels = panels_14D40B358;
    panels->methods->Size(panels, label->methods->Handle(label), lw, lh);
    Position(self->indicator[1], x - lw + 3, y / 2 - lh / 2);

    Format_14047CBE0(buffer, sizeof(buffer), "%d", y);
    Update(self->indicator[2], buffer, nullptr, 0);
    label = self->indicator[2];
    label->methods->Content(label, lw, lh);
    SetSize_1404C3890(self->indicator[2], lw, lh);
    SetPos_1404C37E0(self->indicator[2], x + w + ((W - x - w) / 2 - lw / 2), y + h - 3);

    Format_14047CBE0(buffer, sizeof(buffer), "%d", y);
    Update(self->indicator[3], buffer, nullptr, 0);
    label = self->indicator[3];
    label->methods->Content(label, lw, lh);
    SetSize_1404C3890(self->indicator[3], lw, lh);
    SetPos_1404C37E0(self->indicator[3], x + w, y + h + ((H - y - h) / 2 - lh / 2));
}
} // namespace src_m22

// --- Merged from zqui_scheme_binding.cpp ---
namespace src_m23 {
// Source Tier1: CUtlVector typed growth and insertion template instantiations


namespace
{

struct IMemAlloc
{
    virtual void  v0() = 0;
    virtual void* Alloc(size_t sz) = 0;            // +0x08
    virtual void  v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0; // +0x18
    virtual void  v4() = 0;
    virtual void  Free(void* p) = 0;               // +0x28
};

static IMemAlloc* g_pMemAlloc;
extern "C" IMemAlloc* CreateGlobalMemAlloc();

static FORCEINLINE IMemAlloc* GetMemAlloc()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc;
}

template <typename T, s64 InitCount = (31 + (s64)sizeof(T)) / (s64)sizeof(T)>
struct CUtlMemory
{
    T*  m_pMemory;          // +0x00
    s64 m_nAllocationCount; // +0x08
    s64 m_nGrowSize;        // +0x10

    static FORCEINLINE s64 CalcNewAlloc(s64 nAllocationCount, s64 nGrowSize, s64 nNewSize)
    {
        if (nGrowSize)
        {
            nAllocationCount = (1 + ((nNewSize - 1) / nGrowSize)) * nGrowSize;
        }
        else
        {
            if (!nAllocationCount)
                nAllocationCount = InitCount;
            while (nAllocationCount < nNewSize)
                nAllocationCount *= 2;
        }
        return nAllocationCount;
    }

    FORCEINLINE void EnsureCapacity(s64 num)
    {
        if (m_nGrowSize < 0)
            return;
        s64 nAllocationRequested = num;
        s64 nNew = CalcNewAlloc(m_nAllocationCount, m_nGrowSize, nAllocationRequested);
        if (nNew < nAllocationRequested)
        {
            if (nNew == 0 && nAllocationRequested < 0)
                nNew = -1;
            else
            {
                while (nNew < nAllocationRequested)
                    nNew = (nNew + nAllocationRequested) / 2;
            }
        }
        m_nAllocationCount = nNew;
        if (m_pMemory)
        {
            m_pMemory = (T*)GetMemAlloc()->Realloc(m_pMemory, m_nAllocationCount * sizeof(T));
        }
        else
        {
            size_t nBytes = m_nAllocationCount * sizeof(T);
            m_pMemory = (T*)GetMemAlloc()->Alloc(nBytes);
        }
    }
};

template <typename T, s64 InitCount = (31 + (s64)sizeof(T)) / (s64)sizeof(T)>
struct CUtlVector
{
    CUtlMemory<T, InitCount> m_Memory; // +0x00
    s32                      m_Size;   // +0x18

    FORCEINLINE s32 AddToTailNoInit()
    {
        s32 elem = m_Size;
        s64 need = (s64)(elem + 1) - m_Memory.m_nAllocationCount;
        if (need > 0)
            m_Memory.EnsureCapacity((s64)(elem + 1));
        m_Size++;
        return elem;
    }
};

struct SchemeBinding
{
    u64 value;
    bool enabled, dirty;
    u64 fields[8];
};
static_assert(sizeof(SchemeBinding) == 80, "SchemeBinding size");
}

// @decomp va=0x14052D170 symbol=AppendSchemeBinding_14052D170 status=cleaned name=AppendSchemeBinding subsys=vgui_and_input
extern "C" DECOMP_NOINLINE int AppendSchemeBinding_14052D170(CUtlVector<SchemeBinding>* self)
{
    int index = self->AddToTailNoInit();
    SchemeBinding& record = self->m_Memory.m_pMemory[index];
    record.fields[3] = record.fields[2] = record.fields[1] = record.fields[0] = 0;
    record.fields[7] = record.fields[6] = record.fields[5] = record.fields[4] = 0;
    record.value = 0;
    record.enabled = true;
    record.dirty = false;
    return index;
}
} // namespace src_m23
