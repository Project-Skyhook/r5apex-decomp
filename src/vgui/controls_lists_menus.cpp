// VGUI TreeView, Menu, SectionedListPanel, and scrolling interaction helpers.

#include <stdint.h>
#include <string.h>
#include "tier0/platform.h"

// Shared KeyValues system interface declaration
struct IKeyValuesSystemCMN_Shared
{
    void** vtable;
    void* AllocKeyValuesMemory(int size)
    {
        typedef void* (*Fn)(IKeyValuesSystemCMN_Shared*, int);
        return (*(Fn*)((uint8_t*)vtable + 0x08))(this, size);
    }
    int GetSymbolForString(int* pHash, const char* name, bool bCreate)
    {
        typedef int (*Fn)(IKeyValuesSystemCMN_Shared*, int*, const char*, bool);
        return (*(Fn*)((uint8_t*)vtable + 0x50))(this, pHash, name, bCreate);
    }
};
extern "C" IKeyValuesSystemCMN_Shared g_KeyValuesSystem;

// Silver-tier VGUI control methods: TreeView, Slider, and RichTextCommon.


struct IKeyValuesSystem_Local_0
{
    void** vtable;
    void* AllocKeyValuesMemory(int size)
    {
        typedef void* (*Fn)(IKeyValuesSystem_Local_0*, int);
        return (*(Fn*)((uint8_t*)vtable + 0x08))(this, size);
    }
    int GetSymbolForString(int* pHash, const char* name, bool bCreate)
    {
        typedef int (*Fn)(IKeyValuesSystem_Local_0*, int*, const char*, bool);
        return (*(Fn*)((uint8_t*)vtable + 0x50))(this, pHash, name, bCreate);
    }
};

struct KeyValuesSC
{
    uint32_t m_iKeyName;
    uint32_t pad04;
    void* m_sValue;
    void* m_wsValue;
    void* m_pPeer;
    uint64_t pad20;
    uint8_t m_iDataType;
    uint8_t m_bHasEscapeSequences;
    int16_t m_iKeyNameCaseSensitive2;
    uint32_t pad2c;
    void* m_pSub;
    void* m_pNext;
    void* m_pChain;
    uint64_t pad48;

    __forceinline KeyValuesSC(const char* name)
    {
        m_iKeyName &= 0xff000000u;
        ((uint8_t*)&m_iKeyName)[3] = 0;
        *(uint32_t*)&m_iDataType = 0;
        m_pNext = nullptr;
        m_pSub = nullptr;
        m_pChain = nullptr;
        m_sValue = nullptr;
        m_wsValue = nullptr;
        m_pPeer = nullptr;
        int hash = -1;
        int sym = g_KeyValuesSystem.GetSymbolForString(&hash, name, true);
        m_iKeyName = (m_iKeyName & 0xff000000u) | (uint32_t)(hash & 0x00ffffff);
        ((uint8_t*)&m_iKeyName)[3] = (uint8_t)sym;
        m_iKeyNameCaseSensitive2 = (int16_t)(sym >> 8);
    }

    __forceinline static void* operator new(size_t sz)
    {
        return g_KeyValuesSystem.AllocKeyValuesMemory((int)sz);
    }
};

struct TreeViewClear
{
    void** vtable;
    uint8_t pad008[0x300];
    int32_t m_nSelectedCount; // +0x308

    void PostActionSignal(KeyValuesSC* msg)
    {
        typedef void (*Fn)(TreeViewClear*, KeyValuesSC*);
        (*(Fn*)((uint8_t*)vtable + 0x1c0))(this, msg);
    }
};

// @decomp va=0x140509680 symbol=TreeView_ClearSelection status=cleaned name=vgui::TreeView::ClearSelection subsys=vgui_and_input
extern "C" void TreeView_ClearSelection(TreeViewClear* self)
{
    self->m_nSelectedCount = 0;
    self->PostActionSignal(new KeyValuesSC("TreeViewItemSelectionCleared"));
}

struct ISurfaceSC
{
    void** vtable;
    void DrawSetColor(int col)
    {
        typedef void (*Fn)(ISurfaceSC*, int);
        (*(Fn*)((uint8_t*)vtable + 0x68))(this, col);
    }
    void DrawFilledRect(int x0, int y0, int x1, int y1)
    {
        typedef void (*Fn)(ISurfaceSC*, int, int, int, int);
        (*(Fn*)((uint8_t*)vtable + 0x80))(this, x0, y0, x1, y1);
    }
    void GetScreenSize(int* w, int* h)
    {
        typedef void (*Fn)(ISurfaceSC*, int*, int*);
        (*(Fn*)((uint8_t*)vtable + 0x1b0))(this, w, h);
    }
    int GetFontTall(int font)
    {
        typedef int (*Fn)(ISurfaceSC*, int);
        return (*(Fn*)((uint8_t*)vtable + 0x2c0))(this, font);
    }
};

extern "C" ISurfaceSC* g_pSurfaceSC;

struct IBorderSC
{
    void** vtable;
    void Paint(int x0, int y0, int x1, int y1)
    {
        typedef void (*Fn)(IBorderSC*, int, int, int, int);
        (*(Fn*)((uint8_t*)vtable + 0x10))(this, x0, y0, x1, y1);
    }
};

struct SliderPaint
{
    void** vtable;
    uint8_t pad008[0xd8];
    int32_t m_BgColor;     // +0x0e0
    uint8_t pad0e4[0x198];
    int32_t m_iTrackX;     // +0x27c
    int32_t m_iTrackWidth; // +0x280
    uint8_t pad284[0x2c];
    IBorderSC* m_pBorder;  // +0x2b0

    void GetPaintSize(int* a, int* b, int* c, int* d)
    {
        typedef void (*Fn)(SliderPaint*, int*, int*, int*, int*);
        (*(Fn*)((uint8_t*)vtable + 0x828))(this, a, b, c, d);
    }
};

struct RichTextRun
{
    int32_t m_iStart;
    int32_t m_iEnd;
    uint8_t pad08[0x14];
};

struct RichTextCommonSC
{
    void** vtable;
    uint8_t pad008[0xd8];
    int32_t m_DefaultColor;      // +0x0e0
    uint8_t pad0e4[0x1ec];
    RichTextRun* m_pRuns;        // +0x2d0
    uint8_t pad2d8[0x34];
    int32_t m_iFirstLineOffset;  // +0x30c
    uint8_t pad310[4];
    int32_t m_hFont;             // +0x314
    uint8_t pad318[8];
    int32_t m_iToolsScale;       // +0x320
    int32_t m_iToolsMin;         // +0x324
    uint8_t pad328[0x28];
    uint8_t m_b350;              // +0x350
    uint8_t pad351[0x27];
    int32_t m_i378;              // +0x378
    uint8_t pad37c[4];
    int32_t m_iInsetX;           // +0x380
    int32_t m_iInsetY;           // +0x384
    uint8_t pad388[0x18];
    uint8_t m_bScrollAtBottom;   // +0x3a0
    uint8_t pad3a1[0x0b];
    int32_t m_iCurColor;         // +0x3ac
    int32_t m_iCurRunEnd;        // +0x3b0
    uint8_t m_b3b4;              // +0x3b4
    uint8_t pad3b5[3];
    int32_t m_iCurRunIdx;        // +0x3b8

    bool IsValidTextPos(int idx)
    {
        typedef bool (*Fn)(RichTextCommonSC*, int);
        return (*(Fn*)((uint8_t*)vtable + 0x8b0))(this, idx);
    }
    int GetLineHeight(int idx)
    {
        typedef int (*Fn)(RichTextCommonSC*, int);
        return (*(Fn*)((uint8_t*)vtable + 0x948))(this, idx);
    }
};

extern "C" int RichTextCommon_FindRun(RichTextCommonSC* self, int idx);

struct ICommandLineSC
{
    void** vtable;
    int CheckParm(const char* name)
    {
        typedef int (*Fn)(ICommandLineSC*, const char*);
        return (*(Fn*)((uint8_t*)vtable + 0x58))(this, name);
    }
};

extern "C" uint8_t g_bCmdLineReady;
extern "C" ICommandLineSC g_CommandLine;
extern "C" uint8_t* g_pToolsMode;

// ---------------------------------------------------------------------------

// Additional Silver-tier VGUI methods: SectionedListPanel, TreeNodeText, Menu, and Panel helpers.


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

struct IKeyValuesSystem_Local_1
{
    void** vtable;
    void* AllocKeyValuesMemory(int size)
    {
        typedef void* (*Fn)(IKeyValuesSystem_Local_1*, int);
        return (*(Fn*)((uint8_t*)vtable + 0x08))(this, size);
    }
};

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

// ---------------------------------------------------------------------------

// Silver-tier CVGui, Menu, CVGuiTree, and SectionedListPanel methods.


struct IKeyValuesSystem_Local_2
{
    void** vtable;
    void* AllocKeyValuesMemory(int size)
    {
        typedef void* (*Fn)(IKeyValuesSystem_Local_2*, int);
        return (*(Fn*)((uint8_t*)vtable + 0x08))(this, size);
    }
};

struct MenuCursorSP3
{
    void** vtable;
    uint8_t pad008[0x354];
    int32_t m_iHovered; // +0x35c

    void Repaint(int a)
    {
        typedef void (*Fn)(MenuCursorSP3*, int);
        (*(Fn*)((uint8_t*)vtable + 0x78))(this, a);
    }
    void InvalidateLayout(int a, int b)
    {
        typedef void (*Fn)(MenuCursorSP3*, int, int);
        (*(Fn*)((uint8_t*)vtable + 0x240))(this, a, b);
    }
};

extern "C" void* KeyValues_CtorInt2(void* kv, const char* name, const char* k1, int v1, const char* k2, int v2);
extern "C" void Panel_PostActionSignalSP3(MenuCursorSP3* self, void* kv);

// @decomp va=0x140510b60 symbol=Menu_OnCursorMoved status=cleaned name=vgui::Menu::OnCursorMoved subsys=vgui_and_input
extern "C" void Menu_OnCursorMoved(MenuCursorSP3* self, int x, int y)
{
    self->m_iHovered = 0;
    void* mem = g_KeyValuesSystem.AllocKeyValuesMemory(0x50);
    void* kv = mem ? KeyValues_CtorInt2(mem, "OnCursorMoved", "x", x, "y", y) : nullptr;
    Panel_PostActionSignalSP3(self, kv);
    self->Repaint(0);
    self->InvalidateLayout(0, 0);
}

struct TickSignalEntry
{
    void* m_pPanel;
    uint8_t pad08[0x48];
};

struct CVGuiTickSP3
{
    uint8_t pad00[0x68];
    TickSignalEntry** m_pSignals; // +0x68
    uint8_t pad70[0x10];
    int32_t m_nSignalCount;       // +0x80
};

extern "C" void operator_delete_sized_sp3(void* p, size_t sz);

struct UtlLLNode8
{
    int32_t m_iValue;
    uint16_t m_iPrev;
    uint16_t m_iNext;
};

struct UtlLL8
{
    UtlLLNode8* m_pMemory; // +0x00
    uint8_t pad08[0x10];
    uint16_t m_iHead;      // +0x18
    uint16_t m_iTail;      // +0x1a
    uint16_t pad1c;
    uint16_t m_iCount;     // +0x1e
};

struct UtlLLNode16
{
    void* m_pValue;
    uint16_t m_iPrev;
    uint16_t m_iNext;
    uint32_t pad0c;
};

struct UtlLL16
{
    UtlLLNode16* m_pMemory; // +0x00
    uint8_t pad08[0x10];
    uint16_t m_iHead;       // +0x18
    uint16_t m_iTail;       // +0x1a
    uint16_t pad1c;
    uint16_t m_iCount;      // +0x1e
};

struct IInputVGuiSP3
{
    void** vtable;
    int CreateContext()
    {
        typedef int (*Fn)(IInputVGuiSP3*);
        return (*(Fn*)((uint8_t*)vtable + 0x2d0))(this);
    }
};

extern "C" IInputVGuiSP3 g_InputWin32;

struct CVGuiCtxSP3
{
    uint8_t pad00[0x88];
    UtlLL8 m_Contexts;    // +0x88
    uint8_t pad0a8[0xa0];
    UtlLL16 m_PreThink;   // +0x148
};

extern "C" uint16_t UtlLL8_AllocNode(UtlLL8* list);
extern "C" void UtlLL8_Unlink(UtlLL8* list, uint16_t idx);
extern "C" uint16_t UtlLL16_AllocNode(UtlLL16* list);
extern "C" void UtlLL16_Unlink(UtlLL16* list, uint16_t idx);

struct TreeNodeSP3
{
    uint8_t pad00[0x27c];
    int32_t m_iItemIndex;
};

struct UtlVecIntSP3
{
    int32_t* m_pMemory;        // +0x00
    int64_t m_nAllocationCount;// +0x08
    uint64_t pad10;            // +0x10
    int32_t m_Size;            // +0x18
};

struct CVGuiTreeSP3
{
    uint8_t pad000[0x2f0];
    TreeNodeSP3** m_pSelected; // +0x2f0
    uint8_t pad2f8[0x10];
    int32_t m_nSelectedCount;  // +0x308
};

extern "C" void UtlVecInt_EnsureCapacity(UtlVecIntSP3* vec, int64_t count);
extern "C" void UtlVecInt_GrowVector(UtlVecIntSP3* vec);

struct IPanelSP3
{
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
    virtual void GetSize(void* vpanel, int* w, int* h); // 0x60
};

extern "C" IPanelSP3* g_pPanelSP3;

struct SectionedListSP3
{
    void** vtable;
    uint8_t pad008[0x350];
    int32_t m_iContentTall;  // +0x358
    uint8_t pad35c[0x15];
    uint8_t m_bNeedsLayout;  // +0x371

    void* GetVPanel()
    {
        typedef void* (*Fn)(SectionedListSP3*);
        return (*(Fn*)((uint8_t*)vtable + 0x00))(this);
    }
    bool IsLayoutInvalid()
    {
        typedef bool (*Fn)(SectionedListSP3*);
        return (*(Fn*)((uint8_t*)vtable + 0x2b8))(this);
    }
};

extern "C" void SectionedList_DoLayout(SectionedListSP3* self);
extern "C" void SectionedList_ComputeHeight(SectionedListSP3* self, int* pOutTall);

// ---------------------------------------------------------------------------

// Small straight-line and single-branch VGUI control helpers.


struct IKeyValuesSystem_Local_3
{
    void** vtable;
    void* AllocKeyValuesMemory(int size)
    {
        typedef void* (*Fn)(IKeyValuesSystem_Local_3*, int);
        return (*(Fn*)((uint8_t*)vtable + 0x08))(this, size);
    }
};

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

// ---------------------------------------------------------------------------

// VGUI2 control helpers: Bitmap, SectionedListPanel, and Menu.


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

// ---------------------------------------------------------------------------

namespace VguiEasyImpl
{

struct StaticReg
{
    u64 f0;
    void* f8;
    void* f10;
    void* f18;
};

extern void RegFn8();
extern void RegFn10();
extern void RegFn18();
extern StaticReg g_StaticReg;

struct OffsetPanel
{
    void* vtbl;
    int offX; // 0x08
    int offY; // 0x0C
};

struct SurfaceVt
{
    void** vtbl;
};

extern SurfaceVt* g_pSurface;

extern void* g_VguiBase;
extern void* g_VguiFallback;
extern int g_VguiInitCount;
extern void* g_VguiDep1;
extern void* g_VguiDep2;
extern void* g_VguiOut1;
extern void* g_VguiOut2;
extern void* g_VguiOut3;
extern u8 g_VguiSym1;
extern u8 g_VguiSym2;
extern u8 g_VguiSym3;

struct StrPoolDesc
{
    u8 pad0[8];
    u16 page;
    u16 offset;
};

struct PanelWithText
{
    void** vtbl;
    u8 pad8[0x318];
    u16 flags;          // 0x320
    u8 pad322[0x32];
    u32 colDefault;     // 0x354
    u32 pad358;
    u32 colDepressed;   // 0x35c
    u32 pad360;
    u32 colArmed;       // 0x364
    u8 pad368[0x0C];
    u16 textSym;        // 0x374
};

extern StrPoolDesc* g_StrDescTable;
extern char** g_StrPages;

struct TreeNode;
struct TreeParent
{
    u8 pad[0xC0];
    TreeNode* firstChild;
};

struct TreeNode
{
    u8 pad0[0x28];
    TreeParent* parent; // 0x28
    u8 pad30[0x78];
    TreeNode* prev;     // 0xA8
    TreeNode* next;     // 0xB0
    u8 padB8[0x15];
    u8 linked;          // 0xCD
};

// @decomp va=0x1404a8cd0 symbol=OffsetPanel_DrawPolyLine status=cleaned name=vgui::Image::DrawPolyLine subsys=vgui_and_input
extern "C" void OffsetPanel_DrawPolyLine(OffsetPanel* self, int* px, int* py, int count)
{
    #pragma loop(no_vector)
    for (int i = 0; i < count; ++i)
    {
        px[i] += self->offX;
        py[i] += self->offY;
    }
    typedef void (*Fn)(SurfaceVt*, int*, int*, int);
    reinterpret_cast<Fn>(g_pSurface->vtbl[0xA8 / 8])(g_pSurface, px, py, count);
}

struct SurfaceSub
{
    void** vtbl;
};

struct Win32Surface
{
    void* vtbl;
    SurfaceSub* sub;
};

struct InputCtx
{
    u8 pad0[0x540];
    int curX; // 0x540
    int curY; // 0x544
    u8 pad548[0x98];
}; // 0x5E0 bytes

struct CInputWin32
{
    u8 pad0[0x368];
    u8 defaultCtx[0x940 - 0x368];
    int activeIdx;          // 0x940
    int pad944;
    InputCtx* contexts;     // 0x948
};

extern SurfaceVt* g_pInputSurface;

struct RichLine
{
    u8 pad[0x27C];
    int endChar;
};

struct RichTextCommon
{
    u8 pad0[0x290];
    u16* textBuf;           // 0x290
    u8 pad298[0x10];
    int textLen;            // 0x2A8
    u8 pad2AC[0xAC];
    RichLine** lines;       // 0x358
    u8 pad360[0x10];
    int lineCount;          // 0x370
};

struct SecItem
{
    u8 pad[0x328];
    int id;
};

struct SectionedListPanel
{
    u8 pad0[0x328];
    SecItem** items;        // 0x328
    u8 pad330[0x10];
    int itemCount;          // 0x340
};

// @decomp va=0x1404eb5a0 symbol=SectionedList_FindItem status=cleaned name=vgui::SectionedListPanel::FindItem subsys=vgui_and_input
extern "C" int SectionedList_FindItem(SectionedListPanel* self, int id)
{
    for (int i = 0; i < self->itemCount; ++i)
    {
        if (self->items[i]->id == id)
            return i;
    }
    return -1;
}

struct ListPanel
{
    u8 pad0[0x330];
    int* ids;               // 0x330
    u8 pad338[0x10];
    int count;              // 0x348
};

} // namespace VguiEasyImpl