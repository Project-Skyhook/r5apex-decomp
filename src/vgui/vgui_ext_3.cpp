// Consolidated Source Engine decompilation unit.
#include "tier1/utl_buffer_purge.h"
#include "tier0/platform.h"
#include <string.h>
#include <intrin.h>

// --- Merged from ui2_list_columns_clear.cpp ---
namespace src_u0 {
// Source Engine vgui: ClearColumns implementation.

namespace
{
struct Column
{
    byte reserved[0x10];
    BufferCleanup::Buffer items;
    int count;
    byte tail[12];
};

struct Columns
{
    BufferCleanup::Buffer storage;
    int count;
};
}

// @decomp va=0x1404ec190 symbol=ClearColumns_1404EC190 status=cleaned name=ClearColumns subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void ClearColumns_1404EC190(Columns* columns)
{
    for (int index = columns->count - 1; index >= 0; --index)
    {
        Column& column = static_cast<Column*>(columns->storage.data)[index];
        column.count = 0;
        BufferCleanup::Purge(column.items);
        BufferCleanup::Purge(column.items);
    }
    columns->count = 0;
}
} // namespace src_u0

// --- Merged from ui2_list_reset.cpp ---
namespace src_u1 {
// Source Engine vgui: vgui::CTreeViewListControl::ResetTreeViewRows implementation.

namespace
{
struct ListRows
{
    BufferCleanup::Buffer storage;
    int count;
};

struct TreeViewList
{
    struct Methods
    {
        void* reserved[72];
        void (*InvalidateLayout)(TreeViewList*, bool, bool);
    }* methods;
    byte fields[0x280];
    ListRows rows;
};
extern "C" int InsertRecords_14050B4D0(ListRows*, int, int);
}

// @decomp va=0x14050ab30 symbol=ResetTreeViewRows_14050AB30 status=cleaned name=vgui::CTreeViewListControl::ResetTreeViewRows subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void ResetTreeViewRows_14050AB30(TreeViewList* list, int count)
{
    ListRows& rows = list->rows;
    rows.count = 0;
    BufferCleanup::Purge(rows.storage);
    rows.count = 0;
    InsertRecords_14050B4D0(&rows, 0, count);
    list->methods->InvalidateLayout(list, false, false);
}
} // namespace src_u1

// --- Merged from ui2_panel_destructors.cpp ---
namespace src_u2 {
// Source Engine vgui: vgui::BaseTooltip::DeleteBaseTooltip, vgui::VPanel::DeleteVPanel, and vgui::TreeNodeText::DeleteTreeNodeText helpers.

namespace
{
struct Vector
{
    BufferCleanup::Buffer storage;
    int count;

    FORCEINLINE void Destroy()
    {
        count = 0;
        BufferCleanup::Purge(storage);
        BufferCleanup::Purge(storage);
    }
};

struct BaseTooltip
{
    void** methods;
    void* panel;
    Vector text;
    byte state[0x10];
};

struct VPanel
{
    void** methods;
    Vector children;
    byte state[0xa8];
};

struct TreeNodeText
{
    byte textEntry[0x770];
    BufferCleanup::Buffer text;
    u64 length;
    byte state[0x18];
};

static_assert(sizeof(BaseTooltip) == 0x40, "BaseTooltip size");
static_assert(sizeof(VPanel) == 0xd0, "VPanel size");
static_assert(sizeof(TreeNodeText) == 0x7a8, "TreeNodeText size");

extern "C" void* g_TooltipMethods_14138FE00[];
extern "C" void* g_VPanelMethods_141398AE0[];
extern "C" void DestroyTextEntry_1404EF9C0(void*);
extern "C" void Delete_14117FCF0(void*, size_t);
}

// @decomp va=0x140501df0 symbol=DeleteBaseTooltip_140501DF0 status=cleaned name=vgui::BaseTooltip::DeleteBaseTooltip subsys=vgui_and_input
extern "C" DECOMP_NOINLINE BaseTooltip* DeleteBaseTooltip_140501DF0(BaseTooltip* tooltip, unsigned flags)
{
    tooltip->methods = g_TooltipMethods_14138FE00;
    tooltip->text.Destroy();
    if (flags & 1)
        Delete_14117FCF0(tooltip, sizeof(*tooltip));
    return tooltip;
}

// @decomp va=0x14052a490 symbol=DeleteVPanel_14052A490 status=cleaned name=vgui::VPanel::DeleteVPanel subsys=vgui_and_input
extern "C" DECOMP_NOINLINE VPanel* DeleteVPanel_14052A490(VPanel* panel, unsigned flags)
{
    panel->methods = g_VPanelMethods_141398AE0;
    panel->children.Destroy();
    if (flags & 1)
        Delete_14117FCF0(panel, sizeof(*panel));
    return panel;
}

// @decomp va=0x1405045c0 symbol=DeleteTreeNodeText_1405045C0 status=cleaned name=vgui::TreeNodeText::DeleteTreeNodeText subsys=vgui_and_input
extern "C" DECOMP_NOINLINE TreeNodeText* DeleteTreeNodeText_1405045C0(TreeNodeText* text, unsigned flags)
{
    text->length = 0;
    BufferCleanup::Purge(text->text);
    DestroyTextEntry_1404EF9C0(text);
    if (flags & 1)
        Delete_14117FCF0(text, sizeof(*text));
    return text;
}
} // namespace src_u2

// --- Merged from ui2_panel_drag.cpp ---
namespace src_u3 {
// Source Engine vgui: UpdatePanelDrag implementation.

namespace
{
struct Input
{
    struct Methods
    {
        void* slots[8];
        void (*GetCursorPosition)(Input*, int*, int*);
        void* slots2[4];
        bool (*IsMouseDown)(Input*, int);
        void* slots3[4];
        bool (*IsKeyDown)(Input*, int);
    }* methods;
};
struct VGui
{
    struct Methods
    {
        void* slots[18];
        s64 (*ToHandle)(VGui*, void*);
    }* methods;
};
struct SliderDrag
{
    bool enabled;
    byte reserved;
    bool dragging, moved;
    byte pad[4];
    int startX, startY, lastX, lastY;
};
struct Slider
{
    struct Methods
    {
        void* (*Handle)(Slider*);
        void* slots[206];
        void (*OnDragStarted)(Slider*);
    }* methods;
    byte reserved[0x28];
    SliderDrag* drag;
};
extern "C" Input* g_Input_14D40B3B8;
extern "C" VGui* g_VGui_14D40B3C0;
extern "C" s64 g_DraggingSlider_1417386C8;
}

// @decomp va=0x1404d0460 symbol=UpdatePanelDrag_1404D0460 status=cleaned name=UpdatePanelDrag subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void UpdatePanelDrag_1404D0460(Slider* slider)
{
    if ((g_Input_14D40B3B8->methods->IsMouseDown(g_Input_14D40B3B8, 0x6c) ||
         g_Input_14D40B3B8->methods->IsKeyDown(g_Input_14D40B3B8, 0x73)) &&
        slider->drag->enabled && !slider->drag->dragging)
    {
        auto vgui = g_VGui_14D40B3C0;
        auto methods = vgui->methods;
        auto handle = methods->ToHandle(vgui, slider->methods->Handle(slider));
        auto input = g_Input_14D40B3B8;
        g_DraggingSlider_1417386C8 = handle;
        slider->drag->moved = false;
        slider->drag->dragging = true;
        auto drag = slider->drag;
        input->methods->GetCursorPosition(input, &drag->startX, &drag->startY);
        slider->drag->lastX = slider->drag->startX;
        slider->drag->lastY = slider->drag->startY;
        slider->methods->OnDragStarted(slider);
    }
}
} // namespace src_u3

// --- Merged from ui2_panel_interaction.cpp ---
namespace src_u4 {
// Source Engine vgui: vgui::RichTextThreadSafe::SetRichTextGroup and FindDragSource helpers.

namespace
{
struct LockedRichText
{
    byte reserved[0x328];
    char value[32];
    byte fields[0x80];
    byte lock[40];
};
extern "C" __declspec(dllimport) void EnterCriticalSection(void*);
extern "C" __declspec(dllimport) void LeaveCriticalSection(void*);

struct ScopedLock
{
    void* lock;
    FORCEINLINE explicit ScopedLock(void* section) : lock(section) { EnterCriticalSection(lock); }
    FORCEINLINE ~ScopedLock() { LeaveCriticalSection(lock); }
};

struct Panel
{
    struct Methods
    {
        void* reserved[46];
        Panel* (*GetParent)(Panel*);
        void* reserved2[120];
        bool (*CanStartDrag)(Panel*);
        void* reserved3[5];
        Panel* (*FindDragSource)(Panel*, const void*);
    }* methods;
    byte reserved[0x28];
    struct DragState
    {
        byte fields[0x58];
        bool draggable;
    }* drag;
};
}

// @decomp va=0x1404e0160 symbol=SetRichTextGroup_1404E0160 status=cleaned name=vgui::RichTextThreadSafe::SetRichTextGroup subsys=vgui_and_input
extern "C" DECOMP_NOINLINE bool SetRichTextGroup_1404E0160(LockedRichText* panel, const char* name)
{
    ScopedLock lock(panel->lock);
    if (strlen(name) >= sizeof(panel->value))
        return false;
    strcpy(panel->value, name);
    return true;
}

// @decomp va=0x1404d0380 symbol=FindDragSource_1404D0380 status=cleaned name=FindDragSource subsys=vgui_and_input
extern "C" DECOMP_NOINLINE Panel* FindDragSource_1404D0380(Panel* panel, const void* event)
{
    if (panel->drag->draggable && panel->methods->CanStartDrag(panel))
        return panel;
    if (panel->methods->GetParent(panel))
    {
        Panel* parent = panel->methods->GetParent(panel);
        return parent->methods->FindDragSource(parent, event);
    }
    return nullptr;
}
} // namespace src_u4

// --- Merged from ui2_panel_nav_large.cpp ---
namespace src_u5 {
// Source Engine vgui: ResolveNavTarget implementation.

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
        void* slots[46];
        Panel* (*Parent)(Panel*);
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
extern "C" Panel* FindChildByName_1404C4D30(Panel*, const char*, bool);
extern "C" void SetPanel_1404CDEF0(Handle*, Panel*);

FORCEINLINE Panel* Handle::Get() const
{
    void* raw = id == -1 ? nullptr : g_VGui_14D40B3C0->methods->Resolve(g_VGui_14D40B3C0, id);
    return !raw ? nullptr : g_Panels_14D40B358->methods->GetPanel(g_Panels_14D40B358, raw, g_ModuleName_167F4FAF0);
}

template<int N>
static FORCEINLINE Panel* Resolve(Panel* self)
{
    Navigation& link = self->links[N];
    if (!link.target.Get() && link.size && link.size - 1 > 0)
    {
        Panel* parent = self->methods->Parent(self);
        Panel* found = FindChildByName_1404C4D30(parent, link.Name(), true);
        if (!found)
        {
            parent = parent->methods->Parent(parent);
            found = FindChildByName_1404C4D30(parent, link.Name(), true);
        }
        if (found)
            SetPanel_1404CDEF0(&link.target, found);
    }
    return link.target.Get();
}
}

// @decomp va=0x1404d3930 symbol=ResolveNavTarget_1404D3930 status=cleaned name=ResolveNavTarget subsys=vgui_and_input
extern "C" DECOMP_NOINLINE Panel* ResolveNavTarget_1404D3930(Panel* self)
{
    return Resolve<0>(self);
}

// @decomp va=0x1404d3a90 symbol=ResolveNavTarget_1404D3A90 status=cleaned name=ResolveNavTarget subsys=vgui_and_input
extern "C" DECOMP_NOINLINE Panel* ResolveNavTarget_1404D3A90(Panel* self)
{
    return Resolve<1>(self);
}
} // namespace src_u5

// --- Merged from ui2_panel_navigation_large.cpp ---
namespace src_u6 {
// Source Engine vgui: NavigateUp, NavigateDown, NavigateLeft, and NavigateRight helpers.

namespace
{
struct Panel
{
    struct Methods
    {
        void* slots[40];
        bool (*IsPopup)(Panel*);
        void* reserved[146];
        void (*NavigateTo)(Panel*);
        void (*NavigateFrom)(Panel*);
    }* methods;
    byte pad[16];
    int direction;
};
extern "C" bool g_DisableNavigation_14D4108BD;
extern "C" Panel* g_NavigationParent_14D4108C8;
}

extern "C" Panel* GetNavUp_1404D3930(Panel*);

// @decomp va=0x1404d3220 symbol=NavigateUp_1404D3220 status=cleaned name=NavigateUp subsys=vgui_and_input
extern "C" DECOMP_NOINLINE Panel* NavigateUp_1404D3220(Panel* self)
{
    if (g_DisableNavigation_14D4108BD)
        return nullptr;
    Panel* target = GetNavUp_1404D3930(self);
    if (!self->methods->IsPopup(self) && !target && g_NavigationParent_14D4108C8)
        target = GetNavUp_1404D3930(g_NavigationParent_14D4108C8);
    if (target)
    {
        self->methods->NavigateFrom(self);
        target->direction = 0;
        target->methods->NavigateTo(target);
    }
    return target;
}

extern "C" Panel* GetNavDown_1404D3A90(Panel*);

// @decomp va=0x1404d32b0 symbol=NavigateDown_1404D32B0 status=cleaned name=NavigateDown subsys=vgui_and_input
extern "C" DECOMP_NOINLINE Panel* NavigateDown_1404D32B0(Panel* self)
{
    if (g_DisableNavigation_14D4108BD)
        return nullptr;
    Panel* target = GetNavDown_1404D3A90(self);
    if (!self->methods->IsPopup(self) && !target && g_NavigationParent_14D4108C8)
        target = GetNavDown_1404D3A90(g_NavigationParent_14D4108C8);
    if (target)
    {
        self->methods->NavigateFrom(self);
        target->direction = 1;
        target->methods->NavigateTo(target);
    }
    return target;
}

extern "C" Panel* GetNavLeft_1404D3BF0(Panel*, int);

// @decomp va=0x1404d3340 symbol=NavigateLeft_1404D3340 status=cleaned name=NavigateLeft subsys=vgui_and_input
extern "C" DECOMP_NOINLINE Panel* NavigateLeft_1404D3340(Panel* self)
{
    if (g_DisableNavigation_14D4108BD)
        return nullptr;
    Panel* target = GetNavLeft_1404D3BF0(self, 0);
    if (!self->methods->IsPopup(self) && !target && g_NavigationParent_14D4108C8)
        target = GetNavLeft_1404D3BF0(g_NavigationParent_14D4108C8, 0);
    if (target)
    {
        self->methods->NavigateFrom(self);
        target->direction = 2;
        target->methods->NavigateTo(target);
    }
    return target;
}

extern "C" Panel* GetNavRight_1404D3E40(Panel*, int);

// @decomp va=0x1404d33d0 symbol=NavigateRight_1404D33D0 status=cleaned name=NavigateRight subsys=vgui_and_input
extern "C" DECOMP_NOINLINE Panel* NavigateRight_1404D33D0(Panel* self)
{
    if (g_DisableNavigation_14D4108BD)
        return nullptr;
    Panel* target = GetNavRight_1404D3E40(self, 0);
    if (!self->methods->IsPopup(self) && !target && g_NavigationParent_14D4108C8)
        target = GetNavRight_1404D3E40(g_NavigationParent_14D4108C8, 0);
    if (target)
    {
        self->methods->NavigateFrom(self);
        target->direction = 3;
        target->methods->NavigateTo(target);
    }
    return target;
}
} // namespace src_u6

// --- Merged from ui2_panel_position.cpp ---
namespace src_u7 {
// Source Engine vgui: vgui::VPanel::GetScaledPanelPosition implementation.

namespace
{
struct Surface
{
    struct Methods
    {
        void* reserved[169];
        void (*ScalePoint)(Surface*, int&, int&);
    }* methods;
};

struct Panel
{
    byte reserved[0x6c];
    short x, y;
};
extern "C" Surface* volatile g_pSurface_14D410958;
}

// @decomp va=0x14052adf0 symbol=GetScaledPanelPosition_14052ADF0 status=cleaned name=vgui::VPanel::GetScaledPanelPosition subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void GetScaledPanelPosition_14052ADF0(Panel* panel, int& x, int& y)
{
    x = panel->x;
    const int position = panel->y;
    Surface* surface = g_pSurface_14D410958;
    y = position;
    surface->methods->ScalePoint(surface, x, y);
}
} // namespace src_u7

// --- Merged from ui2_progress_paint_large.cpp ---
namespace src_u8 {
// Source Engine vgui: vgui::ProgressBar::PaintProgressBar implementation.

namespace
{
enum FillDirection
{
    FillRight,
    FillLeft,
    FillUp,
    FillDown
};

struct ProgressBar
{
    struct Methods
    {
        void* (*GetPanel)(ProgressBar*);
    }* methods;
    byte panel[0xd8];
    unsigned foreground;
    byte drawing[0x19c];
    FillDirection direction;
    float progress;
    int gap;
    int segment;
    int crossAxisInset;
    int fillAxisInset;
};

struct Panels
{
    struct Methods
    {
        void* reserved[12];
        void (*GetSize)(Panels*, void*, int*, int*);
    }* methods;
};

struct Surface
{
    struct Methods
    {
        void* reserved[13];
        void (*SetColor)(Surface*, unsigned);
        void* remaining[2];
        void (*FillRect)(Surface*, int, int, int, int);
    }* methods;
};
extern "C" Panels* g_Panels_14D40B358;
extern "C" Surface* g_Surface_14D40B3B0;

__forceinline int CountSegments(const ProgressBar* bar, int span)
{
    return static_cast<int>(static_cast<float>(span / (bar->segment + bar->gap)) * bar->progress);
}
}

// @decomp va=0x1404d7f60 symbol=PaintProgressBar_1404D7F60 status=cleaned name=vgui::ProgressBar::PaintProgressBar subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void PaintProgressBar_1404D7F60(ProgressBar* bar)
{
    int width, height;
    Panels* panels = g_Panels_14D40B358;
    panels->methods->GetSize(panels, bar->methods->GetPanel(bar), &width, &height);

    int filled = 0;
    int x = 0;
    int y = 0;
    switch (bar->direction)
    {
    case FillRight:
        x = bar->fillAxisInset;
        width -= x * 2;
        y = bar->crossAxisInset;
        filled = CountSegments(bar, width);
        break;
    case FillLeft:
        width -= bar->fillAxisInset * 2;
        x = width - bar->fillAxisInset;
        y = bar->crossAxisInset;
        filled = CountSegments(bar, width);
        break;
    case FillUp:
        height -= bar->fillAxisInset * 2;
        y = height - bar->fillAxisInset;
        x = bar->crossAxisInset;
        filled = CountSegments(bar, height);
        break;
    case FillDown:
        y = bar->fillAxisInset;
        height -= y * 2;
        x = bar->crossAxisInset;
        filled = CountSegments(bar, height);
        break;
    default:
        break;
    }
    g_Surface_14D40B3B0->methods->SetColor(g_Surface_14D40B3B0, bar->foreground);
    if (filled <= 0)
        return;
    size_t remaining = static_cast<unsigned>(filled);
    do
    {
        switch (bar->direction)
        {
        case FillRight:
            x += bar->gap;
            g_Surface_14D40B3B0->methods->FillRect(g_Surface_14D40B3B0, x, y, x + bar->segment, height - y);
            x += bar->segment;
            break;
        case FillLeft:
            x -= bar->gap + bar->segment;
            g_Surface_14D40B3B0->methods->FillRect(g_Surface_14D40B3B0, x, y, x + bar->segment, height - y);
            break;
        case FillUp:
            y -= bar->gap + bar->segment;
            g_Surface_14D40B3B0->methods->FillRect(g_Surface_14D40B3B0, x, y, width - x, y + bar->segment);
            break;
        case FillDown:
            y += bar->gap;
            g_Surface_14D40B3B0->methods->FillRect(g_Surface_14D40B3B0, x, y, width - x, y + bar->segment);
            y += bar->segment;
            break;
        }
    } while (--remaining);
}
} // namespace src_u8

// --- Merged from ui2_radio_scheme_large.cpp ---
namespace src_u9 {
// Source Engine vgui: vgui::RadioButton::ApplySchemeSettings implementation.

namespace
{
struct Scheme;
struct Color
{
    byte r, g, b, a;

    Color& operator=(const Color& src)
    {
        *reinterpret_cast<unsigned*>(this) = *reinterpret_cast<const unsigned*>(&src);
        return *this;
    }
};
struct Image
{
    struct Methods
    {
        void* reserved[34];
        void (*ApplyScheme)(Image*, Scheme*, bool);
    }* methods;
};
struct RadioButton
{
    struct Methods
    {
        void* slots0[27];
        bool (*IsProportional)(RadioButton*);
        void* slots28[39];
        void (*SetFgColor)(RadioButton*, Color);
        void* slots68[9];
        void (*SetPaintBackgroundEnabled)(RadioButton*, bool);
        void* slots78[14];
        Color* (*GetColorOrDefault)(RadioButton*, Color*, const char*, Color, Scheme*);
        Color* (*GetColor)(RadioButton*, Color*, const char*, Scheme*);
        void* slots94[148];
        void (*SetAlignment)(RadioButton*, int);
        void* slots243[18];
        void (*SetImage)(RadioButton*, int, Image*, int);
        void* slots262[43];
        void (*SetDefaultColor)(RadioButton*, Color, Color);
        void (*SetArmedColor)(RadioButton*, Color, Color);
    }* methods;
    byte pad[0xe0 - 8];
    Color fg, bg;
    byte pad2[0x35c - 0xe8];
    Color armedBg;
    byte pad3[0x46b - 0x360];
    Color toggleText;
    byte pad4[0x478 - 0x46f];
    Image* image;
    int reserved;
    Color selectedFg;
};
extern "C" void ApplyButtonScheme_1404986D0(RadioButton*, Scheme*);
}

// @decomp va=0x1404d91b0 symbol=RadioButton_ApplyScheme_1404D91B0 status=cleaned name=vgui::RadioButton::ApplySchemeSettings subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RadioButton_ApplyScheme_1404D91B0(RadioButton* button, Scheme* scheme)
{
    ApplyButtonScheme_1404986D0(button, scheme);
    {
        Color color, other;
        button->toggleText = *button->methods->GetColor(button, &color, "ToggleButton.SelectedTextColor", scheme);
        button->image->methods->ApplyScheme(button->image, scheme, button->methods->IsProportional(button));
        button->methods->SetFgColor(button, *button->methods->GetColor(button, &color, "RadioButton.TextColor", scheme));
        button->selectedFg = *button->methods->GetColorOrDefault(button, &other, "RadioButton.SelectedTextColor",
            *button->methods->GetColor(button, &color, "ControlText", scheme), scheme);
        button->methods->SetDefaultColor(button, button->fg, button->bg);
        auto* methods = button->methods;
        Color armed = button->armedBg;
        methods->SetArmedColor(button, *button->methods->GetColor(button, &color, "RadioButton.ArmedTextColor", scheme), armed);
    }
    button->methods->SetAlignment(button, 3);
    button->methods->SetImage(button, 0, button->image, 0);
    return button->methods->SetPaintBackgroundEnabled(button, false);
}
} // namespace src_u9

// --- Merged from ui2_rich_end_selection_drag.cpp ---
namespace src_u10 {
// Source Engine vgui: vgui::RichTextCommon::EndRichSelectionDrag implementation.

namespace
{
struct Input
{
    struct Methods
    {
        void* reserved[2];
        void (*SetMouseCapture)(Input*, void*);
    }* methods;
};

struct RichText
{
    struct Methods
    {
        void* reserved[287];
        bool (*GetSelection)(RichText*, int*, int*);
    }* methods;
    byte panel[0x2f8];
    bool dragging;
    int selectionAnchor;
};

}

extern "C" Input* g_Input_14D40B3B8;

// @decomp va=0x1404ddd50 symbol=EndRichSelectionDrag_1404DDD50 status=cleaned name=vgui::RichTextCommon::EndRichSelectionDrag subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void EndRichSelectionDrag_1404DDD50(RichText* text)
{
    text->dragging = false;
    g_Input_14D40B3B8->methods->SetMouseCapture(g_Input_14D40B3B8, nullptr);
    alignas(16) int start;
    alignas(16) int end;
    if (text->methods->GetSelection(text, &start, &end))
    {
        const int last = end;
        _ReadBarrier();
        if (last == start)
            text->selectionAnchor = -1;
    }
}
} // namespace src_u10

// --- Merged from ui2_rich_font_name_common.cpp ---
namespace src_u11 {
// Source Engine vgui: vgui::RichTextCommon::SetRichFontByName implementation.

namespace
{
struct Surface
{
    struct Methods
    {
        void* reserved[160];
        u16 (*GetFont)(Surface*, const char*);
    }* methods;
};

struct RichText
{
    struct Methods
    {
        void* reserved[245];
        void (*SetFont)(RichText*, u16);
    }* methods;
};
}

extern "C" Surface* g_Surface_14D40B3B0;

// @decomp va=0x1404dee70 symbol=SetRichFontByName_1404DEE70 status=cleaned name=vgui::RichTextCommon::SetRichFontByName subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void SetRichFontByName_1404DEE70(RichText* text, const char* name)
{
    Surface* surface = g_Surface_14D40B3B0;
    auto* surfaceMethods = surface->methods;
    _ReadBarrier();
    const auto* methods = text->methods;
    const u16 font = surfaceMethods->GetFont(surface, name);
    methods->SetFont(text, font);
}
} // namespace src_u11

// --- Merged from ui2_rich_format_name.cpp ---
namespace src_u12 {
// Source Engine vgui: vgui::RichTextCommon::SetRichTextFormatName implementation.

namespace
{
struct RichText
{
    byte attributes[0x328];
    char formatName[32];
};
}

// @decomp va=0x1404deed0 symbol=SetRichTextFormatName_1404DEED0 status=cleaned name=vgui::RichTextCommon::SetRichTextFormatName subsys=vgui_and_input
extern "C" DECOMP_NOINLINE bool SetRichTextFormatName_1404DEED0(RichText* text, const char* name)
{
    if (strlen(name) >= sizeof(text->formatName))
        return false;
    strcpy(text->formatName, name);
    return true;
}
} // namespace src_u12

// --- Merged from ui2_rich_scheme_large.cpp ---
namespace src_u13 {
// Source Engine vgui: vgui::RichTextCommon::ApplySchemeSettings implementation.

namespace
{
struct Scheme
{
    struct Methods
    {
        void* slot0;
        const char* (*GetResourceString)(Scheme*, const char*);
        void* slot2;
        int (*GetFont)(Scheme*, const char*, bool);
    }* methods;
};
struct Color
{
    byte r, g, b, a;

    Color& operator=(const Color& src)
    {
        *reinterpret_cast<unsigned*>(this) = *reinterpret_cast<const unsigned*>(&src);
        return *this;
    }
};
struct RichText
{
    struct Methods
    {
        void* slots0[27];
        bool (*IsProportional)(RichText*);
        void* slots28[38];
        void (*SetBgColor)(RichText*, Color);
        void (*SetFgColor)(RichText*, Color);
        void* slots68[24];
        Color* (*GetColorOrDefault)(RichText*, Color*, const char*, Color, Scheme*);
        Color* (*GetColor)(RichText*, Color*, const char*, Scheme*);
        void* slots94[180];
        void (*SetInset)(RichText*, int, int);
    }* methods;
    byte reserved[0xe0 - 8];
    Color fg;
    byte pad[0x314 - 0xe4];
    int font, underline;
    byte pad2[0x348 - 0x31c];
    Color selectionBg, selectionFg;
};
extern "C" void ApplyPanelScheme_1404C98C0(RichText*, Scheme*);
extern "C" int ParseInt_1411ADD80(const char*);
}

// @decomp va=0x1404dac80 symbol=RichText_ApplyScheme_1404DAC80 status=cleaned name=vgui::RichTextCommon::ApplySchemeSettings subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RichText_ApplyScheme_1404DAC80(RichText* self, Scheme* scheme)
{
    ApplyPanelScheme_1404C98C0(self, scheme);
    self->font = scheme->methods->GetFont(scheme, "Default", self->methods->IsProportional(self));
    self->underline = scheme->methods->GetFont(scheme, "DefaultUnderline", self->methods->IsProportional(self));
    Color color;
    self->methods->SetFgColor(self, *self->methods->GetColor(self, &color, "RichText.TextColor", scheme));
    self->methods->SetBgColor(self, *self->methods->GetColor(self, &color, "RichText.BgColor", scheme));
    self->selectionFg = *self->methods->GetColorOrDefault(self, &color, "RichText.SelectedTextColor", self->fg, scheme);
    self->selectionBg = *self->methods->GetColor(self, &color, "RichText.SelectedBgColor", scheme);
    if (strlen(scheme->methods->GetResourceString(scheme, "RichText.InsetX")))
    {
        self->methods->SetInset(self, ParseInt_1411ADD80(scheme->methods->GetResourceString(scheme, "RichText.InsetX")),
            ParseInt_1411ADD80(scheme->methods->GetResourceString(scheme, "RichText.InsetY")));
    }
}
} // namespace src_u13

// --- Merged from ui2_rich_text_destroy.cpp ---
namespace src_u14 {
// Source Engine vgui: DestroyRichText implementation.

namespace
{
struct Vector
{
    BufferCleanup::Buffer storage;
    int count;

    FORCEINLINE void Destroy()
    {
        count = 0;
        BufferCleanup::Purge(storage);
        BufferCleanup::Purge(storage);
    }
};

struct ScrollBar
{
    struct Methods
    {
        void* reserved[37];
        void (*Delete)(ScrollBar*, unsigned);
    }* methods;
};

struct RichText
{
    void** methods;
    byte panel[0x288];
    Vector text;
    Vector lineBreaks;
    Vector formats;
    byte settings[0x68];
    Vector links;
    byte state[0x18];
    ScrollBar* scrollbar;
    void* scratch;
};

extern "C" void* g_RichTextMethods_141387828[];
extern "C" void DestroyPanel_1404C3050(void*);
}

// @decomp va=0x1404da920 symbol=DestroyRichText_1404DA920 status=cleaned name=DestroyRichText subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void DestroyRichText_1404DA920(RichText* self)
{
    void* scratch = self->scratch;
    self->methods = g_RichTextMethods_141387828;
    auto* allocator = BufferCleanup::g_pMemAlloc;
    if (!allocator)
    {
        allocator = BufferCleanup::CreateGlobalMemAlloc();
        BufferCleanup::g_pMemAlloc = allocator;
    }
    allocator->Free(scratch);
    if (self->scrollbar)
        self->scrollbar->methods->Delete(self->scrollbar, 1);

    self->links.Destroy();
    self->formats.Destroy();
    self->lineBreaks.Destroy();
    self->text.Destroy();
    DestroyPanel_1404C3050(self);
}
} // namespace src_u14

// --- Merged from ui2_rich_text_format.cpp ---
namespace src_u15 {
// Source Engine vgui: vgui::RichTextCommon::SetTextColor, vgui::RichTextCommon::SetTextIndent, and vgui::RichTextCommon::ResetFormatAtOffset helpers.

namespace
{
struct Format
{
    u32 color;
    int indent;
    int fields[4];
    int position;
};

struct RichText
{
    struct Methods
    {
        void* reserved[278];
        bool (*CanEdit)(RichText*);
        void* others[18];
        int (*FindTextLine)(RichText*, int);
    }* methods;
    byte start[0xd8];
    u32 foreground;
    byte reserved[0x1c4];
    int position;
    byte beforeFormats[0x24];
    struct Formats
    {
        Format* entries;
        s64 capacity;
        s64 growSize;
        int count;
    } formats;
    byte other[0x1c];
    int selection;
    byte selectionState[0x40];
    bool hasSelection;
    byte beforeLine[0x27];
    int line;
    byte beforePending[0x24];
    bool pending;
    byte beforeWorking[0xb];
    u32 currentColor;
    int currentIndent;
    bool transient;
    byte pad[3];
    int format;
};

extern "C" int AppendRichTextFormat_1404E1AF0(RichText::Formats*, const Format*);
extern "C" int FindRichTextFormat_1404DC3A0(RichText*, int);
}

// @decomp va=0x1404dc460 symbol=RichTextCommon_1404DC460 status=cleaned name=vgui::RichTextCommon::SetTextColor subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RichTextCommon_1404DC460(RichText* text, u32 color)
{
    Format& last = (text->formats.entries + text->formats.count)[-1];
    if (last.color == color)
        return;
    const int position = text->position;
    if (last.position == position)
        last.color = color;
    else
    {
        Format format = last;
        format.position = position;
        format.color = color;
        AppendRichTextFormat_1404E1AF0(&text->formats, &format);
    }
}

// @decomp va=0x1404dc6e0 symbol=RichTextCommon_1404DC6E0 status=cleaned name=vgui::RichTextCommon::SetTextIndent subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RichTextCommon_1404DC6E0(RichText* text, int indent)
{
    if (indent < 0)
        indent = 0;
    else if (indent > 255)
        indent = 255;
    Format& last = (text->formats.entries + text->formats.count)[-1];
    if (last.indent == indent)
        return;
    const int position = text->position;
    if (last.position == position)
        last.indent = indent;
    else
    {
        Format format = last;
        format.position = position;
        format.indent = indent;
        AppendRichTextFormat_1404E1AF0(&text->formats, &format);
    }
}

// @decomp va=0x1404dc2f0 symbol=RichTextCommon_1404DC2F0 status=cleaned name=vgui::RichTextCommon::ResetFormatAtOffset subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RichTextCommon_1404DC2F0(RichText* text, int offset)
{
    if (!text->methods->CanEdit(text))
        return;
    text->currentColor = text->foreground;
    text->selection = 0;
    text->hasSelection = false;
    text->line = text->methods->FindTextLine(text, offset);
    text->format = FindRichTextFormat_1404DC3A0(text, offset);
    text->currentColor = text->formats.entries[text->format].color;
    _ReadWriteBarrier();
    text->currentIndent = text->formats.entries[text->format].indent;
    text->transient = false;
    text->pending = false;
}
} // namespace src_u15

// --- Merged from ui2_rich_text_utf8.cpp ---
namespace src_u16 {
// Source Engine vgui: vgui::RichTextCommon::GetRichTextUtf8 implementation.

namespace
{
struct RichText
{
    struct Methods
    {
        void* reserved[242];
        void (*GetWideText)(RichText*, int, wchar_t*, int);
    }* methods;
};
extern "C" __declspec(dllimport) int WideCharToMultiByte(unsigned, unsigned, const wchar_t*, int, char*, int, const char*, int*);
}

// @decomp va=0x1404ded50 symbol=GetRichTextUtf8_1404DED50 status=cleaned name=vgui::RichTextCommon::GetRichTextUtf8 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void GetRichTextUtf8_1404DED50(RichText* self, int start, char* output, int capacity)
{
    wchar_t wide[4096];
    const s64 size = capacity;
    self->methods->GetWideText(self, start, wide, sizeof(wide));
    if (size > 0)
        output[0] = 0;
    WideCharToMultiByte(65001, 0, wide, -1, output, capacity, nullptr, nullptr);
    if (size > 0)
        output[size - 1] = 0;
}
} // namespace src_u16

// --- Merged from ui2_rich_text_word_navigation.cpp ---
namespace src_u17 {
// Source Engine vgui: vgui::RichTextCommon::MoveCursorNextWord and vgui::RichTextCommon::MoveCursorPrevWord helpers.

namespace
{
struct RichText
{
    struct Methods
    {
        void* reserved[5];
        void (*Repaint)(RichText*);
    }* methods;
    byte reserved[0x288];
    const wchar_t* text;
    s64 capacity;
    s64 growSize;
    int length;
    byte state[0x50];
    int cursor;
};
extern "C" int IsSpace_1411BBE04(wchar_t);
}

// @decomp va=0x1404de220 symbol=RichTextCommon_1404DE220 status=cleaned name=vgui::RichTextCommon::MoveCursorNextWord subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RichTextCommon_1404DE220(RichText* text)
{
    while (++text->cursor < text->length)
        if (IsSpace_1411BBE04(text->text[text->cursor]))
            break;
    while (++text->cursor < text->length)
        if (!IsSpace_1411BBE04(text->text[text->cursor]))
            break;
    if (text->cursor > text->length)
        text->cursor = text->length;
    text->methods->Repaint(text);
}

// @decomp va=0x1404de2e0 symbol=RichTextCommon_1404DE2E0 status=cleaned name=vgui::RichTextCommon::MoveCursorPrevWord subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RichTextCommon_1404DE2E0(RichText* text)
{
    if (text->cursor < 1)
        return;
    while (--text->cursor >= 0)
        if (!IsSpace_1411BBE04(text->text[text->cursor]))
            break;
    while (--text->cursor >= 0)
        if (IsSpace_1411BBE04(text->text[text->cursor]))
            break;
    ++text->cursor;
    text->methods->Repaint(text);
}
} // namespace src_u17

// --- Merged from ui2_rotating_progress_factory.cpp ---
namespace src_u18 {
// Source Engine vgui: RotatingProgressBar_Create implementation.

namespace
{
struct Panel
{
    void** methods;
    byte reserved[0x60];
    void* handle;
    byte baseData[0x28];
    int flags;
    byte progressData[0x208];
    int textureId;
    char* textureName;
    u64 nameCapacity;
    int nameLength;
    float speed;
    byte tail[0x20];
};
static_assert(sizeof(Panel) == 0x2e0, "Rotating progress bar size");

struct VGui
{
    struct Methods
    {
        void* reserved[21];
        void (*AddTickSignal)(VGui*, void*, int);
    }* methods;
};
extern "C" VGui* g_VGui_14D40B3C0;

extern "C" void InitProgressBar_1404D7C00(Panel*, Panel*, const char*);

using Factory = void* (*)();

struct Messages
{
    byte reserved[0x28];
    Messages* base;
    Factory factory;
};
extern "C" void* GetMessages_1404D4770();
extern "C" Messages* FindMessages_1404D4190(void*, const char*);

struct Animations
{
    byte reserved[0x20];
    Animations* base;
    Factory factory;
};
extern "C" void* GetAnimations_140489E10();
extern "C" Animations* FindAnimations_140489AF0(void*, const char*);

struct Variables
{
    byte reserved[0x28];
    Variables* base;
    byte pad[0x40];
    Factory factory;
};
extern "C" void* GetVariables_1404D4800();
extern "C" Variables* FindVariables_1404D4540(void*, const char*);

struct Allocator
{
    struct Methods
    {
        void* first;
        void* (*Allocate)(Allocator*, size_t);
    }* methods;
};
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();
extern "C" void* g_RotatingProgressBarMethods_141388BD0[];
extern "C" void* CreateRotatingProgressBar_1404E1E00();
static bool g_MessagesRegistered_1696CCAF9;
static bool g_AnimationsRegistered_1696CCAFA;
static bool g_VariablesRegistered_1696CCAF8;
}

// @decomp va=0x1404e1e10 symbol=RotatingProgressBar_Create_1404E1E10 status=cleaned name=RotatingProgressBar_Create subsys=vgui_and_input
extern "C" DECOMP_NOINLINE Panel* RotatingProgressBar_Create_1404E1E10()
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = CreateAllocator_140462930();
    Panel* self = static_cast<Panel*>(g_Allocator_14D40B538->methods->Allocate(g_Allocator_14D40B538, 0x2e0));
    if (self)
    {
        InitProgressBar_1404D7C00(self, nullptr, nullptr);
        self->methods = g_RotatingProgressBarMethods_141388BD0;

        if (!g_MessagesRegistered_1696CCAF9)
        {
            g_MessagesRegistered_1696CCAF9 = true;
            auto entry = FindMessages_1404D4190(GetMessages_1404D4770(), "RotatingProgressBar");
            entry->factory = CreateRotatingProgressBar_1404E1E00;
            entry->base = FindMessages_1404D4190(GetMessages_1404D4770(), "ProgressBar");
        }

        if (!g_AnimationsRegistered_1696CCAFA)
        {
            g_AnimationsRegistered_1696CCAFA = true;
            auto entry = FindAnimations_140489AF0(GetAnimations_140489E10(), "RotatingProgressBar");
            entry->factory = CreateRotatingProgressBar_1404E1E00;
            entry->base = FindAnimations_140489AF0(GetAnimations_140489E10(), "ProgressBar");
        }

        if (!g_VariablesRegistered_1696CCAF8)
        {
            g_VariablesRegistered_1696CCAF8 = true;
            auto entry = FindVariables_1404D4540(GetVariables_1404D4800(), "RotatingProgressBar");
            entry->factory = CreateRotatingProgressBar_1404E1E00;
            entry->base = FindVariables_1404D4540(GetVariables_1404D4800(), "ProgressBar");
        }

        VGui* gui = g_VGui_14D40B3C0;
        void* handle = self->handle;
        self->nameCapacity = 0;
        self->nameLength = 0;
        self->textureId = -1;
        self->textureName = nullptr;
        self->speed = 30.0f;
        gui->methods->AddTickSignal(gui, handle, 30);
        self->flags &= ~4;
        return self;
    }
    return nullptr;
}
} // namespace src_u18

// --- Merged from ui2_scalable_image_factory.cpp ---
namespace src_u19 {
// Source Engine vgui: ScalableImagePanel_Create implementation.

namespace
{
#pragma pack(push, 4)
struct Panel
{
    void** methods;
    byte baseData[0x274];
    u64 segments[2];
    int textureId;
    byte gap[8];
    const char* textureName;
    u64 textureNameLength;
    int tint;
    byte padding[4];
};
#pragma pack(pop)
static_assert(sizeof(Panel) == 0x2b0, "Scalable image panel size");

struct Surface
{
    struct Methods
    {
        void* reserved[52];
        int (*CreateTextureId)(Surface*, bool);
    }* methods;
};
extern "C" Surface* g_Surface_14D40B3B0;

extern "C" void Panel_Init_1404C1920(Panel*, Panel*, const char*);

using Factory = void* (*)();

struct Messages
{
    byte reserved[0x28];
    Messages* base;
    Factory factory;
};
extern "C" void* GetMessages_1404D4770();
extern "C" Messages* FindMessages_1404D4190(void*, const char*);

struct Animations
{
    byte reserved[0x20];
    Animations* base;
    Factory factory;
};
extern "C" void* GetAnimations_140489E10();
extern "C" Animations* FindAnimations_140489AF0(void*, const char*);

struct Variables
{
    byte reserved[0x28];
    Variables* base;
    byte pad[0x40];
    Factory factory;
};
extern "C" void* GetVariables_1404D4800();
extern "C" Variables* FindVariables_1404D4540(void*, const char*);

struct Allocator
{
    struct Methods
    {
        void* first;
        void* (*Allocate)(Allocator*, size_t);
    }* methods;
};
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();
extern "C" void* g_ScalableImagePanelMethods_141389458[];
extern "C" void* CreateScalableImagePanel_1404E28A0();
static bool g_MessagesRegistered_1696CCAFD;
static bool g_AnimationsRegistered_1696CCAFC;
static bool g_VariablesRegistered_1696CCAFB;
}

// @decomp va=0x1404e28b0 symbol=ScalableImagePanel_Create_1404E28B0 status=cleaned name=ScalableImagePanel_Create subsys=vgui_and_input
extern "C" DECOMP_NOINLINE Panel* ScalableImagePanel_Create_1404E28B0()
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = CreateAllocator_140462930();
    Panel* self = static_cast<Panel*>(g_Allocator_14D40B538->methods->Allocate(g_Allocator_14D40B538, 0x2b0));
    if (self)
    {
        Panel_Init_1404C1920(self, nullptr, nullptr);
        self->methods = g_ScalableImagePanelMethods_141389458;

        if (!g_MessagesRegistered_1696CCAFD)
        {
            g_MessagesRegistered_1696CCAFD = true;
            auto entry = FindMessages_1404D4190(GetMessages_1404D4770(), "ScalableImagePanel");
            entry->factory = CreateScalableImagePanel_1404E28A0;
            entry->base = FindMessages_1404D4190(GetMessages_1404D4770(), "Panel");
        }

        if (!g_AnimationsRegistered_1696CCAFC)
        {
            g_AnimationsRegistered_1696CCAFC = true;
            auto entry = FindAnimations_140489AF0(GetAnimations_140489E10(), "ScalableImagePanel");
            entry->factory = CreateScalableImagePanel_1404E28A0;
            entry->base = FindAnimations_140489AF0(GetAnimations_140489E10(), "Panel");
        }

        if (!g_VariablesRegistered_1696CCAFB)
        {
            g_VariablesRegistered_1696CCAFB = true;
            auto entry = FindVariables_1404D4540(GetVariables_1404D4800(), "ScalableImagePanel");
            entry->factory = CreateScalableImagePanel_1404E28A0;
            entry->base = FindVariables_1404D4540(GetVariables_1404D4800(), "Panel");
        }

        Surface* surface = g_Surface_14D40B3B0;
        self->segments[0] = 0;
        self->segments[1] = 0;
        self->textureName = nullptr;
        self->textureNameLength = 0;
        const volatile int white = -1;
        self->tint = white;
        self->textureId = surface->methods->CreateTextureId(surface, false);
        return self;
    }
    return nullptr;
}
} // namespace src_u19

// --- Merged from ui2_scalable_image_layout.cpp ---
namespace src_u20 {
// Source Engine vgui: vgui::ScalableImagePanel::LayoutScalableImage implementation.

namespace
{
struct Surface
{
    struct Methods
    {
        void* reserved[40];
        void (*SetTextureFile)(Surface*, int, const char*, int, bool);
        void* options[3];
        void (*GetTextureSize)(Surface*, int, int*, int*);
    }* methods;
};
extern "C" Surface* g_Surface_14D40B3B0;

struct Panel
{
    byte base[0x27c];
    int verticalInset;
    int horizontalInset;
    int extraInsets[2];
    int textureId;
    float uInset;
    float vInset;
    const char* textureName;
};
}

// @decomp va=0x1404e3390 symbol=LayoutScalableImage_1404E3390 status=cleaned name=vgui::ScalableImagePanel::LayoutScalableImage subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void LayoutScalableImage_1404E3390(Panel* panel)
{
    if (panel->textureName)
        g_Surface_14D40B3B0->methods->SetTextureFile(g_Surface_14D40B3B0, panel->textureId, panel->textureName, 1, false);
    int width, height;
    g_Surface_14D40B3B0->methods->GetTextureSize(g_Surface_14D40B3B0, panel->textureId, &width, &height);
    panel->uInset = width > 0 ? static_cast<float>(panel->horizontalInset) / static_cast<float>(width) : 0.0f;
    panel->vInset = height > 0 ? static_cast<float>(panel->verticalInset) / static_cast<float>(height) : 0.0f;
}
} // namespace src_u20

// --- Merged from ui2_scheme_entry_compare.cpp ---
namespace src_u21 {
// Source Engine vgui: CompareSchemeEntries implementation.

namespace
{
struct StringEntry
{
    byte reserved[16];
    const char* value;
};
extern "C" const char* g_EmptyString_14D410970;
extern "C" int Q_stricmp_140466D30(const char*, const char*);
}

// @decomp va=0x140522c20 symbol=CompareSchemeEntries_140522C20 status=cleaned name=CompareSchemeEntries subsys=vgui_and_input
extern "C" DECOMP_NOINLINE bool CompareSchemeEntries_140522C20(StringEntry* const* lhs, StringEntry* const* rhs)
{
    StringEntry* left = *lhs;
    StringEntry* right = *rhs;
    const char* leftName;
    if (left)
    {
        leftName = left->value;
        if (!right)
            return Q_stricmp_140466D30(leftName, g_EmptyString_14D410970) > 0;
    }
    else
        leftName = g_EmptyString_14D410970;
    return Q_stricmp_140466D30(leftName, right->value) > 0;
}
} // namespace src_u21

// --- Merged from ui2_scheme_lookup.cpp ---
namespace src_u22 {
// Source Engine vgui: CSchemeManager::IsDefaultSchemeLoaded implementation.

namespace VGuiSchemes
{
struct Scheme
{
    struct Methods
    {
        void* reserved[6];
        const char* (*GetName)(Scheme*);
    }* methods;
};
struct Manager
{
    void** methods;
    Scheme** schemes;
    byte storage[16];
    int count;
};
static FORCEINLINE int Compare(const char* left, const char* right)
{
    auto* a = reinterpret_cast<const byte*>(left);
    auto* b = reinterpret_cast<const byte*>(right);
    for (;;)
    {
        int x = *a++;
        int y = *b++;
        if (x == y)
        {
            if (!x) return 0;
        }
        else
        {
            if (!y) return x - y;
            if (x >= 'A' && x <= 'Z') x += 32;
            if (y >= 'A' && y <= 'Z') y += 32;
            if (x != y) return x - y;
        }

        x = *a++;
        y = *b++;
        if (x == y)
        {
            if (!x) return 0;
        }
        else
        {
            if (!y) return x - y;
            if (x >= 'A' && x <= 'Z') x += 32;
            if (y >= 'A' && y <= 'Z') y += 32;
            if (x != y) return x - y;
        }
    }
}
}
using namespace VGuiSchemes;

// @decomp va=0x1405234f0 symbol=FindSchemeIndex_1405234F0 status=cleaned name=CSchemeManager::IsDefaultSchemeLoaded subsys=vgui_and_input
extern "C" DECOMP_NOINLINE int FindSchemeIndex_1405234F0(const Manager* manager, const char* name)
{
    for (int index = 1; index < manager->count; ++index)
    {
        Scheme* scheme = manager->schemes[index];
        if (!Compare(name, scheme->methods->GetName(scheme)))
            return index;
    }
    return 1;
}
} // namespace src_u22

// --- Merged from ui2_scrollbar_step.cpp ---
namespace src_u23 {
// Source Engine vgui: vgui::ScrollBar::ScrollBarStep implementation.

namespace
{
struct ScrollSlider
{
    struct Methods
    {
        void* reserved[239];
        void (*SetValue)(ScrollSlider*, int);
        int (*GetValue)(ScrollSlider*);
    }* methods;
};

struct ScrollBar
{
    struct Methods
    {
        void* reserved[255];
        void (*NotifyValueChanged)(ScrollBar*, int);
    }* methods;
    byte panel[0x288];
    ScrollSlider* slider;
    int step;
    byte rangeData[4];
    bool scrollEnabled;
};
}

// @decomp va=0x1404e4aa0 symbol=ScrollBarStep_1404E4AA0 status=cleaned name=vgui::ScrollBar::ScrollBarStep subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void ScrollBarStep_1404E4AA0(ScrollBar* bar, int steps)
{
    if (bar->scrollEnabled)
    {
        const int value = bar->slider->methods->GetValue(bar->slider) + bar->step * steps;
        bar->slider->methods->SetValue(bar->slider, value);
        bar->methods->NotifyValueChanged(bar, value);
    }
}
} // namespace src_u23
