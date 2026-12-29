// Source Engine vgui: vgui::MenuItem::OnCursorEntered, vgui::MenuItem::OnCursorExited, vgui::MenuItem::PostKeyModeSet, and 4 more helpers.
#include "tier0/platform.h"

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
