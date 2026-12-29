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

extern "C" void AdjustColumn_1404E7EF0(SectionPanelItem*, int, int*, int*);
extern "C" void W8_Panel_GetBounds(SectionPanelItem* sec, int* x, int* y, int* w, int* h);

// @decomp va=0x1404eb5f0 symbol=SectionedListPanel_GetCellBounds status=cleaned name=vgui::SectionedListPanel::GetCellBounds subsys=vgui_and_input
extern "C" bool SectionedListPanel_GetCellBounds(SectionedListSC* self, int sectionId, int column, int* x, int* y, int* w, int* h)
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
    W8_Panel_GetBounds(sec, x, y, w, h);
    AdjustColumn_1404E7EF0(sec, column, x, w);
    return true;
}

struct MenuItemByName
{
    void** vtable;
    const char* GetName()
    {
        typedef const char* (*Fn)(MenuItemByName*);
        return (*(Fn*)((uint8_t*)vtable + 0xc0))(this);
    }
    void SetEnabled(bool b)
    {
        typedef void (*Fn)(MenuItemByName*, bool);
        (*(Fn*)((uint8_t*)vtable + 0x1f0))(this, b);
    }
};

struct MenuSlotByName
{
    MenuItemByName* m_pItem;
    uint32_t pad08;
    int32_t m_iNext;
};

struct MenuByName
{
    void** vtable;
    uint8_t pad008[0x290];
    MenuSlotByName* m_pSlots; // +0x298
    uint8_t pad2a0[0x10];
    int32_t m_iHead;       // +0x2b0

};

extern "C" int Compare_140466D30(const char* a, const char* b);

// @decomp va=0x140510900 symbol=Menu_SetItemEnabledByName status=cleaned name=vgui::Menu::SetItemEnabledByName subsys=vgui_and_input
extern "C" void Menu_SetItemEnabledByName(MenuByName* self, const char* name, bool enabled)
{
    for (int i = self->m_iHead; i != -1; i = self->m_pSlots[i].m_iNext)
    {
        if (Compare_140466D30(name, self->m_pSlots[i].m_pItem->GetName()) == 0)
        {
            self->m_pSlots[i].m_pItem->SetEnabled(enabled);
        }
    }
}
