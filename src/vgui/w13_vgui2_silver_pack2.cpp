// Additional Silver-tier VGUI methods: SectionedListPanel, TreeNodeText, Menu, and Panel helpers.

#include <stdint.h>

struct SectionPanelItem
{
    void** vtable;
    bool IsVisible()
    {
        typedef bool (*Fn)(SectionPanelItem*);
        return (*(Fn*)((uint8_t*)vtable + 0x138))(this);
    }
};

struct SectionSlot
{
    SectionPanelItem* m_pPanel;
    uint64_t pad08;
};

struct SectionedListSC
{
    void** vtable;
    uint8_t pad008[0x2b0];
    SectionSlot* m_pSections; // +0x2b8

    bool IsValidSectionId(int id)
    {
        typedef bool (*Fn)(SectionedListSC*, int);
        return (*(Fn*)((uint8_t*)vtable + 0x880))(this, id);
    }
};

extern "C" void Section_GetItemBounds(SectionPanelItem* sec, int itemId, int* x, int* y, int* w, int* h);
extern "C" void Section_GetHeaderBounds(SectionPanelItem* sec, int* x, int* y, int* w, int* h);

// @decomp va=0x1404eb7d0 symbol=SectionedListPanel_GetSectionHeaderBounds status=cleaned name=vgui::SectionedListPanel::GetSectionHeaderBounds subsys=vgui_and_input
extern "C" bool SectionedListPanel_GetSectionHeaderBounds(SectionedListSC* self, int sectionId, int* x, int* y, int* w, int* h)
{
    *h = 0;
    *w = 0;
    *y = 0;
    *x = 0;
    if (!self->IsValidSectionId(sectionId))
        return false;
    SectionPanelItem* sec = self->m_pSections[sectionId].m_pPanel;
    if (!sec->IsVisible())
        return false;
    Section_GetHeaderBounds(sec, x, y, w, h);
    return true;
}

struct IKeyValuesSystemSP2
{
    void** vtable;
    void* AllocKeyValuesMemory(int size)
    {
        typedef void* (*Fn)(IKeyValuesSystemSP2*, int);
        return (*(Fn*)((uint8_t*)vtable + 0x08))(this, size);
    }
};

extern "C" IKeyValuesSystemSP2 g_KeyValuesSystem;

struct IVGuiInputSP2
{
    void** vtable;
    void SetMouseCapture(void* panel)
    {
        typedef void (*Fn)(IVGuiInputSP2*, void*);
        (*(Fn*)((uint8_t*)vtable + 0xb0))(this, panel);
    }
};

extern "C" IVGuiInputSP2* g_pVGuiInputSP2;

struct TreeNodeTextSP2
{
    void** vtable;
    uint8_t pad008[0x78a];
    uint8_t m_bCaptured;   // +0x792
    uint8_t m_bPressed;    // +0x793

    void* GetVPanel()
    {
        typedef void* (*Fn)(TreeNodeTextSP2*);
        return (*(Fn*)((uint8_t*)vtable + 0x00))(this);
    }
};

extern "C" void TextEntry_OnMouseDoublePressed(TreeNodeTextSP2* self, int code);
extern "C" void* KeyValues_CtorInt(void* kv, const char* name, const char* key, int val);
extern "C" void Panel_PostActionSignal(TreeNodeTextSP2* self, void* kv);

struct ChildPanelSP2
{
    void** vtable;
    void DeletePanel(int flags)
    {
        typedef void (*Fn)(ChildPanelSP2*, int);
        (*(Fn*)((uint8_t*)vtable + 0x30))(this, flags);
    }
};

struct PanelListSP2
{
    void** vtable;
    uint8_t pad008[0x324];
    int32_t m_iMode;           // +0x32c
    uint8_t pad330[0x38];
    ChildPanelSP2** m_pItems;  // +0x368
    uint8_t pad370[0x10];
    int32_t m_nItemCount;      // +0x380

    void ClearItems()
    {
        typedef void (*Fn)(PanelListSP2*);
        (*(Fn*)((uint8_t*)vtable + 0x848))(this);
    }
    void PostMessage(int a, int b)
    {
        typedef void (*Fn)(PanelListSP2*, int, int);
        (*(Fn*)((uint8_t*)vtable + 0x240))(this, a, b);
    }
};

struct TreeItemSP2
{
    void** vtable;
    bool IsVisible()
    {
        typedef bool (*Fn)(TreeItemSP2*);
        return (*(Fn*)((uint8_t*)vtable + 0x130))(this);
    }
    int GetChildCount()
    {
        typedef int (*Fn)(TreeItemSP2*);
        return (*(Fn*)((uint8_t*)vtable + 0x150))(this);
    }
    TreeItemSP2* GetChild(int i)
    {
        typedef TreeItemSP2* (*Fn)(TreeItemSP2*, int);
        return (*(Fn*)((uint8_t*)vtable + 0x158))(this, i);
    }
};

struct MenuItemSP2
{
    void** vtable;
    const char* GetName()
    {
        typedef const char* (*Fn)(MenuItemSP2*);
        return (*(Fn*)((uint8_t*)vtable + 0xc0))(this);
    }
    void SetVisible(bool b)
    {
        typedef void (*Fn)(MenuItemSP2*, bool);
        (*(Fn*)((uint8_t*)vtable + 0x130))(this, b);
    }
};

struct MenuSlotSP2
{
    MenuItemSP2* m_pItem;
    uint32_t pad08;
    int32_t m_iNext;
};

struct MenuSP2
{
    void** vtable;
    uint8_t pad008[0x290];
    MenuSlotSP2* m_pSlots; // +0x298
    uint8_t pad2a0[0x10];
    int32_t m_iHead;       // +0x2b0

    void InvalidateLayout(int a, int b)
    {
        typedef void (*Fn)(MenuSP2*, int, int);
        (*(Fn*)((uint8_t*)vtable + 0x240))(this, a, b);
    }
};

extern "C" int V_stricmp(const char* a, const char* b);

// @decomp va=0x1405109e0 symbol=Menu_SetItemVisibleByName status=cleaned name=vgui::Menu::SetItemVisibleByName subsys=vgui_and_input
extern "C" void Menu_SetItemVisibleByName(MenuSP2* self, const char* name, bool visible)
{
    for (int i = self->m_iHead; i != -1; i = self->m_pSlots[i].m_iNext)
    {
        if (V_stricmp(name, self->m_pSlots[i].m_pItem->GetName()) == 0)
        {
            self->m_pSlots[i].m_pItem->SetVisible(visible);
            self->InvalidateLayout(0, 0);
        }
    }
}
