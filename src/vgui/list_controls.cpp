// ============================================================================
// VGUI ListPanel, ListViewPanel, and SectionedListPanel controls
// ============================================================================

#include <stdint.h>
#include <stddef.h>
#include <math.h>
#include <string.h>

#define V_CAT2(a, b) a##b
#define V_CAT(a, b) V_CAT2(a, b)
#define VP1(id)  virtual void V_CAT(_vp_, id)() = 0;
#define VP2(id)  VP1(id##_0) VP1(id##_1)
#define VP4(id)  VP2(id##_a) VP2(id##_b)
#define VP8(id)  VP4(id##_a) VP4(id##_b)
#define VP16(id) VP8(id##_a) VP8(id##_b)
#define VP32(id) VP16(id##_a) VP16(id##_b)
#define VP64(id) VP32(id##_a) VP32(id##_b)
#define VP128(id) VP64(id##_a) VP64(id##_b)

typedef void* VPANEL;

struct Color {
    uint32_t raw;
};

struct IKeyValuesSystem {
    virtual void RegisterSizeofKeyValues(int size);
    virtual void* AllocKeyValuesMemory(int size);              // 0x08
    virtual void FreeKeyValuesMemory(void* pMem);              // 0x10
    virtual int GetSymbolForString(const char* name, bool bCreate);
    virtual const char* GetStringForSymbol(int symbol);        // 0x20
};

struct KeyValues {
    uint32_t m_iKeyName;
    uint32_t _pad04;
    char* m_sValue;
    wchar_t* m_wsValue;
    union {
        int m_iValue;
        float m_flValue;
        void* m_pValue;
    };
    uint32_t _pad20;
    uint32_t _pad24;
    uint32_t m_iDataType; // +0x28 (+0x2a: int16 case-sensitive high)
    uint32_t _pad2c;
    KeyValues* m_pPeer;
    KeyValues* m_pSub;
    KeyValues* m_pChain;
    uint64_t _pad48;
};

struct IImage {
    VP1(im0)
    virtual void SetPos(int x, int y) = 0;
};

struct ImageList {
    IImage** m_pImages;        // +0x00
    uint64_t _pad08;
    uint64_t _pad10;
    int m_nCount;              // +0x18
};

struct ILocalize {
    VP8(lc0)
    VP2(lc8)
    VP1(lc10)
    virtual const wchar_t* Find(const char* tokenName) = 0;    // 0x58
    VP1(lc12)
    virtual void ConvertANSIToUnicode(const char* ansi, wchar_t* unicode, int unicodeBufferSizeInBytes) = 0; // 0x68
};

struct ISurface {
    VP64(sf0)
    VP16(sf64)
    VP8(sf80)
    virtual int GetFontTall(int font) = 0;                     // 0x2c0 (slot 88)
};

struct IPanel {
    VP8(ip0)
    VP4(ip8)
    virtual void GetSize(VPANEL vpanel, int& wide, int& tall) = 0; // 0x60 (slot 12)
    VP4(ip13)
    VP2(ip17)
    virtual void GetAbsPos(VPANEL vpanel, int& x, int& y) = 0; // 0x98 (slot 19)
    VP32(ip20)
    VP16(ip52)
    VP8(ip68)
    VP2(ip76)
    virtual struct Panel* GetPanel(VPANEL vpanel, const char* moduleName) = 0; // 0x270 (slot 78)
};

struct IVGui {
    VP16(vg0)
    VP2(vg16)
    VP1(vg18)
    virtual VPANEL HandleToPanel(uint64_t index) = 0;          // 0x98 (slot 19)
};

struct IColumnDrag {
    VP1(cd0)
    virtual void OnDragEvent(int code) = 0;                    // 0x08
};

struct Panel {
    virtual VPANEL GetVPanel() = 0;                            // 0x000 (slot 0)
    VP4(p1)
    virtual void Repaint() = 0;                                // 0x028 (slot 5)
    VP8(p6)
    VP1(p14)
    virtual void RequestFocus(int direction) = 0;              // 0x078 (slot 15)
    VP8(p16)
    virtual const char* GetName() = 0;                         // 0x0c0 (slot 24)
    VP8(p25)
    VP4(p33)
    VP1(p37)
    virtual void SetVisible(bool state) = 0;                   // 0x130 (slot 38)
    virtual bool IsVisible() = 0;                              // 0x138 (slot 39)
    VP8(p40)
    VP1(p48)
    virtual void SetParent(Panel* newParent) = 0;              // 0x188 (slot 49)
    VP4(p50)
    VP2(p54)
    virtual void PostActionSignal(KeyValues* msg) = 0;         // 0x1c0 (slot 56)
    VP8(p57)
    virtual void MoveToFront() = 0;                            // 0x208 (slot 65)
    virtual void SetBgColor(Color col) = 0;                    // 0x210 (slot 66)
    virtual void SetFgColor(Color col) = 0;                    // 0x218 (slot 67)
    VP4(p68)
    virtual void InvalidateLayout(bool layoutNow, bool reloadScheme) = 0; // 0x240 (slot 72)
    VP4(p73)
    virtual void SetPaintBackgroundEnabled(bool state) = 0;    // 0x268 (slot 77)
    VP8(p78)
    virtual void MarkForDeletion() = 0;                        // 0x2b0 (slot 86)
    virtual bool IsLayoutInvalid() = 0;                        // 0x2b8 (slot 87)
    VP16(p88)
    VP4(p104)
    VP2(p108)
    virtual void OnMouseReleased(int code) = 0;                // 0x370 (slot 110)
    VP16(p111)
    VP2(p127)
    virtual void OnKeyCodeTyped(int code) = 0;                 // 0x408 (slot 129)
    VP8(p130)
    VP2(p138)
    VP1(p140)
    virtual void SetSkipChildDuringPainting(bool state) = 0;   // 0x468 (slot 141)
    VP64(p142)
    VP32(p206)
    VP1(p238)
    // Next slot is 239 (0x778)

    uint8_t _pad08[0x148];
    IColumnDrag* m_pDragTargets[2];                            // +0x150
    uint8_t _pad160[0x120];
};

struct ScrollBar : public Panel {
    virtual void SetValue(int value) = 0;                      // 0x778 (239)
    virtual int GetValue() = 0;                                // 0x780 (240)
};

struct TextImage {
    VP1(ti0)
    virtual void SetFont(int font) = 0;                        // 0x08
    uint8_t _pad08[0x28];
    uint32_t m_iDrawWidth;                                     // +0x30
    uint32_t m_iWrapWidth;                                     // +0x34
    uint8_t m_Flags;                                           // +0x38
};

struct ColumnButton : public Panel {
    VP1(cb239)
    virtual void GetText(wchar_t* buf, int bufLen) = 0;        // 0x780 (240)
    VP8(cb241)
    VP4(cb249)
    VP2(cb253)
    VP1(cb255)
    virtual void SetHotkey(wchar_t ch) = 0;                    // 0x800 (256)
    VP4(cb257)
    virtual void SetImageAtIndex(int idx, IImage* img, int offset) = 0; // 0x828 (261)
    VP8(cb262)
    virtual void SetTextImageIndex(int idx) = 0;               // 0x870 (270)
    VP1(cb271)
    virtual wchar_t CalculateHotkeyW(const wchar_t* text) = 0; // 0x880 (272)
    virtual wchar_t CalculateHotkeyA(const char* text) = 0;    // 0x888 (273)
    VP16(cb274)
    VP4(cb290)
    VP2(cb294)
    VP1(cb296)
    virtual void SetMouseClickEnabled(int code, bool state) = 0; // 0x948 (297)
    VP16(cb298)
    VP1(cb314)
    virtual void SetCommandKV(KeyValues* msg) = 0;             // 0x9d8 (315)
    virtual void SetCommandStr(const char* cmd) = 0;           // 0x9e0 (316)

    void* _pad280;
    void* m_pTextImage;                                        // +0x288
    uint8_t _pad290[0x69];
    uint8_t m_b0;                                              // +0x2f9
    uint8_t m_b1;                                              // +0x2fa
    uint8_t m_b2;                                              // +0x2fb
    uint8_t m_b3;                                              // +0x2fc
};

struct ListPanelColumn {
    ColumnButton* m_pHeader;       // +0x00
    uint8_t _pad08[0x10];
    Panel* m_pResizer;             // +0x18
    void* m_pSortFunc;             // +0x20
    uint8_t m_bTypeIsText;         // +0x28
    uint8_t m_bHidden;             // +0x29
    uint8_t m_bUnhidable;          // +0x2a
    uint8_t _pad2b[0x4d];
};                                 // sizeof == 0x78

struct ListPanelItem {
    KeyValues* kv;                 // +0x00
    uint64_t userData;             // +0x08
};

struct UtlLinkedListElemLP {
    ListPanelItem* m_Element;
    int m_Previous;
    int m_Next;
};

struct ListPanel : public Panel {
    VP1(lp239)
    virtual void AddColumnHeaderImpl(int index, const char* colName, const char* colText, int width, int minWidth, int maxWidth, int flags) = 0; // 0x780 (240)
    VP8(lp241)
    VP2(lp249)
    VP1(lp251)
    virtual void SetSortColumn(int col) = 0;                   // 0x7e0 (252)
    virtual void SortList() = 0;                               // 0x7e8 (253)
    VP1(lp254)
    virtual void SetColumnVisible(int col, bool visible) = 0;  // 0x7f8 (255)
    VP2(lp256)
    VP1(lp258)
    virtual KeyValues* GetItem(int itemID) = 0;                // 0x818 (259)
    VP16(lp260)
    virtual int InvalidItemID() = 0;                           // 0x8a0 (276)
    VP4(lp277)
    VP2(lp281)
    VP1(lp283)
    virtual int GetSelectedItemsCount() = 0;                   // 0x8e0 (284)
    VP2(lp285)
    virtual void ClearSelectedItems() = 0;                     // 0x8f8 (287)
    VP1(lp288)
    virtual void AddSelectedItem(int itemID) = 0;              // 0x908 (289)
    virtual void SetSingleSelectedItem(int itemID) = 0;        // 0x910 (290)
    VP2(lp291)
    VP1(lp293)
    virtual bool GetCellAtPos(int x, int y, int& row, int& col) = 0; // 0x930 (294)
    VP8(lp295)
    VP4(lp303)
    VP1(lp307)
    virtual float GetRowsPerPage() = 0;                        // 0x9a0 (308)

    uint64_t _pad280;
    ListPanelColumn* m_ColumnsData; // +0x288
    uint8_t _pad290[0x40];
    uint8_t* m_CurrentColumns;     // +0x2d0
    uint8_t _pad2d8[0x10];
    int m_nCurrentColumnsCount;    // +0x2e8
    int _pad2ec;
    uint64_t _pad2f0;
    UtlLinkedListElemLP* m_DataItemsMem; // +0x2f8
    int m_DataItemsAlloc;          // +0x300
    int m_DataItemsGrow;           // +0x304
    uint64_t _pad308;
    int m_DataItemsHead;           // +0x310
    int m_DataItemsTail;           // +0x314
    int m_DataItemsFirstFree;      // +0x318
    int m_DataItemsCount;          // +0x31c
    int _pad320;
    int m_DataItemsMaxIndex;       // +0x324
    uint64_t _pad328;
    int* m_VisibleItems;           // +0x330
    uint8_t _pad338[0x10];
    int m_VisibleItemsCount;       // +0x348
    int _pad34c;
    int m_iSortColumn;             // +0x350
    int m_iSortColumnSecondary;    // +0x354
    Panel* m_pTextImage;           // +0x358 (or m_pFontTarget)
    uint8_t _pad360[0x18];
    ScrollBar* m_vbar;             // +0x378
    int m_iSelectedColumn;         // +0x380
    uint8_t m_Flags;               // +0x384 (bit 1: ascending, bit 2: sec asc, bit 3: select individual cells, bit 6: owns image list, bit 7: ignore double click)
    uint8_t _pad385[3];
    int m_iHeaderHeight;           // +0x388
    int m_iRowHeight;              // +0x38c
    int* m_SelectedItems;          // +0x390
    uint8_t _pad398[0x10];
    int m_SelectedItemsCount;      // +0x3a8
    int _pad3ac;
    int m_iLastItemSelected;       // +0x3b0
    int m_iDragRow;                // +0x3b4
    int m_iDragX;                  // +0x3b8
    int m_iDragY;                  // +0x3bc
    uint8_t m_bDragging;           // +0x3c0
    uint8_t _pad3c1[3];
    float m_flStickScroll;         // +0x3c4
    float m_flScrollAccum;         // +0x3c8
    float _pad3cc;
    float m_flDeadzone;            // +0x3d0
    uint8_t _pad3d4[0x24];
    ImageList* m_pImageList;       // +0x3f8
    void* m_pEmptyListText;        // +0x400
    uint64_t m_hEditModePanel;     // +0x408
    int m_iEditModeItemID;         // +0x410
    int m_iEditModeColumn;         // +0x414
    double m_flLastThinkTime;      // +0x418
};

struct ListViewItem : public Panel {
    uint8_t _pad280[0xb8];
    KeyValues* m_pData;            // +0x338
};

struct UtlLinkedListElemLV {
    ListViewItem* m_Element;
    int m_Previous;
    int m_Next;
};

struct ListViewPanel : public Panel {
    VP16(lv239)
    virtual void ClearSelectedItems() = 0;                     // 0x7f8 (255)

    ScrollBar* m_hbar;             // +0x280
    UtlLinkedListElemLV* m_DataItemsMem; // +0x288
    int m_DataItemsAlloc;          // +0x290
    int m_DataItemsGrow;           // +0x294
    uint64_t _pad298;
    int m_DataItemsHead;           // +0x2a0
    int m_DataItemsTail;           // +0x2a4
    int m_DataItemsFirstFree;      // +0x2a8
    int m_DataItemsCount;          // +0x2ac
    int _pad2b0;
    int m_DataItemsMaxIndex;       // +0x2b4
    uint64_t _pad2b8;
    uint8_t m_SortedItems[0x20];   // +0x2c0
    uint8_t _pad2e0[8];
    int m_iItemWidth;              // +0x2e8
    int _pad2ec;
    uint64_t _pad2f0;
    uint8_t m_SelectedItems[0x20]; // +0x2f8
};

struct SectionedItemPanel : public Panel {
    VP8(si239)
    VP4(si247)
    VP2(si251)
    VP1(si253)
    virtual void SetFont(int font) = 0;                        // 0x7f0 (254)
    VP16(si255)
    VP8(si271)
    VP2(si279)
    virtual void SetOverrideColors(bool state) = 0;            // 0x8c8 (281)

    uint8_t _pad280[0xa0];
    Color m_FgColorOverride;       // +0x320
    uint32_t _pad324;
    int m_iID;                     // +0x328
    int m_iSectionID;              // +0x32c
    uint64_t _pad330;
    KeyValues* m_pData;            // +0x338
};

struct SectionColumn {
    char m_szColumnName[32];       // +0x00
    wchar_t m_wszColumnText[64];   // +0x20
    int m_iColumnFlags;            // +0xa0
    int m_iWidth;                  // +0xa4
    int m_hFallbackFont;           // +0xa8
};                                 // sizeof == 0xac

struct SectionEntry {
    int m_iID;                     // +0x00
    int _pad04;
    SectionedItemPanel* m_pHeader; // +0x08
    SectionColumn* m_pColumns;     // +0x10
    uint64_t _pad18;
    uint64_t _pad20;
    int m_nColumnsCount;           // +0x28
    int _pad2c;
    uint64_t _pad30;
};                                 // sizeof == 0x38

struct UtlLinkedListElemSL {
    SectionedItemPanel* m_Element;
    int m_Previous;
    int m_Next;
};

struct SectionedListPanel : public Panel {
    VP4(sl239)
    VP2(sl243)
    virtual void AddColumnToSectionW(int sectionID, const char* colName, const wchar_t* colText, int colFlags, int width, int fallbackFont) = 0; // 0x7a8 (245)
    VP2(sl246)
    VP1(sl248)
    virtual void ModifyItem(int itemID, int sectionID, KeyValues* data) = 0; // 0x7c8 (249)
    VP16(sl250)
    VP4(sl266)
    VP2(sl270)
    virtual bool IsItemIDValid(int itemID) = 0;                // 0x880 (272)

    uint64_t _pad280;
    uint64_t m_hSelectedItem;      // +0x288
    uint64_t _pad290;
    SectionEntry* m_Sections;      // +0x298
    uint8_t _pad2a0[0x10];
    int m_nSectionsCount;          // +0x2b0
    int _pad2b4;
    UtlLinkedListElemSL* m_ItemsMem; // +0x2b8
    int m_ItemsAlloc;              // +0x2c0
    int m_ItemsGrow;               // +0x2c4
    uint64_t _pad2c8;
    int m_ItemsHead;               // +0x2d0
    int m_ItemsTail;               // +0x2d4
    int m_ItemsFirstFree;          // +0x2d8
    int m_ItemsCount;              // +0x2dc
    int _pad2e0;
    int m_ItemsMaxIndex;           // +0x2e4
    uint8_t _pad2e8[0x40];
    SectionedItemPanel** m_SortedItems; // +0x328
    uint8_t _pad330[0x10];
    int m_SortedItemsCount;        // +0x340
    int _pad344;
    uint64_t m_hEditModePanel;     // +0x348
    int m_iEditModeItemID;         // +0x350
    int m_iEditModeColumn;         // +0x354
    int m_iContentHeight;          // +0x358
    int _pad35c;
    ScrollBar* m_pScrollBar;       // +0x360
    uint8_t _pad368[9];
    uint8_t m_bSortNeeded;         // +0x371
    uint8_t _pad372[0x16];
    float m_flStickScroll;         // +0x388
    uint8_t _pad38c[0x14];
    float m_flDeadzone;            // +0x3a0
};

// External globals
extern IPanel* g_pIPanel;
extern IVGui* g_pIVGui;
extern ISurface* g_pSurface;
extern ILocalize* g_pLocalize;
extern uint8_t g_KeyValuesSystemBuf[64];
extern char g_szModuleName[64];

static __forceinline IKeyValuesSystem* KeyValuesSystem() {
    return (IKeyValuesSystem*)g_KeyValuesSystemBuf;
}

// External helpers
extern void TextImage_SetTextW(void* img, const wchar_t* text, int a, int b, void* c);
extern void TextImage_SetTextA(void* img, const char* text, int a, int b);
extern KeyValues* KeyValues_FindKey(KeyValues* kv, const char* key, bool bCreate);
extern KeyValues* KeyValues_CtorInt(KeyValues* kv, const char* name, const char* key, int val);
extern int KeyValues_GetInt(KeyValues* kv, const char* key, int defaultVal);
extern void ImageList_Delete(ImageList* list);
extern void SectionedListPanel_SetSelectedItemInternal(SectionedListPanel* self, SectionedItemPanel* item);
extern int SectionedListPanel_GetNewItemID(SectionedListPanel* self);
extern void SectionedListPanel_ReSortList(SectionedListPanel* self);
extern void SectionedListPanel_LayoutPanels(SectionedListPanel* self, int& tall);
extern void SectionedItem_GetColumnBounds(SectionedItemPanel* item, int col, int& x, int& w);
extern void Panel_GetBounds(Panel* p, int& x, int& y, int& w, int& h);
extern void Panel_SetSkipChildDuringPainting(Panel* p, bool state);
extern void Panel_OnCursorMoved(Panel* p, int x, int y);
extern void Panel_OnThink(Panel* p);
extern void PHandle_Set(uint64_t* handle, Panel* panel);
extern void ListPanel_UpdateSortColumn(ListPanel* self, int col);
extern TextImage* ColumnHeader_GetTextImage(ColumnButton* btn);
extern void UtlLinkedList_Unlink(void* list, int elem);
extern void UtlVectorInt_FindAndRemove(void* vec, int* elem);
extern void UtlVectorPtr_EnsureCapacity(void* vec);
extern int V_stricmp(const char* s1, const char* s2);

static __forceinline bool ListPanel_IsValidID(ListPanel* self, int id) {
    if ((uint32_t)id >= (uint32_t)self->m_DataItemsAlloc)
        return false;
    if (id > self->m_DataItemsMaxIndex)
        return false;
    UtlLinkedListElemLP* elems = self->m_DataItemsMem;
    // The second eight-byte slot in each entry holds the two list links.
    struct Links { int previous, next; };
    static_assert(sizeof(*elems) == 2 * sizeof(Links), "Invalid entry stride");
    auto& link = reinterpret_cast<const Links*>(elems)[static_cast<ptrdiff_t>(id) * 2 + 1];
    return link.previous != id || link.next == id;
}

static __forceinline bool ListView_IsValidID(ListViewPanel* self, int id) {
    if ((uint32_t)id >= (uint32_t)self->m_DataItemsAlloc)
        return false;
    if (id > self->m_DataItemsMaxIndex)
        return false;
    UtlLinkedListElemLV* elems = self->m_DataItemsMem;
    // The second eight-byte slot in each entry holds the two list links.
    struct Links { int previous, next; };
    static_assert(sizeof(*elems) == 2 * sizeof(Links), "Invalid entry stride");
    auto& link = reinterpret_cast<const Links*>(elems)[static_cast<ptrdiff_t>(id) * 2 + 1];
    return link.previous != id || link.next == id;
}

static __forceinline bool SectionedList_IsValidID(SectionedListPanel* self, int id) {
    if ((uint32_t)id >= (uint32_t)self->m_ItemsAlloc)
        return false;
    if (id > self->m_ItemsMaxIndex)
        return false;
    UtlLinkedListElemSL* elems = self->m_ItemsMem;
    // The second eight-byte slot in each entry holds the two list links.
    struct Links { int previous, next; };
    static_assert(sizeof(*elems) == 2 * sizeof(Links), "Invalid entry stride");
    auto& link = reinterpret_cast<const Links*>(elems)[static_cast<ptrdiff_t>(id) * 2 + 1];
    return link.previous != id || link.next == id;
}

static __forceinline int SectionedList_FindSectionIndexByID(SectionedListPanel* self, int sectionID) {
    for (int i = 0; i < self->m_nSectionsCount; ++i) {
        if (self->m_Sections[i].m_iID == sectionID)
            return i;
    }
    return -1;
}

extern "C" {

// @decomp va=0x1404b1160 symbol=ListPanel_IsValidItemID status=cleaned name=vgui::ListPanel::vfunc_277 subsys=vgui_and_input
bool ListPanel_IsValidItemID(ListPanel* self, int itemID) {
    return ListPanel_IsValidID(self, itemID);
}

// @decomp va=0x1404b8bc0 symbol=ListViewPanel_IsValidItemID status=cleaned name=vgui::ListViewPanel::vfunc_247 subsys=vgui_and_input
bool ListViewPanel_IsValidItemID(ListViewPanel* self, int itemID) {
    return ListView_IsValidID(self, itemID);
}

// @decomp va=0x1404eb510 symbol=SectionedListPanel_IsItemIDValid status=cleaned name=vgui::SectionedListPanel::vfunc_272 subsys=vgui_and_input
bool SectionedListPanel_IsItemIDValid(SectionedListPanel* self, int itemID) {
    return SectionedList_IsValidID(self, itemID);
}

// @decomp va=0x1404b5590 symbol=ListPanel_SetEmptyListTextW status=cleaned name=vgui::ListPanel::vfunc_296 subsys=vgui_and_input
void ListPanel_SetEmptyListTextW(ListPanel* self, const wchar_t* text) {
    TextImage_SetTextW(self->m_pEmptyListText, text, 0, 0, nullptr);
    self->Repaint();
}

// @decomp va=0x1404b0fb0 symbol=ListPanel_GetItemCurrentRow status=cleaned name=vgui::ListPanel::vfunc_261 subsys=vgui_and_input
int ListPanel_GetItemCurrentRow(ListPanel* self, int itemID) {
    for (int i = 0; i < self->m_VisibleItemsCount; ++i) {
        if (self->m_VisibleItems[i] == itemID)
            return i;
    }
    return -1;
}

// @decomp va=0x1404b3e10 symbol=ListPanel_OnMouseDoublePressed status=cleaned name=vgui::ListPanel::vfunc_111 subsys=vgui_and_input
void ListPanel_OnMouseDoublePressed(ListPanel* self, int code) {
    if (code == 0x6c) {
        self->OnMouseReleased(code);
        if (self->GetSelectedItemsCount() > 0 && (int8_t)self->m_Flags >= 0) {
            self->OnKeyCodeTyped(0x40);
        }
    }
}

// @decomp va=0x1404ea530 symbol=SectionedListPanel_GetColumnCountBySection status=cleaned name=vgui::SectionedListPanel::vfunc_258 subsys=vgui_and_input
int SectionedListPanel_GetColumnCountBySection(SectionedListPanel* self, int sectionID) {
    int idx = SectionedList_FindSectionIndexByID(self, sectionID);
    if (idx < 0)
        return 0;
    return self->m_Sections[idx].m_nColumnsCount;
}

// @decomp va=0x1404ea8b0 symbol=SectionedListPanel_ResetScrollBar status=cleaned name=vgui::SectionedListPanel::vfunc_11 subsys=vgui_and_input
void SectionedListPanel_ResetScrollBar(SectionedListPanel* self) {
    self->InvalidateLayout(false, false);
    self->m_pScrollBar->SetValue(0);
    self->InvalidateLayout(false, false);
    self->Repaint();
}

// @decomp va=0x1404eb880 symbol=SectionedListPanel_InvalidateItem status=cleaned name=vgui::SectionedListPanel::vfunc_271 subsys=vgui_and_input
void SectionedListPanel_InvalidateItem(SectionedListPanel* self, int itemID) {
    if (self->IsItemIDValid(itemID)) {
        self->m_ItemsMem[itemID].m_Element->InvalidateLayout(false, false);
        self->m_ItemsMem[itemID].m_Element->Repaint();
    }
}

// @decomp va=0x1404ea580 symbol=SectionedListPanel_GetColumnNameBySection status=cleaned name=vgui::SectionedListPanel::vfunc_259 subsys=vgui_and_input
const char* SectionedListPanel_GetColumnNameBySection(SectionedListPanel* self, int sectionID, int colIndex) {
    int idx = SectionedList_FindSectionIndexByID(self, sectionID);
    if (idx < 0 || colIndex >= self->m_Sections[idx].m_nColumnsCount)
        return nullptr;
    return self->m_Sections[idx].m_pColumns[colIndex].m_szColumnName;
}

// @decomp va=0x1404b4f50 symbol=ListPanel_OnSliderMoved status=cleaned name=vgui::ListPanel::vfunc_303 subsys=vgui_and_input
void ListPanel_OnSliderMoved(ListPanel* self) {
    int row, col;
    self->GetCellAtPos(self->m_iDragX, self->m_iDragY, row, col);
    self->m_iDragRow = row;
    self->InvalidateLayout(false, false);
    self->Repaint();
}

// @decomp va=0x1404afca0 symbol=ListPanel_SetImageList status=cleaned name=vgui::ListPanel::vfunc_283 subsys=vgui_and_input
void ListPanel_SetImageList(ListPanel* self, ImageList* imageList, bool deleteImageListWhenDone) {
    if (self->m_pImageList && (self->m_Flags & 0x40)) {
        ImageList_Delete(self->m_pImageList);
    }
    self->m_Flags &= ~0x40u;
    self->m_pImageList = imageList;
    self->m_Flags |= ((uint8_t)deleteImageListWhenDone << 6);
}

// @decomp va=0x1404ea5e0 symbol=SectionedListPanel_GetColumnTextBySection status=cleaned name=vgui::SectionedListPanel::vfunc_260 subsys=vgui_and_input
const wchar_t* SectionedListPanel_GetColumnTextBySection(SectionedListPanel* self, int sectionID, int colIndex) {
    int idx = SectionedList_FindSectionIndexByID(self, sectionID);
    if (idx < 0 || colIndex >= self->m_Sections[idx].m_nColumnsCount)
        return nullptr;
    return self->m_Sections[idx].m_pColumns[colIndex].m_wszColumnText;
}

// @decomp va=0x1404ea640 symbol=SectionedListPanel_GetColumnFlagsBySection status=cleaned name=vgui::SectionedListPanel::vfunc_261 subsys=vgui_and_input
int SectionedListPanel_GetColumnFlagsBySection(SectionedListPanel* self, int sectionID, int colIndex) {
    int idx = SectionedList_FindSectionIndexByID(self, sectionID);
    if (idx < 0 || colIndex >= self->m_Sections[idx].m_nColumnsCount)
        return 0;
    return self->m_Sections[idx].m_pColumns[colIndex].m_iColumnFlags;
}

// @decomp va=0x1404ea6a0 symbol=SectionedListPanel_GetColumnWidthBySection status=cleaned name=vgui::SectionedListPanel::vfunc_262 subsys=vgui_and_input
int SectionedListPanel_GetColumnWidthBySection(SectionedListPanel* self, int sectionID, int colIndex) {
    int idx = SectionedList_FindSectionIndexByID(self, sectionID);
    if (idx < 0 || colIndex >= self->m_Sections[idx].m_nColumnsCount)
        return 0;
    return self->m_Sections[idx].m_pColumns[colIndex].m_iWidth;
}

// @decomp va=0x1404ec130 symbol=SectionedListPanel_GetColumnFallbackFontBySection status=cleaned name=vgui::SectionedListPanel::vfunc_263 subsys=vgui_and_input
int SectionedListPanel_GetColumnFallbackFontBySection(SectionedListPanel* self, int sectionID, int colIndex) {
    int idx = SectionedList_FindSectionIndexByID(self, sectionID);
    if (idx < 0 || colIndex >= self->m_Sections[idx].m_nColumnsCount)
        return 0;
    return self->m_Sections[idx].m_pColumns[colIndex].m_hFallbackFont;
}

// @decomp va=0x1404afd10 symbol=ListPanel_AddColumnHeader status=cleaned name=vgui::ListPanel::vfunc_239 subsys=vgui_and_input
void ListPanel_AddColumnHeader(ListPanel* self, int index, const char* columnName, const char* columnText, int startingWidth, int columnFlags) {
    if ((columnFlags & 3) == 1) {
        self->AddColumnHeaderImpl(index, columnName, columnText, startingWidth, startingWidth, startingWidth, columnFlags);
    } else {
        int minWidth = startingWidth < 20 ? startingWidth : 20;
        self->AddColumnHeaderImpl(index, columnName, columnText, startingWidth, minWidth, 10000, columnFlags);
    }
}

// @decomp va=0x1404b1e10 symbol=ListPanel_SetSelectedCell status=cleaned name=vgui::ListPanel::vfunc_293 subsys=vgui_and_input
void ListPanel_SetSelectedCell(ListPanel* self, int itemID, int col) {
    if (!(self->m_Flags & 8)) {
        self->SetSingleSelectedItem(itemID);
        return;
    }
    if (ListPanel_IsValidID(self, itemID) && col >= 0 && col < self->m_nCurrentColumnsCount) {
        self->SetSingleSelectedItem(itemID);
        self->m_iSelectedColumn = col;
    }
}

// @decomp va=0x1404b5fd0 symbol=ListPanel_EnterEditMode status=cleaned name=vgui::ListPanel::vfunc_298 subsys=vgui_and_input
void ListPanel_EnterEditMode(ListPanel* self, int itemID, int column, Panel* editPanel) {
    PHandle_Set(&self->m_hEditModePanel, editPanel);
    self->m_iEditModeItemID = itemID;
    self->m_iEditModeColumn = column;
    editPanel->SetParent(self);
    editPanel->SetVisible(true);
    editPanel->RequestFocus(0);
    editPanel->MoveToFront();
    self->InvalidateLayout(false, false);
}

// @decomp va=0x1404eb8e0 symbol=SectionedListPanel_EnterEditMode status=cleaned name=vgui::SectionedListPanel::vfunc_280 subsys=vgui_and_input
void SectionedListPanel_EnterEditMode(SectionedListPanel* self, int itemID, int column, Panel* editPanel) {
    PHandle_Set(&self->m_hEditModePanel, editPanel);
    self->m_iEditModeItemID = itemID;
    self->m_iEditModeColumn = column;
    editPanel->SetParent(self);
    editPanel->SetVisible(true);
    editPanel->RequestFocus(0);
    editPanel->MoveToFront();
    self->InvalidateLayout(false, false);
}

// ============================================================================
// CVGuiTree / vgui::TreeNode
// ============================================================================

struct TreeNode;
struct CVGuiTree;

struct TreeNodeLabel {
    VP64(tnl0)
    VP2(tnl64)
    virtual void SetBgColor(Color col) = 0;                    // 0x210 (slot 66)
    virtual void SetFgColor(Color col) = 0;                    // 0x218 (slot 67)
    VP64(tnl68)
    VP2(tnl132)
    VP1(tnl134)
    virtual void Paint() = 0;                                  // 0x438 (slot 135)

    uint8_t _pad008[0x764];
    uint8_t m_bDragging;                                       // +0x76c
    uint8_t _pad76d[0x23];
    uint8_t m_bDragEnabled;                                    // +0x790
};

struct TreeNodeImagePanel {
    VP64(tni0)
    VP64(tni64)
    VP4(tni128)
    VP2(tni132)
    VP1(tni134)
    virtual void Paint() = 0;                                  // 0x438 (slot 135)
    VP64(tni136)
    VP32(tni200)
    VP8(tni232)
    virtual void SetImage(void* img) = 0;                      // 0x780 (slot 240)
};

struct TreeNodeExpandBtn {
    virtual void Paint() = 0;                                  // 0x00 (slot 0)
};

struct TreeScrollBar {
    VP32(tsb0)
    VP4(tsb32)
    VP2(tsb36)
    VP1(tsb38)
    virtual bool IsVisible() = 0;                              // 0x138 (slot 39)
    VP128(tsb40)
    VP64(tsb168)
    VP4(tsb232)
    VP2(tsb236)
    VP1(tsb238)
    virtual void SetValue(int val) = 0;                        // 0x778 (slot 239)
    virtual int GetValue() = 0;                                // 0x780 (slot 240)
    VP2(tsb241)
    VP1(tsb243)
    virtual int GetRangeWindow() = 0;                          // 0x7a0 (slot 244)
    VP4(tsb245)
    VP2(tsb249)
    VP1(tsb251)
    virtual int GetButtonPressedScrollValue() = 0;             // 0x7e0 (slot 252)
};

struct TreeSurface {
    VP64(tsf0)
    VP16(tsf64)
    VP8(tsf80)
    virtual int GetFontTall(uint32_t font) = 0;                // 0x2c0 (slot 88)
};

struct TreeInput {
    VP8(tin0)
    virtual void GetCursorPos(int& x, int& y) = 0;             // 0x40 (slot 8)
};

struct TreeIPanel {
    VP16(tip0)
    VP2(tip16)
    VP1(tip18)
    virtual void GetAbsPos(VPANEL p, int& x, int& y) = 0;      // 0x98 (slot 19)
    VP8(tip20)
    VP2(tip28)
    virtual void SetVisible(VPANEL p, bool state) = 0;         // 0xf0 (slot 30)
};

struct TreeNodeElem {
    TreeNode* m_Element;    // +0x00
    int32_t m_Previous;     // +0x08
    int32_t m_Next;         // +0x0c
};

struct TreeNode {
    virtual VPANEL GetVPanel() = 0;                            // 0x00 (slot 0)
    VP64(tn1)
    VP8(tn65)
    VP1(tn73)
    virtual void SetPaintBackgroundEnabled(bool state) = 0;    // 0x250 (slot 74)
    VP8(tn75)
    VP2(tn83)
    VP1(tn85)
    virtual void MarkForDeletion() = 0;                        // 0x2b0 (slot 86)

    uint8_t _pad008[0x28];
    uint8_t* m_pDragDataFlags;                                 // +0x30
    uint8_t _pad038[0xa8];
    Color m_FgColor;                                           // +0xe0
    Color m_BgColor;                                           // +0xe4
    uint8_t _pad0e8[0x194];
    int32_t m_ItemIndex;                                       // +0x27c
    int32_t m_ParentIndex;                                     // +0x280
    int32_t _pad284;
    KeyValues* m_pData;                                        // +0x288
    TreeNode** m_pChildren;                                    // +0x290
    uint8_t _pad298[0x10];
    int32_t m_nChildrenCount;                                  // +0x2a8
    int32_t _pad2ac;
    uint8_t m_bExpand;                                         // +0x2b0
    uint8_t _pad2b1[0x0f];
    TreeNodeLabel* m_pText;                                    // +0x2c0
    TreeNodeExpandBtn* m_pExpandImage;                         // +0x2c8
    TreeNodeImagePanel* m_pImagePanel;                         // +0x2d0
    uint8_t _pad2d8[0x08];
    CVGuiTree* m_pTreeView;                                    // +0x2e0
    int32_t m_nClickedItemAction;                              // +0x2e8
    uint8_t m_bFlags;                                          // +0x2ec
};

struct TreeImageList {
    void** m_pImages;                                          // +0x00
};

struct TreeIntVector {
    int32_t* m_pMemory;                                        // +0x00
    int64_t m_nCapacity;                                       // +0x08
    uint64_t _pad10;                                           // +0x10
    int32_t m_nSize;                                           // +0x18
};

struct CVGuiTree {
    VP64(tv0)
    VP8(tv64)
    virtual void InvalidateLayout(bool layoutNow, bool reloadScheme) = 0; // 0x240 (slot 72)
    VP128(tv73)
    VP32(tv201)
    VP8(tv233)
    VP4(tv241)
    virtual void RemoveItem(int itemIndex, bool bPromoteChildren, bool bFullDelete) = 0; // 0x7a8 (slot 245)
    VP4(tv246)
    VP1(tv250)
    virtual void ClearSelection() = 0;                         // 0x7d8 (slot 251)
    virtual void AddSelectedItem(int itemIndex, bool clearCurrentSelection, bool requestFocus, bool bMakeItemVisible) = 0; // 0x7e0 (slot 252)
    virtual void RemoveSelectedItem(int itemIndex) = 0;        // 0x7e8 (slot 253)
    VP1(tv254)
    virtual bool IsItemSelected(int itemIndex) = 0;            // 0x7f8 (slot 255)
    VP16(tv256)
    VP2(tv272)
    VP1(tv274)
    virtual uint32_t GetFont() = 0;                            // 0x898 (slot 275)
    virtual void GenerateDragDataForItem(int itemIndex, KeyValues* msg) = 0; // 0x8a0 (slot 276)
    VP1(tv277)
    virtual void OnLabelChanged(int itemIndex, const char* oldStr, const char* newStr) = 0; // 0x8b0 (slot 278)
    virtual bool IsLabelEditingAllowed() = 0;                  // 0x8b8 (slot 279)

    uint8_t _pad008[0xd8];
    Color m_FgColor;                                           // +0xe0
    Color m_BgColor;                                           // +0xe4
    uint8_t _pad0e8[0x194];
    uint8_t m_bTreeFlags;                                      // +0x27c
    uint8_t _pad27d[0x03];
    TreeNodeElem* m_NodeListMem;                               // +0x280
    int32_t m_nNodeListAlloc;                                  // +0x288
    uint8_t _pad28c[0x0c];
    int32_t m_NodeHead;                                        // +0x298
    int32_t m_NodeTail;                                        // +0x29c
    int32_t m_FirstFree;                                       // +0x2a0
    int32_t m_ElementCount;                                    // +0x2a4
    int32_t m_NumAlloced;                                      // +0x2a8
    int32_t m_MaxElementIndex;                                 // +0x2ac
    uint8_t _pad2b0[0x10];
    TreeScrollBar* m_pVertScrollBar;                           // +0x2c0
    int32_t m_nRowHeight;                                      // +0x2c8
    int32_t _pad2cc;
    TreeImageList* m_pImageList;                               // +0x2d0
    TreeNode* m_pRootNode;                                     // +0x2d8
    uint8_t _pad2e0[0x08];
    uint32_t m_hFont;                                          // +0x2e8
    int32_t _pad2ec;
    TreeNode** m_pSelectedItems;                               // +0x2f0
    uint8_t _pad2f8[0x10];
    int32_t m_nSelectedCount;                                  // +0x308
};

extern TreeSurface* g_pTreeSurface;
extern TreeInput* g_pTreeInput;
extern TreeIPanel* g_pTreeIPanel;
extern void TreeNodeLabel_SetTextA(TreeNodeLabel* lbl, const void* arg);
extern void TreeNodeLabel_SetTextW(TreeNodeLabel* lbl, const void* arg);
extern void TreeNodeLabel_SetColor(TreeNodeLabel* lbl, const void* arg);
extern void TreeNodeLabel_StartDrag(TreeNodeLabel* lbl);
extern void TreeNode_SetNodeExpanded(TreeNode* node, bool bExpand);
extern void TreeNode_SetFont(TreeNode* node, uint32_t font);
extern void TreeNode_PaintSelectBg(TreeNodeLabel* lbl, int arg);
extern void TreeNode_PaintUnselectBg(TreeNodeLabel* lbl);
extern void Panel_PaintBackground_1404C4590(void* self);
extern void Panel_ApplySchemeSettingsBase(void* self, void* pScheme);
extern void ImageList_Delete(TreeImageList* imgList);
extern const char* KeyValues_GetString(KeyValues* kv, const char* key, const char* defVal);
extern KeyValues* KeyValues_FindKeyTree(KeyValues* kv, const char* key, bool bCreate);
extern int __cdecl atoi(const char* s);
extern int __cdecl _wtoi(const wchar_t* s);
extern void TreeIntVector_EnsureCapacity(TreeIntVector* vec, int64_t cap);
extern void TreeIntVector_Grow(TreeIntVector* vec, int64_t delta);

static __forceinline bool TreeNodeList_IsValidIndex(CVGuiTree* tree, int idx) {
    if ((uint32_t)idx >= (uint32_t)tree->m_nNodeListAlloc)
        return false;
    if (idx > tree->m_MaxElementIndex)
        return false;
    TreeNodeElem* e = &tree->m_NodeListMem[idx];
    if (e->m_Previous == idx && e->m_Next != idx)
        return false;
    return true;
}

// @decomp va=0x140508b00 symbol=CVGuiTree_SelectItem status=cleaned name=CVGuiTree::vfunc_297 subsys=vgui_and_input
void CVGuiTree_SelectItem(CVGuiTree* self, int itemIndex) {
    if (!self->IsItemSelected(itemIndex))
        self->AddSelectedItem(itemIndex, true, true, true);
}

// @decomp va=0x140505620 symbol=TreeNode_PaintBackground status=cleaned name=vgui::TreeNode::vfunc_134 subsys=vgui_and_input
void TreeNode_PaintBackground(TreeNode* self) {
    if (!self->m_pText->m_bDragging) {
        if (self->m_pTreeView->IsItemSelected(self->m_ItemIndex))
            TreeNode_PaintSelectBg(self->m_pText, 0);
        else
            TreeNode_PaintUnselectBg(self->m_pText);
    }
    Panel_PaintBackground_1404C4590(self);
}

// @decomp va=0x140507b30 symbol=CVGuiTree_SetFont status=cleaned name=CVGuiTree::vfunc_249 subsys=vgui_and_input
void CVGuiTree_SetFont(CVGuiTree* self, uint32_t font) {
    if (!font)
        return;
    self->m_hFont = font;
    self->m_nRowHeight = g_pTreeSurface->GetFontTall(font) + 2;
    if (self->m_pRootNode)
        TreeNode_SetFont(self->m_pRootNode, font);
    self->InvalidateLayout(false, false);
}

// @decomp va=0x1405050f0 symbol=TreeNode_OnCreateDragData status=cleaned name=vgui::TreeNode::vfunc_166 subsys=vgui_and_input
void TreeNode_OnCreateDragData(TreeNode* self, KeyValues* msg) {
    if (!self->m_pTreeView->IsItemSelected(self->m_ItemIndex))
        self->m_pTreeView->AddSelectedItem(self->m_ItemIndex, false, true, true);
    self->m_pTreeView->GenerateDragDataForItem(self->m_ItemIndex, msg);
}

// @decomp va=0x140509250 symbol=CVGuiTree_GetScrollBarInfo status=cleaned name=CVGuiTree::vfunc_274 subsys=vgui_and_input
void CVGuiTree_GetScrollBarInfo(CVGuiTree* self, int& value, int& rangeWindow, bool& visible) {
    if (self->m_pVertScrollBar->IsVisible()) {
        value = self->m_pVertScrollBar->GetValue();
        rangeWindow = self->m_pVertScrollBar->GetRangeWindow();
        visible = true;
    } else {
        value = 0;
        rangeWindow = 0;
        visible = false;
    }
}

// @decomp va=0x140506ed0 symbol=TreeNode_OnMouseReleased status=cleaned name=vgui::TreeNode::vfunc_112 subsys=vgui_and_input
void TreeNode_OnMouseReleased(TreeNode* self, int code) {
    (void)code;
    if (self->m_nClickedItemAction == 1) {
        self->m_pTreeView->RemoveSelectedItem(self->m_ItemIndex);
    } else if (self->m_nClickedItemAction == 2) {
        self->m_pTreeView->AddSelectedItem(self->m_ItemIndex, true, true, true);
    }
    self->m_nClickedItemAction = 0;
}

} // extern "C"
