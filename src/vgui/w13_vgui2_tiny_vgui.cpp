// Small straight-line and single-branch VGUI control helpers.

#include <stdint.h>

struct IKeyValuesSystemTV
{
    void** vtable;
    void* AllocKeyValuesMemory(int size)
    {
        typedef void* (*Fn)(IKeyValuesSystemTV*, int);
        return (*(Fn*)((uint8_t*)vtable + 0x08))(this, size);
    }
};

extern "C" IKeyValuesSystemTV g_KeyValuesSystem;

struct ScrollBarTV
{
    void** vtable;
    bool IsVisible()
    {
        typedef bool (*Fn)(ScrollBarTV*);
        return (*(Fn*)((uint8_t*)vtable + 0x138))(this);
    }
    void SetValue(int v)
    {
        typedef void (*Fn)(ScrollBarTV*, int);
        (*(Fn*)((uint8_t*)vtable + 0x778))(this, v);
    }
    int GetValue()
    {
        typedef int (*Fn)(ScrollBarTV*);
        return (*(Fn*)((uint8_t*)vtable + 0x780))(this);
    }
    int GetButtonPressedScrollValue()
    {
        typedef int (*Fn)(ScrollBarTV*);
        return (*(Fn*)((uint8_t*)vtable + 0x7e0))(this);
    }
};

struct SectionedListTV
{
    uint8_t pad00[0x35c];
    int32_t m_i35c; // +0x35c
};

struct TreeItemEntryTV
{
    uint8_t pad00[0x280];
    int32_t m_i280; // +0x280
};

struct TreeItemSlotTV
{
    TreeItemEntryTV* m_pItem;
    uint64_t pad08;
};

struct CVGuiTreeTV
{
    uint8_t pad00[0x280];
    TreeItemSlotTV* m_pItems;   // +0x280
    uint8_t pad288[0x38];
    ScrollBarTV* m_pScrollBar;  // +0x2c0
};

// @decomp va=0x140508750 symbol=CVGuiTree_GetItemInt280 status=cleaned name=CVGuiTree::vfunc_248 subsys=vgui_and_input
extern "C" int CVGuiTree_GetItemInt280(CVGuiTreeTV* self, int idx)
{
    return self->m_pItems[idx].m_pItem->m_i280;
}

// @decomp va=0x140508b50 symbol=CVGuiTree_OnMouseWheeled status=cleaned name=CVGuiTree::OnMouseWheeled subsys=vgui_and_input
extern "C" void CVGuiTree_OnMouseWheeled(CVGuiTreeTV* self, int delta)
{
    if (self->m_pScrollBar->IsVisible())
    {
        int cur = self->m_pScrollBar->GetValue();
        int step = self->m_pScrollBar->GetButtonPressedScrollValue();
        int next = cur - delta * step;
        self->m_pScrollBar->SetValue(next);
    }
}

struct CItemButtonOwnerTV
{
    void** vtable;
    void OnItemClicked(void* btn)
    {
        typedef void (*Fn)(CItemButtonOwnerTV*, void*);
        (*(Fn*)((uint8_t*)vtable + 0x858))(this, btn);
    }
};

struct CItemButtonTV
{
    uint8_t pad00[0x320];
    CItemButtonOwnerTV* m_pOwner; // +0x320
};

// @decomp va=0x1404e7aa0 symbol=CItemButton_OnClicked status=cleaned name=vgui::CItemButton::OnClicked subsys=vgui_and_input
extern "C" void CItemButton_OnClicked(CItemButtonTV* self)
{
    self->m_pOwner->OnItemClicked(self);
}

struct RichTextCommonTV
{
    uint8_t pad00[0x280];
    ScrollBarTV* m_pVertScrollBar; // +0x280
    uint8_t pad288[0x118];
    uint8_t m_bScrollAtBottom;     // +0x3a0
};

// @decomp va=0x1404de190 symbol=RichTextCommon_OnMouseWheeled status=cleaned name=vgui::RichTextCommon::OnMouseWheeled subsys=vgui_and_input
extern "C" void RichTextCommon_OnMouseWheeled(RichTextCommonTV* self, int delta)
{
    if (self->m_pVertScrollBar->IsVisible())
    {
        int cur = self->m_pVertScrollBar->GetValue();
        int next = cur - delta;
        self->m_pVertScrollBar->SetValue(next);
        self->m_bScrollAtBottom = 1;
    }
}

struct MenuWheelTV
{
    void** vtable;
    uint8_t pad008[0x288];
    ScrollBarTV* m_pScrollBar; // +0x290

    void InvalidateLayout(int a, int b)
    {
        typedef void (*Fn)(MenuWheelTV*, int, int);
        (*(Fn*)((uint8_t*)vtable + 0x240))(this, a, b);
    }
};

// @decomp va=0x14050f850 symbol=Menu_OnMouseWheeled status=cleaned name=vgui::Menu::OnMouseWheeled subsys=vgui_and_input
extern "C" void Menu_OnMouseWheeled(MenuWheelTV* self, int delta)
{
    if (self->m_pScrollBar->IsVisible())
    {
        int cur = self->m_pScrollBar->GetValue();
        int next = cur - delta;
        self->m_pScrollBar->SetValue(next);
        self->InvalidateLayout(0, 0);
    }
}

struct ScrollBarOwnerTV
{
    void** vtable;
    uint8_t pad008[0x288];
    ScrollBarTV* m_pSlider;   // +0x290
    int32_t m_iScrollStep;    // +0x298
    uint8_t pad29c[4];
    uint8_t m_bEnabled;       // +0x2a0

    void SendScrollEvent(int val)
    {
        typedef void (*Fn)(ScrollBarOwnerTV*, int);
        (*(Fn*)((uint8_t*)vtable + 0x7f8))(this, val);
    }
};

struct NavPanelTV
{
    void** vtable;
    void Repaint(int a)
    {
        typedef void (*Fn)(NavPanelTV*, int);
        (*(Fn*)((uint8_t*)vtable + 0x78))(this, a);
    }
    const char* GetName()
    {
        typedef const char* (*Fn)(NavPanelTV*);
        return (*(Fn*)((uint8_t*)vtable + 0xc0))(this);
    }
};

extern "C" void* KeyValues_CtorStr(void* kv, const char* name, const char* key, const char* val);
extern "C" void Panel_PostActionSignalTV(NavPanelTV* self, void* kv);

// @decomp va=0x1404d3460 symbol=Panel_OnNavigateTo status=cleaned name=vgui::Panel::OnNavigateTo subsys=vgui_and_input
extern "C" void Panel_OnNavigateTo(NavPanelTV* self)
{
    self->Repaint(0);
    void* mem = g_KeyValuesSystem.AllocKeyValuesMemory(0x50);
    void* kv = mem ? KeyValues_CtorStr(mem, "OnNavigateTo", "panelName", self->GetName()) : nullptr;
    Panel_PostActionSignalTV(self, kv);
}

struct IInputCursorTV
{
    void** vtable;
    void GetCursorPos(int* x, int* y)
    {
        typedef void (*Fn)(IInputCursorTV*, int*, int*);
        (*(Fn*)((uint8_t*)vtable + 0xc0))(this, x, y);
    }
    void SetCursorPos(int x, int y)
    {
        typedef void (*Fn)(IInputCursorTV*, int, int);
        (*(Fn*)((uint8_t*)vtable + 0x260))(this, x, y);
    }
};

extern "C" uint8_t g_bCursorLocked;
extern "C" IInputCursorTV g_InputWin32TV;

struct ISurfaceTV
{
    void** vtable;
    void Scale(int* x, int* y)
    {
        typedef void (*Fn)(ISurfaceTV*, int*, int*);
        (*(Fn*)((uint8_t*)vtable + 0x548))(this, x, y);
    }
};

extern "C" ISurfaceTV* g_pSurfaceTV;

struct VPanelSizeTV
{
    uint8_t pad00[0x6c];
    int16_t m_iWide; // +0x6c
    int16_t m_iTall; // +0x6e
};

struct ILocalizeTV
{
    void** vtable;
    uint16_t Find(const char* name)
    {
        typedef uint16_t (*Fn)(ILocalizeTV*, const char*);
        return (*(Fn*)((uint8_t*)vtable + 0x500))(this, name);
    }
};

extern "C" ILocalizeTV* g_pLocalizeTV;

