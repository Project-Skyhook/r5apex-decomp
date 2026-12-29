// @decomp-ltcg
// VGUI core control helpers: ListPanel column flags and comparator, MenuButton
// activation, string construction, selection notification, and focus release.

#include <string.h>
#include "tier0/platform.h"

namespace AgS4cVguiCore
{

struct VGuiPanel
{
    void** vtable;
    void Call28()
    {
        typedef void (*Fn)(VGuiPanel*);
        (*(Fn*)((u8*)vtable + 0x28))(this);
    }
    void SetAlpha(s32 alpha)
    {
        typedef void (*Fn)(VGuiPanel*, s32);
        (*(Fn*)((u8*)vtable + 0x78))(this, alpha);
    }
    void Invalidate(s32 a, s32 b)
    {
        typedef void (*Fn)(VGuiPanel*, s32, s32);
        (*(Fn*)((u8*)vtable + 0x240))(this, a, b);
    }
    void SetMenuOpen(s32 a, void* b, s32 c)
    {
        typedef void (*Fn)(VGuiPanel*, s32, void*, s32);
        (*(Fn*)((u8*)vtable + 0x828))(this, a, b, c);
    }
    void SetItemFlag(s32 col, u8 flag)
    {
        typedef void (*Fn)(VGuiPanel*, s32, u8);
        (*(Fn*)((u8*)vtable + 0x7F8))(this, col, flag);
    }
};

struct ColumnDesc
{
    u8 pad_00[0x29];
    u8 m_bFlag; // +0x29
    u8 pad_2A[0x4E];
}; // size 0x78

struct ListPanel307 : public VGuiPanel
{
    u8          pad_008[0x280];
    ColumnDesc* m_pColumns;    // +0x288
    u8          pad_290[0x40];
    u8*         m_pColOrder;   // +0x2D0
    u8          pad_2D8[0x10];
    s32         m_nNumCols;    // +0x2E8
};

struct CompareItem
{
    u8  pad_00[0x54];
    s32 m_nRow; // +0x54
    s32 m_nCol; // +0x58
};

struct MenuButtonPanel : public VGuiPanel
{
    u8    pad_008[0x480];
    void* m_pMenu; // +0x488
};

struct StdString
{
    char   m_Buf[0x10]; // +0x00
    size_t m_nLen;      // +0x10
    size_t m_nCap;      // +0x18
};

struct TreeElem
{
    u8 pad_00[0x50];
    u8 m_nFlags; // +0x50
};

struct TreeOwner : public VGuiPanel
{
    u8        pad_008[0x280];
    TreeElem* m_pElem; // +0x288
    u8        pad_290[0x66];
    u8        m_bFlag; // +0x2F6
};

struct FocusSubIface
{
    void** vtable;
    VGuiPanel* GetPrimary()
    {
        typedef VGuiPanel* (*Fn)(FocusSubIface*);
        return (*(Fn*)((u8*)vtable + 0x40))(this);
    }
    VGuiPanel* GetFallback()
    {
        typedef VGuiPanel* (*Fn)(FocusSubIface*);
        return (*(Fn*)((u8*)vtable + 0x08))(this);
    }
};

struct FocusOwner : public VGuiPanel
{
    u8            pad_008[0x280];
    FocusSubIface m_Sub; // +0x288
};

extern "C"
{
    extern void       MenuButton_Base94_1404986d0(MenuButtonPanel* self);
    extern StdString* StdString_Assign_1401e1300(StdString* self, const char* s, size_t len);
    extern void       TreeElem_Update_140501520(TreeElem* elem);
}

// @decomp va=0x1404b5a10 symbol=ListPanel_vfunc_307 status=cleaned name=vgui::ListPanel::vfunc_307 subsys=vgui_and_input
extern "C" void ListPanel_vfunc_307(ListPanel307* self, s32 col)
{
    if (col < 0 || col >= self->m_nNumCols)
        return;
    u8 idx = self->m_pColOrder[col];
    u8 flag = self->m_pColumns[idx].m_bFlag;
    self->SetItemFlag(col, flag);
}

// @decomp va=0x1404aec20 symbol=ListPanel_CompareByPos status=cleaned name=ListPanel_CompareByPos subsys=vgui_and_input
extern "C" s32 ListPanel_CompareByPos(void* ctx, const CompareItem* a, const CompareItem* b)
{
    if (a->m_nRow < b->m_nRow)
        return 1;
    if (a->m_nRow > b->m_nRow)
        return -1;
    if (a->m_nCol < b->m_nCol)
        return 1;
    if (a->m_nCol > b->m_nCol)
        return -1;
    return (a < b) ? 1 : -1;
}

// @decomp va=0x1404bbfa0 symbol=MenuButton_vfunc_94 status=cleaned name=vgui::MenuButton::vfunc_94 subsys=vgui_and_input
extern "C" void MenuButton_vfunc_94(MenuButtonPanel* self)
{
    MenuButton_Base94_1404986d0(self);
    void* menu = self->m_pMenu;
    if (menu)
        self->SetMenuOpen(1, menu, 0);
}

// @decomp va=0x1404aa3f0 symbol=VGui_StdStringCtorFromCStr status=cleaned name=VGui_StdStringCtorFromCStr subsys=vgui_and_input
extern "C" StdString* VGui_StdStringCtorFromCStr(StdString* self, const char* s)
{
    self->m_nLen = 0;
    self->m_nCap = 0x0F;
    self->m_Buf[0] = '\0';
    size_t len = strlen(s);
    StdString_Assign_1401e1300(self, s, len);
    return self;
}

// @decomp va=0x1404ae1e0 symbol=VGui_SetSelectedAndNotify status=cleaned name=VGui_SetSelectedAndNotify subsys=vgui_and_input
extern "C" void VGui_SetSelectedAndNotify(TreeOwner* self, bool selected)
{
    self->m_bFlag = selected;
    TreeElem* elem = self->m_pElem;
    elem->m_nFlags = (elem->m_nFlags & 0xFDu) | (u8)((selected ? 1 : 0) << 1);
    if (elem->m_nFlags & 0x02u)
        TreeElem_Update_140501520(elem);
    self->Invalidate(0, 0);
}

// @decomp va=0x14049f920 symbol=VGui_ReleaseFocusAndNotify status=cleaned name=shared_vfunc_49f920 subsys=vgui_and_input
extern "C" void VGui_ReleaseFocusAndNotify(FocusOwner* self)
{
    VGuiPanel* target = self->m_Sub.GetPrimary();
    if (!target)
        target = self->m_Sub.GetFallback();
    if (target && target != self)
        target->SetAlpha(0);
    self->Call28();
}

} // namespace AgS4cVguiCore
