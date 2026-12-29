// VGUI2 control helpers: Bitmap, SectionedListPanel, and Menu.

#include <stdint.h>

struct ILocalizeBA
{
    void** vtable;
    const wchar_t* Find(const char* name)
    {
        typedef const wchar_t* (*Fn)(ILocalizeBA*, const char*);
        return (*(Fn*)((uint8_t*)vtable + 0x58))(this, name);
    }
    void ConvertANSIToUnicode(const char* ansi, wchar_t* unicode, int unicodeBufferSizeInBytes)
    {
        typedef void (*Fn)(ILocalizeBA*, const char*, wchar_t*, int);
        (*(Fn*)((uint8_t*)vtable + 0x68))(this, ansi, unicode, unicodeBufferSizeInBytes);
    }
};

extern "C" ILocalizeBA* g_pLocalizeBA2;

struct ISurfaceBA
{
    void** vtable;
    int GetTextureSize(int id)
    {
        typedef int (*Fn)(ISurfaceBA*, int);
        return (*(Fn*)((uint8_t*)vtable + 0x580))(this, id);
    }
    void DrawGetTextureSize(int id, int a, void* p)
    {
        typedef void (*Fn)(ISurfaceBA*, int, int, void*);
        (*(Fn*)((uint8_t*)vtable + 0x588))(this, id, a, p);
    }
};

extern "C" ISurfaceBA* g_pSurfaceGlobalBA;

struct BitmapBA
{
    uint8_t pad000[0x08];
    int32_t m_iId;          // +0x08
    uint8_t pad00c;
    uint8_t m_bUploaded;    // +0x0d
    uint8_t pad00e[0x26];
    uint8_t m_data[4];      // +0x34
};

// @decomp va=0x14052a210 symbol=Bitmap_IsUploadedGetSize status=cleaned name=vgui::Bitmap::vfunc_8 subsys=vgui_and_input
extern "C" int Bitmap_IsUploadedGetSize(BitmapBA* self)
{
    if (!self->m_bUploaded)
        return 0;
    return g_pSurfaceGlobalBA->GetTextureSize(self->m_iId);
}

// @decomp va=0x14052a230 symbol=Bitmap_GetTextureSize status=cleaned name=vgui::Bitmap::vfunc_9 subsys=vgui_and_input
extern "C" void Bitmap_GetTextureSize(BitmapBA* self, int a)
{
    if (self->m_bUploaded)
    {
        g_pSurfaceGlobalBA->DrawGetTextureSize(self->m_iId, a, self->m_data);
    }
}

struct SectionedListPanelBA
{
    void** vtable;
    uint8_t pad008[0x36b];
    uint8_t m_bFlag373;     // +0x373

    void SetItemText(int itemID, void* data, const wchar_t* text, int a, int b, int c)
    {
        typedef void (*Fn)(SectionedListPanelBA*, int, void*, const wchar_t*, int, int, int);
        (*(Fn*)((uint8_t*)vtable + 0x7a8))(this, itemID, data, text, a, b, c);
    }
    void SortList()
    {
        typedef void (*Fn)(SectionedListPanelBA*);
        (*(Fn*)((uint8_t*)vtable + 0x860))(this);
    }
};

// @decomp va=0x1404ea900 symbol=SectionedListPanel_SortIfDirty status=cleaned name=vgui::SectionedListPanel::vfunc_110 subsys=vgui_and_input
extern "C" void SectionedListPanel_SortIfDirty(SectionedListPanelBA* self)
{
    if (self->m_bFlag373)
        self->SortList();
}

// @decomp va=0x1404e9c60 symbol=SectionedListPanel_SetItemTextANSI status=cleaned name=vgui::SectionedListPanel::SetItemTextANSI subsys=vgui_and_input
extern "C" void SectionedListPanel_SetItemTextANSI(SectionedListPanelBA* self, int itemID, void* data, const char* text, int a, int b, int c)
{
    wchar_t unicode[64];
    const wchar_t* pwsz = g_pLocalizeBA2->Find(text);
    if (!pwsz)
    {
        g_pLocalizeBA2->ConvertANSIToUnicode(text, unicode, 128);
        pwsz = unicode;
    }
    self->SetItemText(itemID, data, pwsz, a, b, c);
}

struct MenuItemBA
{
    uint8_t pad000[0x478];
    uint8_t m_bCheckable;   // +0x478
    uint8_t m_bChecked;     // +0x479
};

struct MenuSlotBA
{
    MenuItemBA* m_pItem;
    uint64_t pad08;
};

struct MenuBA
{
    uint8_t pad000[0x298];
    MenuSlotBA* m_pSlots;   // +0x298
};

// @decomp va=0x1405113a0 symbol=Menu_SetItemChecked status=cleaned name=vgui::Menu::SetItemChecked subsys=vgui_and_input
extern "C" void Menu_SetItemChecked(MenuBA* self, int idx, bool bChecked)
{
    MenuItemBA* item = self->m_pSlots[idx].m_pItem;
    if (item->m_bCheckable)
    {
        item->m_bChecked = bChecked;
    }
}
