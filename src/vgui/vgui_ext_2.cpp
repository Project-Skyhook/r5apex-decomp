// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include "tier1/utl_buffer_purge.h"
#include <string.h>
#include <intrin.h>

// --- Merged from ui1_label_init.cpp ---
namespace src_u0 {
// Source Engine vgui: vgui::Label::Init implementation.

namespace
{
#pragma pack(push, 1)
struct Label
{
    struct Methods
    {
        void* slots[77];
        void (*SetMouseInputEnabled)(Label*, bool);
    }* volatile methods;
    byte reserved0[0x278];
    int alignment;
    byte reserved1[0x2c];
    void* imageOverrides;
    u32 disabledColor1;
    u32 disabledColor2;
    byte reserved2[8];
    int imageInset;
    byte reserved3[4];
    s64 volatile imageHandle;
    u64 imageCapacity, imageGrowSize, imageCount, imageCache;
    byte reserved4;
    u16 textFlags;
    u32 layoutFlags;
    byte reserved5;
    u16 layoutMode;
    byte reserved6[2];
    int initialLayout;
    void* imageCallback;
    void* callbackData;
};
#pragma pack(pop)
extern "C" void SetColorVariable_140496CA0(Label*, u32*, const char*);
}

// @decomp va=0x1404ab2c0 symbol=Label_Init_1404AB2C0 status=cleaned name=vgui::Label::Init subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Label_Init_1404AB2C0(Label* label)
{
    label->alignment = 3;
    label->imageInset = 0;
    label->imageOverrides = nullptr;
    label->imageCache = 0;
    label->imageHandle = -1;
    auto methods = label->methods;
    label->imageCapacity = 0;
    label->imageGrowSize = 0;
    label->imageCount = 0;
    label->layoutFlags = 0;
    label->textFlags = 0;
    label->imageCallback = nullptr;
    label->callbackData = nullptr;
    methods->SetMouseInputEnabled(label, false);
    label->layoutMode = 0;
    label->initialLayout = 0;
    SetColorVariable_140496CA0(label, &label->disabledColor1, "disabledFgColor1_override");
    SetColorVariable_140496CA0(label, &label->disabledColor2, "disabledFgColor2_override");
}
} // namespace src_u0

// --- Merged from ui1_label_resize_contents.cpp ---
namespace src_u1 {
// Source Engine vgui: Label_ResizeToText implementation.

namespace
{
struct Image
{
    struct Methods
    {
        void* slots[2];
        void (*GetSize)(Image*, int&, int&);
        void (*GetContentSize)(Image*, int&, int&);
        void (*SetSize)(Image*, int, int);
    }* methods;
};

struct Label
{
    struct Methods
    {
        void* (*Handle)(Label*);
        void* slots[240];
        void (*GetContentSize)(Label*, int&, int&);
    }* methods;
    byte reserved[0x280];
    Image* textImage;
    byte reserved2[0x6a];
    bool resizeWidth;
    byte reserved3;
    bool resizeHeight;
};

struct PanelManager
{
    struct Methods
    {
        void* slots[11];
        void (*SetSize)(PanelManager*, void*, int, int);
        void (*GetSize)(PanelManager*, void*, int&, int&);
    }* methods;
};

extern "C" PanelManager* g_PanelManager_14D40B358;

static FORCEINLINE void GetSize(Label* label, int& width, int& height)
{
    auto manager = g_PanelManager_14D40B358;
    auto methods = manager->methods;
    methods->GetSize(manager, label->methods->Handle(label), width, height);
}

static FORCEINLINE void SetSize(Label* label, const int& width, const int& height)
{
    auto manager = g_PanelManager_14D40B358;
    auto methods = manager->methods;
    const int h = height;
    const int w = width;
    methods->SetSize(manager, label->methods->Handle(label), w, h);
}
}

// @decomp va=0x1404ae230 symbol=Label_ResizeToText_1404AE230 status=cleaned name=Label_ResizeToText subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Label_ResizeToText_1404AE230(Label* label)
{
    if (label->resizeWidth)
    {
        int panelHeight, contentWidth, contentHeight, panelWidth;
        label->methods->GetContentSize(label, contentWidth, contentHeight);
        GetSize(label, panelWidth, panelHeight);
        SetSize(label, contentWidth, panelHeight);
    }
    if (label->resizeHeight)
    {
        int contentHeight, panelWidth, contentWidth, panelHeight;
        label->methods->GetContentSize(label, contentWidth, contentHeight);
        GetSize(label, panelWidth, panelHeight);
        SetSize(label, panelWidth, contentHeight);
    }
    if (label->resizeWidth || label->resizeHeight)
    {
        int imageWidth, imageHeight, contentWidth, contentHeight;
        auto image = label->textImage;
        image->methods->GetSize(image, imageWidth, imageHeight);
        image = label->textImage;
        image->methods->GetContentSize(image, contentWidth, contentHeight);
        image = label->textImage;
        image->methods->SetSize(image, label->resizeWidth ? imageWidth : contentWidth,
            label->resizeHeight ? imageHeight : contentHeight);
    }
    label->resizeWidth = false;
    label->resizeHeight = false;
}
} // namespace src_u1

// --- Merged from ui1_label_wide_text.cpp ---
namespace src_u2 {
// Source Engine vgui: Label_SetWideText implementation.

namespace
{
struct TextImage
{
    byte reserved[0x20];
    const wchar_t* text;
};
struct Label
{
    struct Methods
    {
        void* slots0[5];
        void (*OnTextChanged)(Label*);
        void* slots1[66];
        void (*InvalidateLayout)(Label*, bool, bool);
        void* slots2[183];
        void (*SetTextIndex)(Label*, u16);
        void* slots3[15];
        u16 (*InternText)(Label*, const wchar_t*);
    }* methods;
    byte reserved1[0x280];
    TextImage* image;
    byte reserved2[0x69];
    bool baseX, currentX, baseY, currentY;
    byte reserved3[0xb];
    void (*callback)(Label*, TextImage*, void*);
    void* context;
};
extern "C" void SetTextImage_1404FEF80(TextImage*, const wchar_t*, bool, void*, void*);
}

// @decomp va=0x1404ab7f0 symbol=Label_SetWideText_1404AB7F0 status=cleaned name=Label_SetWideText subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Label_SetWideText_1404AB7F0(Label* label, const wchar_t* text, bool format)
{
    label->currentX = label->baseX;
    label->currentY = label->baseY;
    if (text)
    {
        auto current = label->image->text;
        if (current)
        {
            auto requested = text;
            while (*requested == *current)
            {
                if (!*requested)
                    return;
                ++requested;
                ++current;
            }
        }
    }

    SetTextImage_1404FEF80(label->image, text, format, nullptr, nullptr);
    auto methods = label->methods;
    methods->SetTextIndex(label, methods->InternText(label, text));
    label->methods->InvalidateLayout(label, false, false);
    label->methods->OnTextChanged(label);
    if (label->callback)
        label->callback(label, label->image, label->context);
}
} // namespace src_u2

// --- Merged from ui1_list_panel_apply_settings.cpp ---
namespace src_u3 {
// Source Engine vgui: vgui::ListPanel::ApplySettings implementation.

namespace
{
struct KeyValues
{
    byte reserved[8];
    const char* text;
    const wchar_t* wideText;
    union
    {
        int integer;
        float real;
    } value;
    byte reserved2[0xc];
    signed char type;
};

struct ListPanel
{
    struct Methods
    {
        void* slots0[26];
        int (*GetScheme)(ListPanel*);
        bool (*IsProportional)(ListPanel*);
        void* slots1[215];
        void (*SetHeaderHeight)(ListPanel*, int);
        void* slots2[36];
        void (*SetFont)(ListPanel*, u32);
    }* methods;
    byte reserved[0x37d];
    byte flags;
    byte reserved2[6];
    int rowHeight;
};
struct Surface
{
    struct Methods
    {
        void* slots[88];
        int (*GetFontTall)(Surface*, u32);
    }* methods;
};
extern "C" Surface* g_Surface_14D40B3B0;

struct Scheme
{
    struct Methods
    {
        void* slots[3];
        u32 (*GetFont)(Scheme*, const char*, bool);
    }* methods;
};

struct SchemeManager
{
    struct Methods
    {
        void* slots[9];
        Scheme* (*GetScheme)(SchemeManager*, int);
    }* methods;
};

extern "C" SchemeManager* g_SchemeManager_14D40B3A8;
extern "C" void PanelSettings_1404CA510(ListPanel*, KeyValues*);
extern "C" const char* GetString_140474AE0(KeyValues*, const char*, const char*);
extern "C" KeyValues* FindKey_1404744E0(KeyValues*, const char*, bool);
extern "C" int ParseInteger_1411ADD80(const char*);
extern "C" int ParseWideInteger_1411ADD54(const wchar_t*);

static FORCEINLINE int ReadInt(KeyValues* value)
{
    switch (value->type)
    {
        case 1:
            return ParseInteger_1411ADD80(value->text);
        case 3:
            return static_cast<int>(value->value.real);
        case 5:
            return ParseWideInteger_1411ADD54(value->wideText);
        case 7:
            return 0;
        default:
            return value->value.integer;
    }
}
}

// @decomp va=0x1404b5a50 symbol=ListPanel_ApplySettings_1404B5A50 status=cleaned name=vgui::ListPanel::ApplySettings subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void ListPanel_ApplySettings_1404B5A50(ListPanel* panel, KeyValues* settings)
{
    PanelSettings_1404CA510(panel, settings);
    auto manager = g_SchemeManager_14D40B3A8;
    auto methods = manager->methods;
    auto scheme = methods->GetScheme(manager, panel->methods->GetScheme(panel));
    auto fontName = GetString_140474AE0(settings, "font", "");
    if (fontName && *fontName)
    {
        auto schemeMethods = scheme->methods;
        const u32 font = schemeMethods->GetFont(scheme, fontName, panel->methods->IsProportional(panel));
        panel->methods->SetFont(panel, font);
        auto surface = g_Surface_14D40B3B0;
        const int height = surface->methods->GetFontTall(surface, font);
        panel->methods->SetHeaderHeight(panel, height);
        panel->flags |= 1;
        panel->rowHeight = height + 2;
    }
    else
        panel->flags &= ~1;

    auto headerHeight = FindKey_1404744E0(settings, "headerHeight", false);
    if (headerHeight)
    {
        int height = ReadInt(headerHeight);
        if (height != 0)
            panel->methods->SetHeaderHeight(panel, height);
    }
    auto rowHeight = FindKey_1404744E0(settings, "rowHeight", false);
    if (rowHeight)
    {
        const int height = ReadInt(rowHeight);
        if (height != 0)
            panel->rowHeight = height;
    }
}
} // namespace src_u3

// --- Merged from ui1_list_panel_edit.cpp ---
namespace src_u4 {
// Source Engine vgui: vgui::ListPanel::IsEditing implementation.

namespace
{
struct ListPanel
{
    byte reserved[0x408];
    s64 editPanel;
};
struct VGui
{
    struct Methods
    {
        void* slots[19];
        void* (*ResolveHandle)(VGui*, s64);
    }* methods;
};
struct PanelManager
{
    struct Methods
    {
        void* slots[78];
        void* (*Resolve)(PanelManager*, void*, const char*);
    }* methods;
};
extern "C" VGui* g_VGui_14D40B3C0;
extern "C" PanelManager* g_PanelManager_14D40B358;
extern "C" char g_Module_167F4FAF0[];

static FORCEINLINE void* ResolveEditPanel(ListPanel* panel)
{
    auto handle = panel->editPanel;
    if (handle != -1)
    {
        auto resolved = g_VGui_14D40B3C0->methods->ResolveHandle(g_VGui_14D40B3C0, handle);
        if (resolved)
            return g_PanelManager_14D40B358->methods->Resolve(g_PanelManager_14D40B358, resolved, g_Module_167F4FAF0);
    }
    return nullptr;
}
}

// @decomp va=0x1404b6190 symbol=ListPanel_IsEditing_1404B6190 status=cleaned name=vgui::ListPanel::IsEditing subsys=vgui_and_input
extern "C" DECOMP_NOINLINE bool ListPanel_IsEditing_1404B6190(ListPanel* panel)
{
    return ResolveEditPanel(panel) != nullptr;
}
} // namespace src_u4

// --- Merged from ui1_list_panel_views.cpp ---
namespace src_u5 {
// Source Engine vgui: vgui::ListPanel::FindItemByUserData and vgui::ListPanel::ClearSelectionAndStopDrag helpers.

namespace
{
struct Item
{
    void* keyValues;
    u64 userData;
};

struct ItemNode
{
    Item* item;
    int previous;
    int next;
};

struct ColumnDrag
{
    struct Methods
    {
        void* reserved;
        void (*OnDragEvent)(ColumnDrag*, int);
    }* methods;
};

struct ListPanel
{
    struct Methods
    {
        void* slots0[276];
        int (*InvalidItemId)(ListPanel*);
        void* slots1[10];
        void (*ClearSelectedItems)(ListPanel*);
    }* methods;
    byte reserved[0x148];
    ColumnDrag* dragTargets[2];
    byte reserved1[0x198];
    ItemNode* items;
    byte reserved2[0x10];
    int firstItem;
};
}

// @decomp va=0x1404b0e60 symbol=ListPanel_FindItemByUserData_1404B0E60 status=cleaned name=vgui::ListPanel::FindItemByUserData subsys=vgui_and_input
extern "C" DECOMP_NOINLINE int ListPanel_FindItemByUserData_1404B0E60(ListPanel* panel, u64 userData)
{
    for (int item = panel->firstItem; item != -1; item = panel->items[item].next)
    {
        if (panel->items[item].item->userData == userData)
            return item;
    }
    return panel->methods->InvalidItemId(panel);
}

// @decomp va=0x1404b1a60 symbol=ListPanel_ClearSelectionAndStopDrag_1404B1A60 status=cleaned name=vgui::ListPanel::ClearSelectionAndStopDrag subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void ListPanel_ClearSelectionAndStopDrag_1404B1A60(ListPanel* panel)
{
    panel->methods->ClearSelectedItems(panel);
    auto targets = panel->dragTargets;
    auto remaining = sizeof(panel->dragTargets) / sizeof(panel->dragTargets[0]);
    do
    {
        auto target = *targets;
        if (target)
            target->methods->OnDragEvent(target, 3);
        ++targets;
    } while (--remaining);
}
} // namespace src_u5

// --- Merged from ui1_list_view_modifiers.cpp ---
namespace src_u6 {
// Source Engine vgui: ListView_SelectWithModifiers implementation.

namespace
{
struct Input
{
    struct Methods
    {
        void* slots[18];
        bool (*IsKeyDown)(Input*, int);
    }* methods;
};
struct ListItem
{
    struct Methods
    {
        void* slots[15];
        void (*RequestFocus)(ListItem*, int);
    }* methods;
};
struct ListView
{
    struct Methods
    {
        void* slots0[248];
        void (*OnItemSelected)(ListView*, int);
        void* slots1[8];
        void (*SelectItem)(ListView*, int);
    }* methods;
    byte reserved[0x280];
    u64* items;
    byte reserved2[0x88];
    int rangeEnd;
};
extern "C" Input* g_Input_14D40B3B8;
extern "C" void ToggleSelection_1404B9950(ListView*, int);
}

// @decomp va=0x1404b9e30 symbol=ListView_SelectWithModifiers_1404B9E30 status=cleaned name=ListView_SelectWithModifiers subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void ListView_SelectWithModifiers_1404B9E30(ListView* view, int index)
{
    if (g_Input_14D40B3B8->methods->IsKeyDown(g_Input_14D40B3B8, 0x4f) ||
        g_Input_14D40B3B8->methods->IsKeyDown(g_Input_14D40B3B8, 0x50))
        ToggleSelection_1404B9950(view, index);
    else if (g_Input_14D40B3B8->methods->IsKeyDown(g_Input_14D40B3B8, 0x53) ||
             g_Input_14D40B3B8->methods->IsKeyDown(g_Input_14D40B3B8, 0x54))
    {
        auto item = reinterpret_cast<ListItem*>(view->items[static_cast<ptrdiff_t>(index) * 2]);
        item->methods->RequestFocus(item, 0);
        view->rangeEnd = index;
    }
    else
        view->methods->SelectItem(view, index);
    view->methods->OnItemSelected(view, index);
}
} // namespace src_u6

// --- Merged from ui1_menu_bar_destroy.cpp ---
namespace src_u7 {
// Source Engine vgui: vgui::MenuBar::DeleteMenuBar implementation.

namespace
{
struct ButtonVector
{
    BufferCleanup::Buffer storage;
    int count;

    FORCEINLINE void Clear()
    {
        count = 0;
        BufferCleanup::Purge(storage);
        BufferCleanup::Purge(storage);
    }
};
struct MenuBar
{
    const void* methods;
    byte reserved[0x278];
    ButtonVector buttons;
    void* visibleMenu;
};
extern "C" char g_MenuBarMethods_14137EC10[];
extern "C" void DestroyPanel_1404C3050(void*);
extern "C" void Delete_14117FCF0(void*, size_t);
}

// @decomp va=0x1404bab10 symbol=DeleteMenuBar_1404BAB10 status=cleaned name=vgui::MenuBar::DeleteMenuBar subsys=vgui_and_input
extern "C" DECOMP_NOINLINE MenuBar* DeleteMenuBar_1404BAB10(MenuBar* menu, unsigned flags)
{
    menu->methods = g_MenuBarMethods_14137EC10;
    menu->buttons.Clear();
    DestroyPanel_1404C3050(menu);
    if (flags & 1)
        Delete_14117FCF0(menu, sizeof(*menu));
    return menu;
}
} // namespace src_u7

// --- Merged from ui1_menu_item_cursor.cpp ---
namespace src_u8 {
// Source Engine vgui: vgui::MenuItem::OnCursorEntered, vgui::MenuItem::OnCursorExited, vgui::MenuItem::PostKeyModeSet, and 4 more helpers.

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

struct ToggleButton
{
    struct Methods
    {
        void* slots0[56];
        void (*PostAction)(ToggleButton*, KeyValues*);
        void* slots1[230];
        bool (*IsSelected)(ToggleButton*);
    }* methods;
    byte reserved[0x4a0];
    bool originalValue;
};

struct ListPanel
{
    struct Methods
    {
        void* slots[56];
        void (*PostAction)(ListPanel*, KeyValues*);
    }* methods;
    byte reserved1[0x378];
    int focusRow;
    byte reserved2[0x24];
    int selectionCount;
    byte reserved3[4];
    int lastSelected;
};

struct HotkeyMap
{
    struct Methods
    {
        void* slots[5];
        void* (*FindTarget)(HotkeyMap*, u16);
    }* methods;
};
struct Frame
{
    struct Methods
    {
        void* slots0[43];
        void (*PostMessage)(Frame*, void*, KeyValues*, float);
        void* slots1[215];
        HotkeyMap* (*GetHotkeyMap)(Frame*);
    }* methods;
};

struct MenuItem
{
    struct Methods
    {
        void* (*Handle)(MenuItem*);
        void* slots[46];
        void* (*Parent)(MenuItem*);
    }* methods;
};
struct VGui
{
    struct Methods
    {
        void* slots[23];
        void (*PostMessage)(VGui*, void*, KeyValues*, void*, float);
    }* methods;
};
extern "C" VGui* g_VGui_14D40B3C0;
extern "C" void SetPointer_140475240(KeyValues*, const char*, void*);

static FORCEINLINE void PostCursorMessage(MenuItem* item, const char* name)
{
    auto message = new KeyValues(name);
    SetPointer_140475240(message, "VPanel", item->methods->Handle(item));
    auto vgui = g_VGui_14D40B3C0;
    auto methods = vgui->methods;
    methods->PostMessage(vgui, item->methods->Parent(item), message, nullptr, 0.0f);
}
}

// @decomp va=0x1404bcfa0 symbol=MenuItem_OnCursorEntered_1404BCFA0 status=cleaned name=vgui::MenuItem::OnCursorEntered subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void MenuItem_OnCursorEntered_1404BCFA0(MenuItem* item)
{
    PostCursorMessage(item, "CursorEnteredMenuItem");
}

// @decomp va=0x1404bd0b0 symbol=MenuItem_OnCursorExited_1404BD0B0 status=cleaned name=vgui::MenuItem::OnCursorExited subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void MenuItem_OnCursorExited_1404BD0B0(MenuItem* item)
{
    PostCursorMessage(item, "CursorExitedMenuItem");
}


// @decomp va=0x1404bd810 symbol=MenuItem_PostKeyModeSet_1404BD810 status=cleaned name=vgui::MenuItem::PostKeyModeSet subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void MenuItem_PostKeyModeSet_1404BD810(MenuItem* item)
{
    auto message = new KeyValues("KeyModeSet");
    auto vgui = g_VGui_14D40B3C0;
    auto methods = vgui->methods;
    auto sender = item->methods->Handle(item);
    auto parent = item->methods->Parent(item);
    methods->PostMessage(vgui, parent, message, sender, 0.0f);
}

// @decomp va=0x1404b1ab0 symbol=ListPanel_ClearSelection_1404B1AB0 status=cleaned name=vgui::ListPanel::ClearSelection subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void ListPanel_ClearSelection_1404B1AB0(ListPanel* panel)
{
    int previousCount = panel->selectionCount;
    panel->selectionCount = 0;
    if (previousCount > 0)
        panel->methods->PostAction(panel, new KeyValues("ItemDeselected"));
    panel->lastSelected = -1;
    panel->focusRow = -1;
}



// @decomp va=0x1404a7cf0 symbol=Frame_DispatchHotkey_1404A7CF0 status=cleaned name=Frame_DispatchHotkey subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Frame_DispatchHotkey_1404A7CF0(Frame* frame, u16 hotkey)
{
    auto map = frame->methods->GetHotkeyMap(frame);
    if (auto target = map->methods->FindTarget(map, hotkey))
    {
        auto message = new KeyValues("Hotkey");
        frame->methods->PostMessage(frame, target, message, 0.0f);
    }
}


// @decomp va=0x14049e100 symbol=CvarToggleCheckButton_NotifyModified_14049E100 status=cleaned name=CvarToggleCheckButton::NotifyModified subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void CvarToggleCheckButton_NotifyModified_14049E100(ToggleButton* button)
{
    if (button->methods->IsSelected(button) != button->originalValue)
        button->methods->PostAction(button, new KeyValues("ControlModified"));
}

// @decomp va=0x1404beba0 symbol=MessageBox_PostClose_1404BEBA0 status=cleaned name=vgui::GuiMessageBox::MessageBox_PostClose subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void MessageBox_PostClose_1404BEBA0(Frame* panel)
{
    panel->methods->PostMessage(panel, panel, new KeyValues("Close"), 0.0f);
}
} // namespace src_u8

// --- Merged from ui1_menu_item_destroy.cpp ---
namespace src_u9 {
// Source Engine vgui: vgui::MenuItem::DeleteMenuItem implementation.

namespace
{
struct Panel
{
    struct Methods
    {
        void* slots[37];
        void (*Release)(Panel*, unsigned);
    }* methods;
};
struct Image
{
    struct Methods
    {
        void* slots[6];
        void (*Release)(Image*, unsigned);
    }* methods;
};
struct MenuItem
{
    const void* methods;
    byte reserved1[0x468];
    Panel* subMenu;
    byte reserved2[8];
    Image* icon;
    Image* checkMark;
    byte reserved3[8];
    Image* extraImage;
    void* message;
};
struct KeySystem
{
    struct Methods
    {
        void* slots[2];
        void (*Free)(KeySystem*, void*);
    }* methods;
};
extern "C" char g_MenuItemMethods_14137FF08[];
extern "C" KeySystem g_KeySystem_141F105C0;
extern "C" void DestroyMessage_140473210(void*);
extern "C" void DestroyButton_1404979A0(MenuItem*);
extern "C" void Delete_14117FCF0(void*, size_t);
}

// @decomp va=0x1404bc910 symbol=DeleteMenuItem_1404BC910 status=cleaned name=vgui::MenuItem::DeleteMenuItem subsys=vgui_and_input
extern "C" DECOMP_NOINLINE MenuItem* DeleteMenuItem_1404BC910(MenuItem* item, unsigned flags)
{
    item->methods = g_MenuItemMethods_14137FF08;
    if (item->subMenu)
        item->subMenu->methods->Release(item->subMenu, 1);
    if (item->icon)
        item->icon->methods->Release(item->icon, 1);
    if (item->checkMark)
        item->checkMark->methods->Release(item->checkMark, 1);
    if (auto message = item->message)
    {
        DestroyMessage_140473210(message);
        g_KeySystem_141F105C0.methods->Free(&g_KeySystem_141F105C0, message);
    }
    if (item->extraImage)
        item->extraImage->methods->Release(item->extraImage, 1);
    DestroyButton_1404979A0(item);
    if (flags & 1)
        Delete_14117FCF0(item, sizeof(*item));
    return item;
}
} // namespace src_u9

// --- Merged from ui1_message_box_text.cpp ---
namespace src_u10 {
// Source Engine vgui: vgui::GuiMessageBox::MessageBox_SetText and vgui::GuiMessageBox::MessageBox_OnCommand helpers.

namespace
{
struct Label
{
    struct Methods
    {
        void* slots0[5];
        void (*OnTextChanged)(Label*);
        void* slots1[66];
        void (*InvalidateLayout)(Label*, bool, bool);
        void* slots2[183];
        void (*SetTextIndex)(Label*, u16);
        void* slots4[15];
        u16 (*SetWideText)(Label*, const wchar_t*);
        u16 (*SetNarrowText)(Label*, const char*);
        void* slotsAfterText[41];
        void (*SetAction)(Label*, void*);
    }* methods;
    byte reserved[0x280];
    void* image;
    byte reserved2[0x69];
    bool initialX, currentX, initialY, currentY;
};
struct MessageBox
{
    struct Methods
    {
        void* (*Handle)(MessageBox*);
        void* slots0[55];
        void (*PostAction)(MessageBox*, void*);
        void* slots1[15];
        void (*InvalidateLayout)(MessageBox*, bool, bool);
        void* slots2[242];
        void (*Close)(MessageBox*);
    }* methods;
    byte reserved[0x3b0];
    Label* label;
    byte reserved2[0x18];
    void* okAction;
    void* cancelAction;
    byte reserved3[8];
    byte messageFlags;
};
struct Localize
{
    struct Methods
    {
        void* slots[11];
        const wchar_t* (*Find)(Localize*, const char*);
    }* methods;
};
struct Input
{
    struct Methods
    {
        void* slots0[21];
        void* (*GetModalPanel)(Input*);
        void* slot;
        void (*ClearModalPanel)(Input*);
    }* methods;
};
extern "C" Input* g_Input_14D40B3B8;
extern "C" int Compare_140466D30(const char*, const char*);
extern "C" void* CopyAction_140475760(void*);
struct Item
{
    Label* label;
    int prev, next;
};
struct Menu
{
    byte reserved[0x298];
    Item* items;
    u32 capacity;
    byte pad[0x20];
    int last;
    byte padding[0x350 - 0x2c8];
    byte flags;
};
extern "C" void SetCommand_1404BD910(Label*, void*);
extern "C" Localize* g_Localize_14D40B388;
extern "C" void SetTextImage_1404FEE10(void*, const char*, const char**, int);
}

static FORCEINLINE void ApplyLabelText(Label* label, const char* text)
{
    SetTextImage_1404FEE10(label->image, text, nullptr, 0);
    auto methods = label->methods;
    u16 index;
    if (*text == '#')
    {
        auto translated = g_Localize_14D40B388->methods->Find(g_Localize_14D40B388, text);
        index = methods->SetWideText(label, translated);
    }
    else
        index = methods->SetNarrowText(label, text);
    methods->SetTextIndex(label, index);
    label->currentX = label->initialX;
    label->currentY = label->initialY;
    label->methods->InvalidateLayout(label, false, false);
    label->methods->OnTextChanged(label);
}

// @decomp va=0x14050d940 symbol=Menu_UpdateItem status=cleaned subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Menu_UpdateItem(Menu* menu, int id, const char* text, void* action, void* command)
{
    if (unsigned(id) < menu->capacity && id <= menu->last)
    {
        Item* items = menu->items;
        if (items[ptrdiff_t(id)].prev != id || items[ptrdiff_t(id)].next == id)
        {
            Label* label = menu->items[id].label;
            if (label)
            {
                ApplyLabelText(label, text);
                label->methods->SetAction(label, action);
                if (command)
                    SetCommand_1404BD910(label, command);
            }
        }
    }
    menu->flags |= 4;
}

// @decomp va=0x1404bec80 symbol=MessageBox_SetText_1404BEC80 status=cleaned name=vgui::GuiMessageBox::MessageBox_SetText subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void MessageBox_SetText_1404BEC80(MessageBox* element, const char* text)
{
    auto label = element->label;
    ApplyLabelText(label, text);
    element->methods->InvalidateLayout(element, false, false);
}



// @decomp va=0x1404be1b0 symbol=MessageBox_OnCommand_1404BE1B0 status=cleaned name=vgui::GuiMessageBox::MessageBox_OnCommand subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void MessageBox_OnCommand_1404BE1B0(MessageBox* box, const char* command)
{
    auto input = g_Input_14D40B3B8;
    auto modal = input->methods->GetModalPanel(input);
    if (modal == box->methods->Handle(box))
    {
        input = g_Input_14D40B3B8;
        input->methods->ClearModalPanel(input);
    }
    void* action;
    if (!Compare_140466D30(command, "OnOk"))
        action = box->okAction;
    else if (!Compare_140466D30(command, "OnCancel"))
        action = box->cancelAction;
    else
        action = nullptr;

    if (action)
    {
        auto methods = box->methods;
        methods->PostAction(box, CopyAction_140475760(action));
    }
    if (!(box->messageFlags & 1))
        box->methods->Close(box);
}
} // namespace src_u10

// --- Merged from ui1_panel_dispatch_large.cpp ---
namespace src_u11 {
// Source Engine vgui: SetText and SetState helpers.

namespace
{
struct Panel
{
    struct Methods
    {
        void* (*Handle)(Panel*);
        void* slots[23];
        const char* (*Name)(Panel*);
        void* slots2[18];
        void (*PostMessage)(Panel*, Panel*, void*, float);
    }* methods;
};

struct Manager
{
    struct Methods
    {
        void* slots[33];
        int (*Count)(Manager*, void*);
        void* (*Child)(Manager*, void*, int);
        void* slots2[43];
        Panel* (*Resolve)(Manager*, void*, const char*);
    }* methods;
};

struct KeySystem
{
    struct Methods
    {
        void* slot;
        void* (*Allocate)(KeySystem*, size_t);
    }* methods;
};

extern "C" Manager* g_Manager_14D40B358;
extern "C" KeySystem g_System_141F105C0;
extern "C" char g_Module_167F4FAF0[];
extern "C" int Compare_140466D30(const char*, const char*);
extern "C" void* SetString_140472E70(void*, const char*, const char*, const char*);
extern "C" void* SetInt_140472FB0(void*, const char*, const char*, int);

static FORCEINLINE Panel* Find(Panel* panel, const char* name)
{
    for (int i = 0; ; ++i)
    {
        auto manager = g_Manager_14D40B358;
        int count = manager ? manager->methods->Count(manager, panel->methods->Handle(panel)) : 0;
        if (i >= count)
            return nullptr;
        manager = g_Manager_14D40B358;
        auto methods = manager->methods;
        auto child = methods->Child(manager, panel->methods->Handle(panel), i);
        auto item = methods->Resolve(manager, child, g_Module_167F4FAF0);
        if (item && !Compare_140466D30(item->methods->Name(item), name))
            return item;
    }
}
}

// @decomp va=0x14049ff30 symbol=SetText_14049FF30 status=cleaned name=SetText subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void SetText_14049FF30(Panel* panel, const char* name, const char* value)
{
    Panel* item = Find(panel, name);
    if (!item)
        return;
    auto memory = g_System_141F105C0.methods->Allocate(&g_System_141F105C0, 0x50);
    auto message = memory ? SetString_140472E70(memory, "SetText", "text", value) : nullptr;
    panel->methods->PostMessage(panel, item, message, 0.0f);
}

// @decomp va=0x1404a0060 symbol=SetState_1404A0060 status=cleaned name=SetState subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void SetState_1404A0060(Panel* panel, const char* name, int value)
{
    Panel* item = Find(panel, name);
    if (!item)
        return;
    auto memory = g_System_141F105C0.methods->Allocate(&g_System_141F105C0, 0x50);
    auto message = memory ? SetInt_140472FB0(memory, "SetState", "state", value) : nullptr;
    panel->methods->PostMessage(panel, item, message, 0.0f);
}
} // namespace src_u11

// --- Merged from ui1_panel_dispatch_misc.cpp ---
namespace src_u12 {
// Source Engine vgui: Panel_GetParent, Panel_PostKeyTyped, vgui::MenuItem::CenterImage, and 2 more helpers.

namespace
{
struct Panel
{
    struct Methods
    {
        void* (*Handle)(Panel*);
    }* methods;
};
struct PanelManager
{
    struct Methods
    {
        void* slots0[11];
        void (*SetSize)(PanelManager*, void*, int, int);
        void* slotsA[27];
        void* (*GetParent)(PanelManager*, void*);
        void* slots1[38];
        Panel* (*Resolve)(PanelManager*, void*, const char*);
    }* methods;
};
struct KeySystem
{
    struct Methods
    {
        void* slot;
        void* (*Allocate)(KeySystem*, size_t);
    }* methods;
};
struct Image
{
    struct Methods
    {
        void* slots[2];
        void (*GetContentSize)(Image*, int*, int*);
        void (*GetSize)(Image*, int*, int*);
    }* methods;
};
struct MenuItem
{
    byte reserved[0x280];
    int alignment;
};
struct VGui
{
    struct Methods
    {
        void* slots[23];
        void (*PostMessage)(VGui*, void*, void*, void*, float);
    }* methods;
};
struct Label
{
    struct Methods
    {
        void* (*Handle)(Label*);
        void* slots[240];
        void (*GetContentSize)(Label*, int*, int*);
    }* methods;
};
extern "C" VGui* g_VGui_14D40B3C0;
extern "C" PanelManager* g_PanelManager_14D40B358;
extern "C" char g_Module_167F4FAF0[];
extern "C" KeySystem g_KeySystem_141F105C0;
extern "C" void* SetInt_140472FB0(void*, const char*, const char*, int);
extern "C" void PostPanelMessage_1404C4FB0(Panel*, void*);
}

// @decomp va=0x1404c3a80 symbol=Panel_GetParent_1404C3A80 status=cleaned name=Panel_GetParent subsys=vgui_and_input
extern "C" DECOMP_NOINLINE Panel* Panel_GetParent_1404C3A80(Panel* panel)
{
    auto manager = g_PanelManager_14D40B358;
    auto methods = manager->methods;
    auto handle = methods->GetParent(manager, panel->methods->Handle(panel));
    if (handle)
        return g_PanelManager_14D40B358->methods->Resolve(g_PanelManager_14D40B358, handle, g_Module_167F4FAF0);
    return nullptr;
}

// @decomp va=0x1404c7820 symbol=Panel_PostKeyTyped_1404C7820 status=cleaned name=Panel_PostKeyTyped subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Panel_PostKeyTyped_1404C7820(Panel* panel, u16 character)
{
    auto message = g_KeySystem_141F105C0.methods->Allocate(&g_KeySystem_141F105C0, 0x50);
    if (message)
        message = SetInt_140472FB0(message, "KeyTyped", "unichar", character);
    PostPanelMessage_1404C4FB0(panel, message);
}

// @decomp va=0x1404bdb50 symbol=MenuItem_CenterImage_1404BDB50 status=cleaned name=vgui::MenuItem::CenterImage subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void MenuItem_CenterImage_1404BDB50(MenuItem* item, int* x, int*, Image* image)
{
    if (item->alignment == 4)
    {
        int width, height, contentWidth, contentHeight;
        image->methods->GetSize(image, &width, &height);
        image->methods->GetContentSize(image, &contentWidth, &contentHeight);
        if (contentWidth < width)
            *x += (width - contentWidth) / 2;
    }
}



// @decomp va=0x1404cdaf0 symbol=Panel_PostMessage_1404CDAF0 status=cleaned name=Panel_PostMessage subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Panel_PostMessage_1404CDAF0(Panel* panel, void* target, void* message, float delay)
{
    auto vgui = g_VGui_14D40B3C0;
    auto methods = vgui->methods;
    methods->PostMessage(vgui, target, message, panel->methods->Handle(panel), delay);
}

// @decomp va=0x1404ac280 symbol=Label_SizeToContents_1404AC280 status=cleaned name=Label_SizeToContents subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Label_SizeToContents_1404AC280(Label* label)
{
    int height, width;
    label->methods->GetContentSize(label, &width, &height);
    auto manager = g_PanelManager_14D40B358;
    auto methods = manager->methods;
    int requestedHeight = height;
    int requestedWidth = width;
    methods->SetSize(manager, label->methods->Handle(label), requestedWidth, requestedHeight);
}
} // namespace src_u12

// --- Merged from ui1_panel_load_user_config.cpp ---
namespace src_u13 {
// Source Engine vgui: Panel_LoadUserConfig implementation.

namespace
{
struct Panel
{
    struct Methods
    {
        void* slots[98];
        void (*ApplyUserConfig)(Panel*, void*);
    }* methods;
    byte reserved[0x2b8];
    char* dialogName;
    int dialogId;
};
struct System
{
    struct Methods
    {
        void* slots[16];
        void* (*GetUserConfigFileData)(System*, const char*, int);
    }* methods;
};
struct MemAlloc
{
    struct Methods
    {
        void* slot;
        void* (*Allocate)(MemAlloc*, size_t);
        void* slots[3];
        void (*Free)(MemAlloc*, void*);
    }* methods;
};
extern "C" System* g_System_14D40B370;
extern "C" MemAlloc* g_MemAlloc_14D40B538;
extern "C" MemAlloc* GetMemAlloc_140462930();
extern "C" char* Strncpy_1411BD6D0(char*, const char*, size_t);

static FORCEINLINE MemAlloc* Allocator()
{
    auto allocator = g_MemAlloc_14D40B538;
    if (!allocator)
    {
        allocator = GetMemAlloc_140462930();
        g_MemAlloc_14D40B538 = allocator;
    }
    return allocator;
}
}

// @decomp va=0x14049f230 symbol=Panel_LoadUserConfig_14049F230 status=cleaned name=Panel_LoadUserConfig subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Panel_LoadUserConfig_14049F230(Panel* panel, const char* dialogName, int dialogId)
{
    auto config = g_System_14D40B370->methods->GetUserConfigFileData(g_System_14D40B370, dialogName, dialogId);
    auto oldName = panel->dialogName;
    auto allocator = Allocator();
    allocator->methods->Free(allocator, oldName);
    ptrdiff_t size = strlen(dialogName) + 1;
    allocator = Allocator();
    auto name = static_cast<char*>(allocator->methods->Allocate(allocator, size));
    panel->dialogName = name;
    Strncpy_1411BD6D0(name, dialogName, size);
    if (size > 0)
        name[size - 1] = 0;
    panel->dialogId = dialogId;
    if (config)
        panel->methods->ApplyUserConfig(panel, config);
}
} // namespace src_u13

// --- Merged from ui1_panel_user_config.cpp ---
namespace src_u14 {
// Source Engine vgui: ReadChildUserConfig, WriteChildUserConfig, Panel_FindChildByName, and Panel_SetValueRecursive helpers.

namespace
{
struct Panel
{
    struct Methods
    {
        void* (*Handle)(Panel*);
        void* slots[23];
        const char* (*GetName)(Panel*);
        void* slots2[73];
        void (*ReadUserConfig)(Panel*, void*);
        void (*WriteUserConfig)(Panel*, void*);
        bool (*HasUserConfig)(Panel*);
    }* methods;
};
struct PanelManager
{
    struct Methods
    {
        void* slots[33];
        int (*GetChildCount)(PanelManager*, void*);
        void* (*GetChild)(PanelManager*, void*, int);
        void* slots2[43];
        Panel* (*Resolve)(PanelManager*, void*, const char*);
        void* slots3[4];
        void (*SetPanelValue)(PanelManager*, void*, int);
    }* methods;
};
extern "C" PanelManager* g_PanelManager_14D40B358;
extern "C" char g_Module_167F4FAF0[];
extern "C" void* FindKey_1404744E0(void*, const char*, bool);
extern "C" int Compare_140466D30(const char*, const char*);

template<bool Write>
static FORCEINLINE void VisitUserConfig(Panel* self, void* config)
{
    for (int index = 0; ; ++index)
    {
        auto manager = g_PanelManager_14D40B358;
        int count = manager ? manager->methods->GetChildCount(manager, self->methods->Handle(self)) : 0;
        if (index >= count)
            break;
        manager = g_PanelManager_14D40B358;
        const auto methods = manager->methods;
        auto handle = methods->GetChild(manager, self->methods->Handle(self), index);
        auto child = methods->Resolve(manager, handle, g_Module_167F4FAF0);
        if (child->methods->HasUserConfig(child))
        {
            const char* name = child->methods->GetName(child);
            if (name && name[0])
            {
                auto childMethods = child->methods;
                auto childConfig = FindKey_1404744E0(config, name, true);
                if (Write)
                    childMethods->WriteUserConfig(child, childConfig);
                else
                    childMethods->ReadUserConfig(child, childConfig);
            }
        }
    }
}
}

// @decomp va=0x14049f3d0 symbol=ReadChildUserConfig_14049F3D0 status=cleaned name=ReadChildUserConfig subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void ReadChildUserConfig_14049F3D0(Panel* self, void* config)
{
    VisitUserConfig<false>(self, config);
}

// @decomp va=0x14049f4c0 symbol=WriteChildUserConfig_14049F4C0 status=cleaned name=WriteChildUserConfig subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void WriteChildUserConfig_14049F4C0(Panel* self, void* config)
{
    VisitUserConfig<true>(self, config);
}



// @decomp va=0x1404c4d30 symbol=Panel_FindChildByName_1404C4D30 status=cleaned name=Panel_FindChildByName subsys=vgui_and_input
extern "C" DECOMP_NOINLINE Panel* Panel_FindChildByName_1404C4D30(Panel* panel, const char* name, bool recurse)
{
    for (int index = 0; ; ++index)
    {
        auto manager = g_PanelManager_14D40B358;
        int count = manager ? manager->methods->GetChildCount(manager, panel->methods->Handle(panel)) : 0;
        if (index >= count)
            return nullptr;
        manager = g_PanelManager_14D40B358;
        auto methods = manager->methods;
        auto handle = methods->GetChild(manager, panel->methods->Handle(panel), index);
        auto child = methods->Resolve(manager, handle, g_Module_167F4FAF0);
        if (child)
        {
            if (!Compare_140466D30(child->methods->GetName(child), name))
                return child;
            if (recurse)
            {
                if (auto found = Panel_FindChildByName_1404C4D30(child, name, recurse))
                    return found;
            }
        }
    }
}

// @decomp va=0x1404c4b70 symbol=Panel_SetValueRecursive_1404C4B70 status=cleaned name=Panel_SetValueRecursive subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Panel_SetValueRecursive_1404C4B70(Panel* panel, int value)
{
    auto manager = g_PanelManager_14D40B358;
    auto methods = manager->methods;
    methods->SetPanelValue(manager, panel->methods->Handle(panel), value);
    for (int index = 0; ; ++index)
    {
        manager = g_PanelManager_14D40B358;
        int count = manager ? manager->methods->GetChildCount(manager, panel->methods->Handle(panel)) : 0;
        if (index >= count)
            break;
        manager = g_PanelManager_14D40B358;
        methods = manager->methods;
        auto handle = methods->GetChild(manager, panel->methods->Handle(panel), index);
        auto child = methods->Resolve(manager, handle, g_Module_167F4FAF0);
        if (child)
            Panel_SetValueRecursive_1404C4B70(child, value);
    }
}
} // namespace src_u14

// --- Merged from ui1_panel_visibility_large.cpp ---
namespace src_u15 {
// Source Engine vgui: SetEnabled and SetVisible helpers.

namespace
{
struct Panel
{
    struct Methods
    {
        void* (*Handle)(Panel*);
        void* slots[23];
        const char* (*Name)(Panel*);
        void* slots2[13];
        void (*SetVisible)(Panel*, bool);
        void* slots3[4];
        void (*PostMessage)(Panel*, Panel*, void*, float);
        void* slots4[18];
        void (*SetEnabled)(Panel*, bool);
    }* methods;
};

struct Manager
{
    struct Methods
    {
        void* slots[33];
        int (*Count)(Manager*, void*);
        void* (*Child)(Manager*, void*, int);
        void* slots2[43];
        Panel* (*Resolve)(Manager*, void*, const char*);
    }* methods;
};

struct KeySystem
{
    struct Methods
    {
        void* slot;
        void* (*Allocate)(KeySystem*, size_t);
    }* methods;
};

extern "C" Manager* g_Manager_14D40B358;
extern "C" KeySystem g_System_141F105C0;
extern "C" char g_Module_167F4FAF0[];
extern "C" int Compare_140466D30(const char*, const char*);
extern "C" void* SetString_140472E70(void*, const char*, const char*, const char*);
extern "C" void* SetInt_140472FB0(void*, const char*, const char*, int);

static FORCEINLINE Panel* Find(Panel* panel, const char* name)
{
    for (int i = 0; ; ++i)
    {
        auto manager = g_Manager_14D40B358;
        int count = manager ? manager->methods->Count(manager, panel->methods->Handle(panel)) : 0;
        if (i >= count)
            return nullptr;
        manager = g_Manager_14D40B358;
        auto methods = manager->methods;
        auto child = methods->Child(manager, panel->methods->Handle(panel), i);
        auto item = methods->Resolve(manager, child, g_Module_167F4FAF0);
        if (item && !Compare_140466D30(item->methods->Name(item), name))
            return item;
    }
}
}

// @decomp va=0x14049fbe0 symbol=SetEnabled_14049FBE0 status=cleaned name=SetEnabled subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void SetEnabled_14049FBE0(Panel* panel, const char* name, bool value)
{
    if (auto item = Find(panel, name))
        item->methods->SetEnabled(item, value);
}

// @decomp va=0x14049fcc0 symbol=SetVisible_14049FCC0 status=cleaned name=SetVisible subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void SetVisible_14049FCC0(Panel* panel, const char* name, bool value)
{
    if (auto item = Find(panel, name))
        item->methods->SetVisible(item, value);
}
} // namespace src_u15

// --- Merged from ui1_property_values.cpp ---
namespace src_u16 {
// Source Engine vgui: CStringProperty::SetData and CTextureIdProperty::SetData helpers.

namespace
{
struct PropertyDescriptor
{
    const char* name;
    byte reserved[0x20];
    void* (*GetTarget)(void*);
};
extern "C" const char* GetString_140474AE0(void*, const char*, const char*);
struct Surface
{
    struct Methods
    {
        void* slots0[38];
        int (*GetTextureId)(Surface*, const char*);
        void* slot;
        void (*SetTextureFile)(Surface*, int, const char*, int, bool);
        void* slots1[11];
        int (*CreateTextureId)(Surface*, bool);
    }* methods;
};
extern "C" Surface* g_Surface_14D40B3B0;
}

// @decomp va=0x1404cee10 symbol=StringProperty_SetData_1404CEE10 status=cleaned name=CStringProperty::SetData subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void StringProperty_SetData_1404CEE10(void*, void* object, void* data, PropertyDescriptor* property)
{
    auto target = static_cast<char*>(property->GetTarget(object));
    const char* text = GetString_140474AE0(data, property->name, "");
    strcpy(target, text);
}


// @decomp va=0x1404cf120 symbol=TextureIdProperty_SetData_1404CF120 status=cleaned name=CTextureIdProperty::SetData subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void TextureIdProperty_SetData_1404CF120(void*, void* object, void* data, PropertyDescriptor* property)
{
    auto textureId = static_cast<volatile int*>(property->GetTarget(object));
    auto path = GetString_140474AE0(data, property->name, "");
    if (path && *path)
    {
        auto surface = g_Surface_14D40B3B0;
        int id = surface->methods->GetTextureId(surface, path);
        if (id == -1)
        {
            surface = g_Surface_14D40B3B0;
            id = surface->methods->CreateTextureId(surface, false);
        }
        surface = g_Surface_14D40B3B0;
        surface->methods->SetTextureFile(surface, id, path, 0, false);
        *textureId = id;
        return;
    }
    *textureId = -1;
}
} // namespace src_u16

// --- Merged from ui2_clear_panel_list_slots.cpp ---
namespace src_u17 {
// Source Engine vgui: ClearPanelListSlots implementation.

namespace
{
template<class T>
struct LinkedSlots
{
    T* entries;
    intp capacity;
    intp growSize;
    int head;
    int tail;
    int free;
    int count;
    int used;
    int lastUsed;

    __forceinline void Clear()
    {
        if (lastUsed != -1)
        {
            int index = head;
            while (index != -1)
            {
                T& entry = entries[index];
                const int next = entry.next;
                _ReadWriteBarrier();
                entry.previous = index;
                entry.next = next == -1 ? free : next;
                index = next;
            }
            if (head != -1)
                free = head;
            head = tail = -1;
            count = 0;
        }
    }
};

struct ListNode
{
    void* control;
    void* label;
    int previous;
    int next;
};

}

// @decomp va=0x1404d76b0 symbol=ClearPanelListSlots_1404D76B0 status=cleaned name=ClearPanelListSlots subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void ClearPanelListSlots_1404D76B0(LinkedSlots<ListNode>* slots)
{
    slots->Clear();
}
} // namespace src_u17

// --- Merged from ui2_context_activate.cpp ---
namespace src_u18 {
// Source Engine vgui: CVGui::ActivateContext implementation.

namespace
{
struct Context
{
    int inputContext;
    u16 previous;
    u16 next;
};

struct ContextList
{
    Context* contexts;
    s64 capacity;
    s64 growSize;
    u16 head;
    u16 tail;
    u16 free;
    u16 count;
    u16 allocated;
    u16 last;
    Context* memory;
};

struct VGui
{
    struct Methods
    {
        void* reserved[29];
        void (*ActivateContext)(VGui*, int);
    }* methods;
    byte fields[0x58];
    int dispatchDepth;
    byte internals[0x24];
    ContextList list;
    int active;
    Context defaultContext;
};

struct Input
{
    struct Methods
    {
        void* reserved[74];
        void (*RunFrame)(Input*);
        void* others[16];
        void (*DestroyContext)(Input*, int);
        void* unused;
        void (*ActivateContext)(Input*, int);
    }* methods;
};
extern "C" Input g_Input_1641E58D0;
extern "C" void DispatchMessages_140528B40(VGui*);
}

// @decomp va=0x140528140 symbol=ActivateGuiContext_140528140 status=cleaned name=CVGui::ActivateContext subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void ActivateGuiContext_140528140(VGui* gui, int index)
{
    if (gui->active == index)
        return;
    if (gui->dispatchDepth <= 0)
        DispatchMessages_140528B40(gui);
    gui->active = index;

    Context* context = index == -1 ? &gui->defaultContext : &gui->list.contexts[static_cast<u16>(index)];
    g_Input_1641E58D0.methods->ActivateContext(&g_Input_1641E58D0, context->inputContext);
    if (index != -1 && gui->dispatchDepth <= 0)
        g_Input_1641E58D0.methods->RunFrame(&g_Input_1641E58D0);
}
} // namespace src_u18

// --- Merged from ui2_continuous_progress_factory.cpp ---
namespace src_u19 {
// Source Engine vgui: ContinuousProgressBar_Create implementation.

namespace
{
struct Panel
{
    struct Methods
    {
        void* (*Handle)(Panel*);
        void* unused[4];
        void (*Repaint)(Panel*);
    }* methods;
    byte reserved[0x90];
    int flags;
    byte baseData[0x1e4];
};
static_assert(sizeof(Panel) == 0x280, "Panel size");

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
extern "C" Panel::Methods g_ContinuousProgressBarMethods_141383FA0;
extern "C" void* CreateContinuousProgressBar_1404D7BA0();
static bool g_MessagesRegistered_1696CCA28;
static bool g_AnimationsRegistered_1696CCA00;
static bool g_VariablesRegistered_1696CC9F8;
}

// @decomp va=0x1404d83b0 symbol=ContinuousProgressBar_Create_1404D83B0 status=cleaned name=ContinuousProgressBar_Create subsys=vgui_and_input
extern "C" DECOMP_NOINLINE Panel* ContinuousProgressBar_Create_1404D83B0()
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = CreateAllocator_140462930();
    Panel* self = static_cast<Panel*>(g_Allocator_14D40B538->methods->Allocate(g_Allocator_14D40B538, 0x2a8));
    if (self)
    {
        InitProgressBar_1404D7C00(self, nullptr, nullptr);
        self->methods = &g_ContinuousProgressBarMethods_141383FA0;

        if (!g_MessagesRegistered_1696CCA28)
        {
            g_MessagesRegistered_1696CCA28 = true;
            auto entry = FindMessages_1404D4190(GetMessages_1404D4770(), "ContinuousProgressBar");
            entry->factory = CreateContinuousProgressBar_1404D7BA0;
            entry->base = FindMessages_1404D4190(GetMessages_1404D4770(), "ProgressBar");
        }

        if (!g_AnimationsRegistered_1696CCA00)
        {
            g_AnimationsRegistered_1696CCA00 = true;
            auto entry = FindAnimations_140489AF0(GetAnimations_140489E10(), "ContinuousProgressBar");
            entry->factory = CreateContinuousProgressBar_1404D7BA0;
            entry->base = FindAnimations_140489AF0(GetAnimations_140489E10(), "ProgressBar");
        }

        if (!g_VariablesRegistered_1696CC9F8)
        {
            g_VariablesRegistered_1696CC9F8 = true;
            auto entry = FindVariables_1404D4540(GetVariables_1404D4800(), "ContinuousProgressBar");
            entry->factory = CreateContinuousProgressBar_1404D7BA0;
            entry->base = FindVariables_1404D4540(GetVariables_1404D4800(), "ProgressBar");
        }

        return self;
    }
    return nullptr;
}
} // namespace src_u19

// --- Merged from ui2_drag_drop_destroy.cpp ---
namespace src_u20 {
// Source Engine vgui: CDragDropHelperPanel::DeleteDragDropHelperPanel implementation.

namespace
{
struct ImageVector
{
    BufferCleanup::Buffer storage;
    int count;

    FORCEINLINE void Clear()
    {
        count = 0;
        BufferCleanup::Purge(storage);
        BufferCleanup::Purge(storage);
    }
};

struct DragDropHelperPanel
{
    byte panel[0x280];
    ImageVector images;
};
static_assert(sizeof(DragDropHelperPanel) == 0x2a0, "DragDropHelperPanel size");

extern "C" void DestroyPanel_1404C3050(void*);
extern "C" void Delete_14117FCF0(void*, size_t);
}

// @decomp va=0x1404d1f80 symbol=DeleteDragDropHelperPanel_1404D1F80 status=cleaned name=CDragDropHelperPanel::DeleteDragDropHelperPanel subsys=vgui_and_input
extern "C" DECOMP_NOINLINE DragDropHelperPanel* DeleteDragDropHelperPanel_1404D1F80(DragDropHelperPanel* panel, unsigned flags)
{
    panel->images.Clear();
    DestroyPanel_1404C3050(panel);
    if (flags & 1)
        Delete_14117FCF0(panel, sizeof(*panel));
    return panel;
}
} // namespace src_u20

// --- Merged from ui2_glyph_slot_append.cpp ---
namespace src_u21 {
// Source Engine vgui: AppendGlyphSlot implementation.

struct VectorAllocator
{
    virtual void  v0() = 0;
    virtual void* Alloc(size_t sz) = 0;            // +0x08
    virtual void  v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0; // +0x18
    virtual void  v4() = 0;
    virtual void  Free(void* p) = 0;               // +0x28
};

static VectorAllocator* g_Allocator_14D40B538;
extern "C" VectorAllocator* CreateGlobalMemAlloc();

static __forceinline VectorAllocator* GetVectorAllocator()
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = CreateGlobalMemAlloc();
    return g_Allocator_14D40B538;
}

template <typename T, s64 InitCount = (31 + (s64)sizeof(T)) / (s64)sizeof(T)>
struct VectorMemory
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
            m_pMemory = static_cast<T*>(GetVectorAllocator()->Realloc(m_pMemory, m_nAllocationCount * sizeof(T)));
        }
        else
        {
            size_t nBytes = m_nAllocationCount * sizeof(T);
            m_pMemory = static_cast<T*>(GetVectorAllocator()->Alloc(nBytes));
        }
    }
};

template <typename T, s64 InitCount = (31 + (s64)sizeof(T)) / (s64)sizeof(T)>
struct VectorStorage
{
    VectorMemory<T, InitCount> m_Memory; // +0x00
    s32                      m_Size;   // +0x18

    FORCEINLINE s32 AddUninitialized()
    {
        const s64 elem = m_Size;
        s64 need = static_cast<s64>(static_cast<s32>(elem) + 1) - m_Memory.m_nAllocationCount;
        if (need > 0)
            m_Memory.EnsureCapacity(static_cast<s64>(static_cast<s32>(elem) + 1));
        m_Size++;
        return elem;
    }

};

// @decomp va=0x140533710 symbol=AppendGlyphSlot_140533710 status=cleaned name=AppendGlyphSlot subsys=vgui_and_input
extern "C" DECOMP_NOINLINE s32 AppendGlyphSlot_140533710(VectorStorage<u64>* vector)
{
    return vector->AddUninitialized();
}
} // namespace src_u21

// --- Merged from ui2_index_tree_find.cpp ---
namespace src_u22 {
// Source Engine vgui: FindIndexNode implementation.

namespace VGuiIndexTree {
struct Key { u8 data[8]; };
struct Node {
    int left, right, parent, color;
    Key key;
};
struct Tree {
    bool (*less)(const Key*, const Key*);
    Node* nodes;
    u8 reserved[16];
    int root;
};
extern "C" Node* RBTree_Links32_14052e620(Tree*, int);
}
using namespace VGuiIndexTree;

// @decomp va=0x14052d2c0 symbol=FindIndexNode_14052D2C0 status=cleaned name=FindIndexNode subsys=vgui_and_input
extern "C" DECOMP_NOINLINE int FindIndexNode_14052D2C0(Tree* tree, const Key* key)
{
    int index = tree->root;
    while (index != -1)
    {
        if (tree->less(key, &tree->nodes[index].key))
            index = RBTree_Links32_14052e620(tree, index)->left;
        else if (tree->less(&tree->nodes[index].key, key))
            index = RBTree_Links32_14052e620(tree, index)->right;
        else
            break;
    }
    return index;
}
} // namespace src_u22

// --- Merged from ui2_linked_list_alloc.cpp ---
namespace src_u23 {
// Source Engine vgui: AllocListNode implementation.

namespace VGuiLinkedList
{

struct IMemAlloc
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;
    virtual void v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0;
    virtual void v4() = 0;
    virtual void Free(void* p) = 0;
};

extern "C" IMemAlloc* g_Allocator_14D40B538;
extern "C" IMemAlloc* GetAllocator_140462930();

static FORCEINLINE IMemAlloc* GetMemAlloc()
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = GetAllocator_140462930();
    return g_Allocator_14D40B538;
}

template <size_t ElemSize, size_t PrevOff, size_t NextOff>
struct ListNode
{
    u8 pad[ElemSize];
    u16& Prev() { return *reinterpret_cast<u16*>(pad + PrevOff); }
    u16& Next() { return *reinterpret_cast<u16*>(pad + NextOff); }
};

template <size_t ElemSize, size_t PrevOff, size_t NextOff>
struct LinkedList16
{
    using NodeT = ListNode<ElemSize, PrevOff, NextOff>;
    NodeT* m_pMemory;          // +0x00
    s64    m_nAllocationCount; // +0x08
    s64    m_nGrowSize;        // +0x10
    u16    m_Head;             // +0x18
    u16    m_Tail;             // +0x1a
    u16    m_FirstFree;        // +0x1c
    u16    m_ElementCount;     // +0x1e
    u16    m_TotalElements;    // +0x20
    u16    m_LastAlloc;        // +0x22
    u8     m_pad24[4];
    NodeT* m_pElements;        // +0x28

    struct Iter
    {
        u16 idx;
        FORCEINLINE Iter(u16 i) : idx(i) {}
        FORCEINLINE operator u16() const { return idx; }
    };

    FORCEINLINE bool Valid(u16 i) const { return i < u16(m_nAllocationCount); }
    FORCEINLINE Iter First() const { return Valid(0) ? Iter(0) : Iter(0xffff); }
    FORCEINLINE Iter After(u16 i) const { return Valid(i + 1) ? Iter(i + 1) : Iter(0xffff); }
    FORCEINLINE Iter Next() const { return Valid(m_LastAlloc) ? After(m_LastAlloc) : First(); }

    FORCEINLINE void Grow()
    {
        if (m_nGrowSize < 0) return;
        s64 size = m_nAllocationCount, wanted = m_nAllocationCount + 1;
        if (m_nGrowSize)
            size = (1 + (wanted - 1) / m_nGrowSize) * m_nGrowSize;
        else
        {
            if (!size) size = (31 + s64(ElemSize)) / s64(ElemSize);
            while (size < wanted) size *= 2;
        }
        if (u16(size) < wanted)
        {
            if (!u16(size) && wanted <= 65535)
                --size;
            else
            {
                if (u16(wanted) != wanted) return;
                while (u16(size) < wanted)
                    size = (size + wanted) / 2;
            }
        }
        m_nAllocationCount = size;
        if (m_pMemory)
            m_pMemory = static_cast<NodeT*>(GetMemAlloc()->Realloc(m_pMemory, m_nAllocationCount * ElemSize));
        else
        {
            size_t bytes = m_nAllocationCount * ElemSize;
            m_pMemory = static_cast<NodeT*>(GetMemAlloc()->Alloc(bytes));
        }
    }

    FORCEINLINE u16 AllocInternal(int& ovf, int& inv)
    {
        u16 elem;
        if (m_FirstFree == 0xffff)
        {
            Iter it = Next();
            if (!Valid(it))
            {
                Grow();
                m_pElements = m_pMemory;
                it = Next();
                if (!Valid(it))
                {
                    if (ovf < 10) ++ovf;
                    return 0xffff;
                }
            }
            elem = it;
            if (elem == 0xffff)
            {
                if (inv < 10) ++inv;
                return 0xffff;
            }
            m_LastAlloc = it;
            ++m_TotalElements;
        }
        else
        {
            elem = m_FirstFree;
            m_FirstFree = m_pMemory[m_FirstFree].Next();
        }
        m_pMemory[elem].Next() = elem;
        m_pMemory[elem].Prev() = elem;
        return elem;
    }
};

}

extern "C" int g_ListGrowFailures_1696CCCB0;
extern "C" int g_ListIndexFailures_1696CCCDC;

// @decomp va=0x14052f030 symbol=AllocListNode_14052F030 status=cleaned name=AllocListNode subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u16 AllocListNode_14052F030(VGuiLinkedList::LinkedList16<40, 0x20, 0x22>* __restrict list)
{
    return list->AllocInternal(g_ListGrowFailures_1696CCCB0, g_ListIndexFailures_1696CCCDC);
}

extern "C" int g_ListGrowFailures_1696CCD30;
extern "C" int g_ListIndexFailures_1696CCD34;

// @decomp va=0x14053a670 symbol=AllocListNode_14053A670 status=cleaned name=AllocListNode subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u16 AllocListNode_14053A670(VGuiLinkedList::LinkedList16<80, 0x48, 0x4A>* __restrict list)
{
    return list->AllocInternal(g_ListGrowFailures_1696CCD30, g_ListIndexFailures_1696CCD34);
}

extern "C" int g_ListGrowFailures_1696CCCBC;
extern "C" int g_ListIndexFailures_1696CCCC0;

// @decomp va=0x14052ed70 symbol=AllocListNode_14052ED70 status=cleaned name=AllocListNode subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u16 AllocListNode_14052ED70(VGuiLinkedList::LinkedList16<8, 4, 6>* __restrict list)
{
    return list->AllocInternal(g_ListGrowFailures_1696CCCBC, g_ListIndexFailures_1696CCCC0);
}
} // namespace src_u23
