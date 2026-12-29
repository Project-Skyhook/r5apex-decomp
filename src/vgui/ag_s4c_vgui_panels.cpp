// @decomp-ltcg
// VGUI panel focus/input/listener handlers, menu submenu closing, button state
// updates, TreeNode notifications, font name lookup, and CVGui debug printing.

#include <stdarg.h>
#include <string.h>
#include "tier0/platform.h"

namespace AgS4cVguiPanels
{

struct VGuiPanel
{
    void** vtable;
    void* GetVPanel()
    {
        typedef void* (*Fn)(VGuiPanel*);
        return (*(Fn*)((u8*)vtable + 0x00))(this);
    }
    void SetAlpha78(s32 alpha)
    {
        typedef void (*Fn)(VGuiPanel*, s32);
        (*(Fn*)((u8*)vtable + 0x78))(this, alpha);
    }
    void SetAlpha(s32 alpha)
    {
        typedef void (*Fn)(VGuiPanel*, s32);
        (*(Fn*)((u8*)vtable + 0x88))(this, alpha);
    }
    bool IsChildVisible88()
    {
        typedef bool (*Fn)(VGuiPanel*);
        return (*(Fn*)((u8*)vtable + 0x88))(this);
    }
    void SetVisible(bool visible)
    {
        typedef void (*Fn)(VGuiPanel*, bool);
        (*(Fn*)((u8*)vtable + 0x130))(this, visible);
    }
    bool IsVisible()
    {
        typedef bool (*Fn)(VGuiPanel*);
        return (*(Fn*)((u8*)vtable + 0x138))(this);
    }
    bool IsDepressed()
    {
        typedef bool (*Fn)(VGuiPanel*);
        return (*(Fn*)((u8*)vtable + 0x1F8))(this);
    }
    bool HasFocus()
    {
        typedef bool (*Fn)(VGuiPanel*);
        return (*(Fn*)((u8*)vtable + 0x230))(this);
    }
    bool IsFocusOwner()
    {
        typedef bool (*Fn)(VGuiPanel*);
        return (*(Fn*)((u8*)vtable + 0x298))(this);
    }
    bool IsMouseOver()
    {
        typedef bool (*Fn)(VGuiPanel*);
        return (*(Fn*)((u8*)vtable + 0x2A8))(this);
    }
    void Call370(s32 code)
    {
        typedef void (*Fn)(VGuiPanel*, s32);
        (*(Fn*)((u8*)vtable + 0x370))(this, code);
    }
    void OnKeyPressedFallback(s32 code)
    {
        typedef void (*Fn)(VGuiPanel*, s32);
        (*(Fn*)((u8*)vtable + 0x400))(this, code);
    }
    void Call428()
    {
        typedef void (*Fn)(VGuiPanel*);
        (*(Fn*)((u8*)vtable + 0x428))(this);
    }
    bool IsKeyHandled()
    {
        typedef bool (*Fn)(VGuiPanel*);
        return (*(Fn*)((u8*)vtable + 0x488))(this);
    }
    void CloseMenu(s32 mode)
    {
        typedef void (*Fn)(VGuiPanel*, s32);
        (*(Fn*)((u8*)vtable + 0x8C8))(this, mode);
    }
    bool IsComboExpanded()
    {
        typedef bool (*Fn)(VGuiPanel*);
        return (*(Fn*)((u8*)vtable + 0x8F0))(this);
    }
    bool CheckCode950(s32 code)
    {
        typedef bool (*Fn)(VGuiPanel*, s32);
        return (*(Fn*)((u8*)vtable + 0x950))(this, code);
    }
    void SetStateSlot(s32 slot, bool flag)
    {
        typedef void (*Fn)(VGuiPanel*, s32, bool);
        (*(Fn*)((u8*)vtable + 0x9A8))(this, slot, flag);
    }
    void CloseNav()
    {
        typedef void (*Fn)(VGuiPanel*);
        (*(Fn*)((u8*)vtable + 0xAE0))(this);
    }
    void OpenNav()
    {
        typedef void (*Fn)(VGuiPanel*);
        (*(Fn*)((u8*)vtable + 0xAF0))(this);
    }
};

struct PanelHandleSlot
{
    u32        m_nSerial; // +0x00
    u32        pad_04;
    VGuiPanel* m_pPanel;  // +0x08
}; // size 0x10

struct FocusPanel : public VGuiPanel
{
    u8  pad_008[0xE0];
    u32 m_hParent; // +0xE8
};

struct MenuItemPanel : public VGuiPanel
{
    u8         pad_008[0x468];
    VGuiPanel* m_pSubMenu; // +0x470
};

struct MenuListNode
{
    MenuItemPanel* m_pItem; // +0x00
    s32            m_nPrev; // +0x08
    s32            m_nNext; // +0x0C
}; // size 0x10

struct VGuiMenu : public VGuiPanel
{
    u8            pad_008[0x290];
    MenuListNode* m_pItems; // +0x298
    u8            pad_2A0[0x10];
    s32           m_nHead;  // +0x2B0
};

struct BuildModeNavCombo : public VGuiPanel
{
    u8    pad_008[0x768];
    void* m_pList; // +0x770
};

struct IKeyValuesSystem
{
    void** vtable;
    void* AllocKeyValuesMemory(s32 size)
    {
        typedef void* (*Fn)(IKeyValuesSystem*, s32);
        return (*(Fn*)((u8*)vtable + 0x08))(this, size);
    }
};

struct PanelListenerList
{
    u8     pad_00[0xA0];
    void** m_pData;   // +0xA0
    u8     pad_A8[0x10];
    s32    m_nCount;  // +0xB8
};

struct IInputIface
{
    void** vtable;
    void* PanelToInternal(void* vpanel)
    {
        typedef void* (*Fn)(IInputIface*, void*);
        return (*(Fn*)((u8*)vtable + 0x90))(this, vpanel);
    }
};

struct TreeViewIface
{
    void** vtable;
    bool CanNotifyModify()
    {
        typedef bool (*Fn)(TreeViewIface*);
        return (*(Fn*)((u8*)vtable + 0x8B8))(this);
    }
    void NotifyModify(s32 itemId, const char* original, const char* changed)
    {
        typedef void (*Fn)(TreeViewIface*, s32, const char*, const char*);
        (*(Fn*)((u8*)vtable + 0x8B0))(this, itemId, original, changed);
    }
};

struct TreeNodeOwner
{
    u8             pad_00[0x27C];
    s32            m_nItemId;   // +0x27C
    u8             pad_280[0x60];
    TreeViewIface* m_pTreeView; // +0x2E0
};

struct INameObj
{
    void** vtable;
    const char* GetName()
    {
        typedef const char* (*Fn)(INameObj*);
        return (*(Fn*)((u8*)vtable + 0x00))(this);
    }
};

struct IFontManager
{
    void** vtable;
    bool IsValidHandle(s32 handle)
    {
        typedef bool (*Fn)(IFontManager*, s32);
        return (*(Fn*)((u8*)vtable + 0x18))(this, handle);
    }
    INameObj* GetEntry(s32 handle)
    {
        typedef INameObj* (*Fn)(IFontManager*, s32);
        return (*(Fn*)((u8*)vtable + 0x38))(this, handle);
    }
};

struct ClickChildObj
{
    void** vtable;
    void Notify(s32 code)
    {
        typedef void (*Fn)(ClickChildObj*, s32);
        (*(Fn*)((u8*)vtable + 0x08))(this, code);
    }
};

struct ClickPanel : public VGuiPanel
{
    u8             pad_008[0x148];
    ClickChildObj* m_pChildren[2]; // +0x150
    u8             pad_160[0x21A];
    u8             m_bUseChildren; // +0x37A
};

extern "C"
{
    extern PanelHandleSlot* g_pHandleSlots;      // 0x1641e4f28
    extern u32              g_nHandleCap;        // 0x1641e4f40
    extern IInputIface*     g_pIInput;           // 0x14d40b3c0
    extern IKeyValuesSystem g_KeyValuesSys;      // 0x141f105c0
    extern IFontManager     g_FontManager;       // 0x141f0b080
    extern s32              g_nDPrintfSeq;       // 0x1696cccd8
    extern void             Panel_SetFocusInternal_1404c4130(FocusPanel* self, bool a, bool b, bool c);
    extern void             Panel_ClearFocus_1404c68c0(FocusPanel* self);
    extern void             NavCombo_HandleMouse_1404f6120(BuildModeNavCombo* self, s32 code);
    extern bool             Panel_CheckCanKey_1404c5740(void* vpanel);
    extern void*            KeyValues_CtorInt_140472fb0(void* mem, const char* name, const char* key, s32 val);
    extern void             Panel_PostMessage_1404c4fb0(VGuiPanel* self, void* kv);
    extern void             UtlVec_GrowBy_1401ee690(void* vec, s32 delta);
    extern const char*      KeyValues_GetString_140474ae0(void* kv, const char* key, const char* def);
    extern char*            CRT_strncpy(char* dst, const char* src, size_t len);
    extern s32              V_snprintf_14047cbe0(char* dst, size_t size, const char* fmt, ...);
    extern s32              V_vsnprintf_14047cc70(char* dst, size_t size, const char* fmt, va_list ap);
}

static VGuiPanel* ResolvePanelHandle(u32 handle)
{
    if (handle == 0xFFFFFFFFu)
        return nullptr;
    u32 idx = handle & 0xFFFFFu;
    if (idx >= g_nHandleCap)
        return nullptr;
    PanelHandleSlot* slot = &g_pHandleSlots[idx];
    if ((slot->m_nSerial & 0x7FFFFFFFu) != (handle >> 20) || (s32)slot->m_nSerial < 0)
        return nullptr;
    return slot->m_pPanel;
}

// @decomp va=0x1404c6820 symbol=VGuiPanel_UpdateFocusState status=cleaned name=shared_vfunc_4c6820 subsys=vgui_and_input
extern "C" void VGuiPanel_UpdateFocusState(FocusPanel* self)
{
    if (self->IsFocusOwner())
    {
        VGuiPanel* parent = ResolvePanelHandle(self->m_hParent);
        if (parent->IsChildVisible88())
            Panel_SetFocusInternal_1404c4130(self, true, false, true);
    }
    else
    {
        Panel_ClearFocus_1404c68c0(self);
        self->Call428();
    }
}

// @decomp va=0x14050eee0 symbol=VGuiMenu_CloseOtherSubmenus status=cleaned name=VGuiMenu_CloseOtherSubmenus subsys=vgui_and_input
extern "C" void VGuiMenu_CloseOtherSubmenus(VGuiMenu* self, MenuItemPanel* keepItem)
{
    s32 idx = self->m_nHead;
    while (idx != -1)
    {
        MenuItemPanel* item = self->m_pItems[idx].m_pItem;
        if (item != keepItem && item->m_pSubMenu)
        {
            if (item->m_pSubMenu->IsVisible())
                item->m_pSubMenu->SetVisible(false);
            item->CloseMenu(0);
        }
        idx = self->m_pItems[idx].m_nNext;
    }
}

// @decomp va=0x1404985b0 symbol=Button_SetSelectedState status=cleaned name=shared_vfunc_4985b0 subsys=vgui_and_input
extern "C" void Button_SetSelectedState(VGuiPanel* self, bool selected)
{
    if (self->HasFocus())
        self->SetAlpha(0);

    if (selected)
    {
        self->SetStateSlot(1, true);
        self->SetStateSlot(3, false);
        self->SetStateSlot(2, false);
    }
    else
    {
        self->SetStateSlot(1, false);
        self->SetStateSlot(3, false);
        self->SetStateSlot(2, true);
    }
}

// @decomp va=0x14049bfa0 symbol=CBuildModeNavCombo_vfunc_110 status=cleaned name=CBuildModeNavCombo::vfunc_110 subsys=vgui_and_input
extern "C" void CBuildModeNavCombo_vfunc_110(BuildModeNavCombo* self, s32 code)
{
    if (!self->m_pList || !self->IsDepressed())
        return;

    if (!self->IsMouseOver())
    {
        self->CloseNav();
        return;
    }

    if (self->IsComboExpanded())
    {
        NavCombo_HandleMouse_1404f6120(self, code);
        self->CloseNav();
    }
    else
    {
        self->SetAlpha78(0);
        self->OpenNav();
    }
}

// @decomp va=0x1404c5d70 symbol=VGuiPanel_OnKeyCodePressed status=cleaned name=shared_vfunc_4c5d70 subsys=vgui_and_input
extern "C" void VGuiPanel_OnKeyCodePressed(VGuiPanel* self, s32 code)
{
    if (!Panel_CheckCanKey_1404c5740(self->GetVPanel()))
        return;
    if (self->IsKeyHandled())
    {
        self->OnKeyPressedFallback(code);
        return;
    }
    void* mem = g_KeyValuesSys.AllocKeyValuesMemory(0x50);
    if (mem)
        mem = KeyValues_CtorInt_140472fb0(mem, "KeyCodePressed", "code", code);
    Panel_PostMessage_1404c4fb0(self, mem);
}

// @decomp va=0x1404c8720 symbol=VGuiPanel_AddListenerInternal status=cleaned name=shared_vfunc_4c8720 subsys=vgui_and_input
extern "C" void VGuiPanel_AddListenerInternal(PanelListenerList* self, void* vpanel)
{
    void* entry = g_pIInput->PanelToInternal(vpanel);
    s32 count = self->m_nCount;
    for (s32 i = 0; i < count; ++i)
    {
        if (self->m_pData[i] == entry)
        {
            if (i != -1)
                return;
            break;
        }
    }
    UtlVec_GrowBy_1401ee690(&self->m_pData, 1);
    self->m_pData[count] = entry;
}

// @decomp va=0x1405053e0 symbol=TreeNode_OnModified status=cleaned name=vgui::TreeNode::vfunc_243 subsys=vgui_and_input
extern "C" void TreeNode_OnModified(TreeNodeOwner* self, void* kv)
{
    const char* orig = KeyValues_GetString_140474ae0(kv, "original", "");
    const char* changed = KeyValues_GetString_140474ae0(kv, "changed", "");
    if (self->m_pTreeView->CanNotifyModify())
    {
        self->m_pTreeView->NotifyModify(self->m_nItemId, orig, changed);
    }
}

// @decomp va=0x140541f40 symbol=CMatSystemSurface_GetFontName status=cleaned name=CMatSystemSurface::vfunc_39 subsys=vgui_and_input
extern "C" bool CMatSystemSurface_GetFontName(void* self, s32 handle, char* outBuf, s32 bufLen)
{
    if (!g_FontManager.IsValidHandle(handle))
        return false;
    INameObj* entry = g_FontManager.GetEntry(handle);
    if (!entry)
        return false;
    CRT_strncpy(outBuf, entry->GetName(), (size_t)bufLen);
    if (bufLen > 0)
        outBuf[bufLen - 1] = '\0';
    return true;
}

// @decomp va=0x140499ce0 symbol=VGuiPanel_HandleClick status=cleaned name=shared_vfunc_499ce0 subsys=vgui_and_input
extern "C" void VGuiPanel_HandleClick(ClickPanel* self, s32 code)
{
    if (!self->IsDepressed() || !self->CheckCode950(code))
        return;
    if (self->m_bUseChildren)
    {
        for (s32 i = 0; i < 2; ++i)
        {
            if (self->m_pChildren[i])
                self->m_pChildren[i]->Notify(5);
        }
    }
    else
    {
        self->Call370(code);
    }
}

// @decomp va=0x1405299f0 symbol=CVGui_DPrintf2 status=cleaned name=CVGui::DPrintf2 subsys=vgui_and_input
extern "C" void CVGui_DPrintf2(void* self, const char* fmt, ...)
{
    char buf[0x800];
    V_snprintf_14047cbe0(buf, sizeof(buf), "%d:", g_nDPrintfSeq++);
    va_list args;
    va_start(args, fmt);
    size_t len = strlen(buf);
    V_vsnprintf_14047cc70(buf + len, sizeof(buf) - len, fmt, args);
    va_end(args);
}

} // namespace AgS4cVguiPanels
