#include <intrin.h>
// ============================================================================
// VGUI Menu, MenuItem, and MenuBar controls
// ============================================================================

#include <stdint.h>
#include <stddef.h>
#include <wchar.h>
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
#define VP256(id) VP128(id##_a) VP128(id##_b)

typedef void* VPANEL;

struct Color {
    uint32_t raw;
};

struct IMemAlloc {
    VP1(ma0)
    virtual void* Alloc(size_t nSize) = 0;                     // 0x08
    VP1(ma2)
    virtual void* Realloc(void* pMem, size_t nSize) = 0;       // 0x18
    VP1(ma4)
    virtual void Free(void* pMem) = 0;                         // 0x28
};

struct IKeyValuesSystem {
    virtual void RegisterSizeofKeyValues(int size);
    virtual void* AllocKeyValuesMemory(int size);              // 0x08
    virtual void FreeKeyValuesMemory(void* pMem);              // 0x10
    virtual int GetSymbolForString(const char* name, bool bCreate);
    virtual const char* GetStringForSymbol(int symbol);
    virtual void AddKeyValuesToMemoryLeakList(void* pMem, int name);
    virtual void RemoveKeyValuesFromMemoryLeakList(void* pMem);
    virtual void SetKeyValuesExpressionSymbol(const char* name, bool bValue);
    virtual bool GetKeyValuesExpressionSymbol(const char* name);
    virtual void _pad48();
    virtual int GetSymbolForStringCaseSensitive(int& hCaseInsensitiveSymbol, const char* name, bool bCreate); // 0x50
};

struct KeyValues {
    uint32_t m_iKeyName;
    uint32_t _pad04;
    char* m_sValue;
    wchar_t* m_wsValue;
    union {
        int m_iValue;
        void* m_pValue;
    };
    uint32_t _pad20;
    uint32_t _pad24;
    uint32_t m_iDataType;
    uint32_t _pad2c;
    KeyValues* m_pPeer;
    KeyValues* m_pSub;
    KeyValues* m_pChain;
    uint64_t _pad48;
};

struct IBorder {
    virtual void Paint(int x, int y, int x1, int y1) = 0;
};

struct IImage {
    virtual void Paint() = 0;                                  // 0x00
    virtual void SetPos(int x, int y) = 0;                     // 0x08
    virtual void GetContentSize(int& wide, int& tall) = 0;     // 0x10
    virtual void GetSize(int& wide, int& tall) = 0;            // 0x18
    virtual void SetSize(int wide, int tall) = 0;              // 0x20
    virtual void SetColor(Color col) = 0;                      // 0x28
};

struct IScheme {
    VP1(sc0)
    virtual const char* GetResourceString(const char* stringName) = 0; // 0x08
    virtual IBorder* GetBorder(const char* borderName) = 0;    // 0x10
    virtual uint32_t GetFont(const char* fontName, bool proportional) = 0; // 0x18
    VP1(sc4)
    virtual Color* GetColor(Color* out, const char* colorName, Color defaultColor) = 0; // 0x28
};

struct ISchemeManager {
    VP8(sm0)
    VP1(sm8)
    virtual IScheme* GetIScheme(uint32_t scheme) = 0;          // 0x48
};

struct Panel;
struct Menu;
struct MenuItem;
struct MenuBar;
struct MenuButton;
struct ScrollBar;

struct IPanel {
    VP2(ip0)
    virtual void SetPos(VPANEL vpanel, int x, int y) = 0;      // 0x10 (slot 2)
    VP8(ip3)
    virtual void SetSize(VPANEL vpanel, int wide, int tall) = 0; // 0x58 (slot 11)
    virtual void GetSize(VPANEL vpanel, int& wide, int& tall) = 0; // 0x60 (slot 12)
    VP16(ip13)
    VP8(ip29)
    VP4(ip37)
    VP1(ip41)
    virtual bool HasParent(VPANEL vpanel, VPANEL potentialParent) = 0; // 0x150 (slot 42)
    VP8(ip43)
    VP2(ip51)
    virtual void SetUseFallbackFont(VPANEL vpanel, bool state) = 0; // 0x1a8 (slot 53)
    VP16(ip54)
    VP8(ip70)
    virtual Panel* GetPanel(VPANEL vpanel, const char* moduleName) = 0; // 0x270 (slot 78)
};

struct ISurface {
    VP8(sf0)
    VP4(sf8)
    VP1(sf12)
    virtual void DrawSetColor(Color col) = 0;                  // 0x68 (slot 13)
    VP2(sf14)
    virtual void DrawFilledRect(int x0, int y0, int x1, int y1) = 0; // 0x80 (slot 16)
    VP16(sf17)
    VP4(sf33)
    virtual void DrawFlushText() = 0;                          // 0x128 (slot 37)
    VP32(sf38)
    VP16(sf70)
    VP2(sf86)
    virtual int GetFontTall(int font) = 0;                     // 0x2c0 (slot 88)
    VP16(sf89)
    VP8(sf105)
    VP4(sf113)
    VP2(sf117)
    virtual void ResetFontCaches() = 0;                        // 0x3b8 (slot 119)
};

struct IVGui {
    VP16(vg0)
    VP4(vg16)
    VP2(vg20)
    VP1(vg22)
    virtual void PostMessage(VPANEL target, KeyValues* params, VPANEL from, float delaySeconds) = 0; // 0xb8 (slot 23)
};

struct IInput {
    VP4(in0)
    virtual VPANEL GetFocus() = 0;                             // 0x20 (slot 4)
};

struct ILocalize {
    VP8(lc0)
    VP2(lc8)
    VP1(lc10)
    virtual const wchar_t* Find(const char* tokenName) = 0;    // 0x58 (slot 11)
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
    VP1(p25)
    virtual uint32_t GetScheme() = 0;                          // 0x0d0 (slot 26)
    virtual bool IsProportional() = 0;                         // 0x0d8 (slot 27)
    VP4(p28)
    virtual const char* GetModuleName() = 0;                   // 0x100 (slot 32)
    VP4(p33)
    VP1(p37)
    virtual void SetVisible(bool state) = 0;                   // 0x130 (slot 38)
    virtual bool IsVisible() = 0;                              // 0x138 (slot 39)
    VP2(p40)
    VP1(p42)
    virtual void PostMessage(Panel* target, KeyValues* msg, float delay) = 0; // 0x158 (slot 43)
    VP2(p44)
    virtual Panel* GetParent() = 0;                            // 0x170 (slot 46)
    virtual VPANEL GetVParent() = 0;                           // 0x178 (slot 47)
    VP1(p48)
    virtual void SetParent(Panel* newParent) = 0;              // 0x188 (slot 49)
    VP4(p50)
    virtual void AddActionSignalTarget(void* target) = 0;      // 0x1b0 (slot 54)
    VP1(p55)
    virtual void PostActionSignal(KeyValues* message) = 0;     // 0x1c0 (slot 56)
    VP4(p57)
    VP1(p61)
    virtual void SetEnabled(bool state) = 0;                   // 0x1f0 (slot 62)
    virtual bool IsEnabled() = 0;                              // 0x1f8 (slot 63)
    VP1(p64)
    virtual void MoveToFront() = 0;                            // 0x208 (slot 65)
    virtual void SetBgColor(Color col) = 0;                    // 0x210 (slot 66)
    virtual void SetFgColor(Color col) = 0;                    // 0x218 (slot 67)
    VP4(p68)
    virtual void InvalidateLayout(bool layoutNow, bool reloadScheme) = 0; // 0x240 (slot 72)
    VP1(p73)
    virtual void SetBorder(IBorder* border) = 0;               // 0x250 (slot 74)
    VP8(p75)
    VP4(p83)
    VP1(p87)
    virtual Panel* HasHotkey(wchar_t key) = 0;                 // 0x2c0 (slot 88)
    VP4(p89)
    virtual Color* GetSchemeColor(Color* out, const char* keyName, IScheme* pScheme) = 0; // 0x2e8 (slot 93)
    VP8(p94)
    VP4(p102)
    VP2(p106)
    virtual void SetKeyMode() = 0;                             // 0x360 (slot 108)
    VP16(p109)
    VP4(p125)
    VP1(p129)
    virtual void OnKeyTyped(wchar_t unichar) = 0;              // 0x410 (slot 130)
    VP8(p131)
    virtual void PerformLayout() = 0;                          // 0x458 (slot 139)
    VP2(p140)
    virtual void SetUseFallbackFont(bool state) = 0;           // 0x470 (slot 142)
    VP2(p143)
    virtual bool IsPopup() = 0;                                // 0x488 (slot 145)
    VP64(p146)
    VP16(p210)
    VP8(p226)
    VP4(p234)
    VP1(p238)
    // Next slot is 239 (0x778)

    uint8_t _pad08[0xd8];
    Color m_FgColor;          // +0x0e0
    Color m_BgColor;          // +0x0e4
    uint8_t _padE8[0x198];
};

struct ScrollBar : public Panel {
    virtual void SetValue(int value) = 0;                      // 0x778 (slot 239)
    virtual int GetValue() = 0;                                // 0x780 (slot 240)
};

struct MenuButton : public Panel {
    VP2(mb239)
    virtual void GetContentSize(int& w, int& h) = 0;           // 0x788 (slot 241)
    VP32(mb242)
    VP8(mb274)
    virtual bool IsArmed() = 0;                                // 0x8d0 (slot 282)
    virtual bool IsDepressed() = 0;                            // 0x8d8 (slot 283)
    VP16(mb284)
    VP8(mb300)
    VP4(mb308)
    virtual void SetDefaultBorder(IBorder* border) = 0;        // 0x9c0 (slot 312)
    VP8(mb313)
    VP2(mb321)
    VP1(mb323)
    virtual void SetMenu(Menu* menu) = 0;                      // 0xa20 (slot 324)
};

struct UtlLinkedListElem {
    MenuItem* m_Element;
    int m_Previous;
    int m_Next;
};

struct UtlVectorInt {
    int* m_pMemory;           // +0x00
    int64_t m_nAllocationCount; // +0x08
    int64_t m_nGrowSize;      // +0x10
    int m_Size;               // +0x18
    int _pad1c;
};

struct UtlVectorPtr {
    void** m_pMemory;         // +0x00
    int64_t m_nAllocationCount; // +0x08
    int64_t m_nGrowSize;      // +0x10
    int m_Size;               // +0x18
    int _pad1c;
};

struct Menu : public Panel {
    VP1(m239)
    virtual int AddMenuItemObj(MenuItem* item) = 0;            // 0x780 (slot 240)
    VP2(m241)
    virtual int AddMenuItemSimpleImpl(const char* name, const char* text, const char* cmd, void* target) = 0; // 0x798 (slot 243)
    VP1(m244)
    virtual int AddMenuItemStrAImpl(const char* name, const char* text, const char* cmd, void* target, KeyValues* ud) = 0; // 0x7a8 (slot 245)
    VP1(m246)
    virtual int AddMenuItemKVAImpl(const char* name, const char* text, KeyValues* msg, void* target, KeyValues* ud) = 0; // 0x7b8 (slot 247)
    VP2(m248)
    virtual int AddCheckableMenuItemSimpleImpl(const char* name, const char* text, const char* cmd, void* target) = 0; // 0x7d0 (slot 250)
    VP1(m251)
    virtual int AddCheckableMenuItemStrAImpl(const char* name, const char* text, const char* cmd, void* target, KeyValues* ud) = 0; // 0x7e0 (slot 252)
    VP1(m253)
    virtual int AddCheckableMenuItemKVAImpl(const char* name, const char* text, KeyValues* msg, void* target, KeyValues* ud) = 0; // 0x7f0 (slot 254)
    VP2(m255)
    virtual int AddCascadingMenuItemSimpleImpl(const char* name, const char* text, void* target, Menu* cascade, KeyValues* ud) = 0; // 0x808 (slot 257)
    VP1(m258)
    virtual int AddCascadingMenuItemStrAImpl(const char* name, const char* text, const char* cmd, void* target, Menu* cascade, KeyValues* ud) = 0; // 0x818 (slot 259)
    VP1(m260)
    virtual int AddCascadingMenuItemKVAImpl(const char* name, const char* text, KeyValues* msg, void* target, Menu* cascade, KeyValues* ud) = 0; // 0x828 (slot 261)
    VP16(m262)
    VP1(m278)
    virtual void ActivateItem(int itemID) = 0;                 // 0x8b8 (slot 279)
    // Wait: slot 277 is 0x8a8! Let's fix!
    // Actually 262..276 is 15 slots, 277 is SetHasHotkeys, 278 is pad, 279 is ActivateItem!
    // Wait: 261+16 = 277! Let's keep exact slot numbers below.

    int m_iMenuItemHeight;    // +0x280
    int m_iFixedWidth;        // +0x284
    int m_iMinimumWidth;      // +0x288
    int m_iNumVisibleLines;   // +0x28c
    ScrollBar* m_pScroller;   // +0x290
    UtlLinkedListElem* m_MenuItemsMemory; // +0x298
    int m_MenuItemsAllocCount;            // +0x2a0
    int m_MenuItemsGrowSize;              // +0x2a4
    uint64_t _pad2a8;                     // +0x2a8
    int m_MenuItemsHead;                  // +0x2b0
    int m_MenuItemsTail;                  // +0x2b4
    int m_MenuItemsFirstFree;             // +0x2b8
    int m_MenuItemsCount;                 // +0x2bc
    int _pad2c0;
    int m_MenuItemsMaxIndex;              // +0x2c4
    uint8_t _pad2c8[0x08];
    UtlVectorInt m_VisibleSortedItems;    // +0x2d0
    UtlVectorInt m_SortedItems;           // +0x2f0
    UtlVectorInt m_Separators;            // +0x310
    UtlVectorPtr m_SeparatorPanels;       // +0x330
    uint8_t m_Flags;                      // +0x350
    uint8_t _pad351[7];
    int m_iCurrentlySelectedItemID;       // +0x358
    int m_iInputMode;                     // +0x35c
    int m_iCheckImageWidth;               // +0x360
    int _pad364;
    int m_iAlignment;                     // +0x368
    Color m_BorderDark;                   // +0x36c
    int m_iActivatedItem;                 // +0x370
    int m_hFont;                          // +0x374
    int m_iItemTextInset;                 // +0x378
    int m_eTypeAheadMode;                 // +0x37c
    wchar_t m_szTypeAheadBuf[256];        // +0x380
    int m_iNumTypeAheadChars;             // +0x580
    int _pad584;
    double m_fLastTypeAheadTime;          // +0x588
};

struct MenuV2 : public Panel {
    VP1(m239)
    virtual int AddMenuItemObj(MenuItem* item) = 0;            // 0x780 (240)
    VP2(m241)
    virtual int AddMenuItemSimpleImpl(const char* name, const char* text, const char* cmd, void* target) = 0; // 0x798 (243)
    VP1(m244)
    virtual int AddMenuItemStrAImpl(const char* name, const char* text, const char* cmd, void* target, KeyValues* ud) = 0; // 0x7a8 (245)
    VP1(m246)
    virtual int AddMenuItemKVAImpl(const char* name, const char* text, KeyValues* msg, void* target, KeyValues* ud) = 0; // 0x7b8 (247)
    VP2(m248)
    virtual int AddCheckableMenuItemSimpleImpl(const char* name, const char* text, const char* cmd, void* target) = 0; // 0x7d0 (250)
    VP1(m251)
    virtual int AddCheckableMenuItemStrAImpl(const char* name, const char* text, const char* cmd, void* target, KeyValues* ud) = 0; // 0x7e0 (252)
    VP1(m253)
    virtual int AddCheckableMenuItemKVAImpl(const char* name, const char* text, KeyValues* msg, void* target, KeyValues* ud) = 0; // 0x7f0 (254)
    VP2(m255)
    virtual int AddCascadingMenuItemSimpleImpl(const char* name, const char* text, void* target, MenuV2* cascade, KeyValues* ud) = 0; // 0x808 (257)
    VP1(m258)
    virtual int AddCascadingMenuItemStrAImpl(const char* name, const char* text, const char* cmd, void* target, MenuV2* cascade, KeyValues* ud) = 0; // 0x818 (259)
    VP1(m260)
    virtual int AddCascadingMenuItemKVAImpl(const char* name, const char* text, KeyValues* msg, void* target, MenuV2* cascade, KeyValues* ud) = 0; // 0x828 (261)
    VP8(m262)
    VP4(m270)
    VP2(m274)
    VP1(m276)
    virtual void SetHasHotkeys(bool state) = 0;                // 0x8a8 (277)
    VP1(m278)
    virtual void ActivateItem(int itemID) = 0;                 // 0x8b8 (279)
    VP8(m280)
    VP4(m288)
    VP1(m292)
    virtual void OnHotkey(wchar_t unichar) = 0;                // 0x928 (293)
    virtual void OnKeyTypedBuffer(wchar_t unichar) = 0;        // 0x930 (294)

    int m_iMenuItemHeight;    // +0x280
    int m_iFixedWidth;        // +0x284
    int m_iMinimumWidth;      // +0x288
    int m_iNumVisibleLines;   // +0x28c
    ScrollBar* m_pScroller;   // +0x290
    UtlLinkedListElem* m_MenuItemsMemory; // +0x298
    int m_MenuItemsAllocCount;            // +0x2a0
    int m_MenuItemsGrowSize;              // +0x2a4
    uint64_t _pad2a8;                     // +0x2a8
    int m_MenuItemsHead;                  // +0x2b0
    int m_MenuItemsTail;                  // +0x2b4
    int m_MenuItemsFirstFree;             // +0x2b8
    int m_MenuItemsCount;                 // +0x2bc
    int _pad2c0;
    int m_MenuItemsMaxIndex;              // +0x2c4
    uint8_t _pad2c8[0x08];
    UtlVectorInt m_VisibleSortedItems;    // +0x2d0
    UtlVectorInt m_SortedItems;           // +0x2f0
    UtlVectorInt m_Separators;            // +0x310
    UtlVectorPtr m_SeparatorPanels;       // +0x330
    uint8_t m_Flags;                      // +0x350
    uint8_t _pad351[7];
    int m_iCurrentlySelectedItemID;       // +0x358
    int m_iInputMode;                     // +0x35c
    int m_iCheckImageWidth;               // +0x360
    int _pad364;
    int m_iAlignment;                     // +0x368
    Color m_BorderDark;                   // +0x36c
    int m_iActivatedItem;                 // +0x370
    int m_hFont;                          // +0x374
    int m_iItemTextInset;                 // +0x378
    int m_eTypeAheadMode;                 // +0x37c
    wchar_t m_szTypeAheadBuf[256];        // +0x380
    int m_iNumTypeAheadChars;             // +0x580
    int _pad584;
    double m_fLastTypeAheadTime;          // +0x588
};

struct MenuItem : public Panel {
    virtual void GetText(wchar_t* buf, int bufLen) = 0;        // 0x778 (239)
    VP2(mi240)
    virtual void SetContentAlignment(int align) = 0;           // 0x790 (242)
    VP4(mi243)
    virtual Color* GetDisabledFgColor1(Color* out) = 0;        // 0x7b8 (247)
    virtual Color* GetDisabledFgColor2(Color* out) = 0;        // 0x7c0 (248)
    VP4(mi249)
    VP1(mi253)
    virtual void SetFont(int font) = 0;                        // 0x7f0 (254)
    VP1(mi255)
    virtual void SetHotkey(wchar_t ch) = 0;                    // 0x800 (256)
    virtual wchar_t GetHotkey() = 0;                           // 0x808 (257)
    VP2(mi258)
    VP1(mi260)
    virtual void SetImageAtIndex(int idx, IImage* img, int offset) = 0; // 0x828 (261)
    VP4(mi262)
    VP2(mi266)
    VP1(mi268)
    virtual uint8_t* GetTextImage() = 0;                       // 0x868 (269)
    virtual void SetTextImageIndex(int idx) = 0;               // 0x870 (270)
    VP1(mi271)
    virtual wchar_t CalculateHotkeyW(const wchar_t* text) = 0; // 0x880 (272)
    virtual wchar_t CalculateHotkeyA(const char* text) = 0;    // 0x888 (273)
    VP4(mi274)
    VP2(mi278)
    VP1(mi280)
    virtual void SetArmed(bool state) = 0;                     // 0x8c8 (281)
    VP8(mi282)
    VP2(mi290)
    VP1(mi292)
    virtual void SetUseCaptureMouse(bool state) = 0;           // 0x928 (293)
    VP4(mi294)
    VP2(mi298)
    virtual void FireActionSignal() = 0;                       // 0x960 (300)
    VP2(mi301)
    VP1(mi303)
    virtual void SetCanBeDefaultButton(bool state) = 0;        // 0x980 (304)
    VP4(mi305)
    VP1(mi309)
    virtual Color* GetButtonFgColor(Color* out) = 0;           // 0x9b0 (310)
    VP4(mi311)
    virtual void SetCommandKV(KeyValues* msg) = 0;             // 0x9d8 (315)
    virtual void SetCommandKV2(KeyValues* msg) = 0;            // 0x9e0 (316)
    VP4(mi317)
    virtual void ArmItem() = 0;                                // 0xa08 (321)
    virtual void DisarmItem() = 0;                             // 0xa10 (322)

    int m_iContentAlignment;  // +0x280
    int _pad284;
    void* m_pTextImage;       // +0x288
    uint8_t _pad290[0x69];
    uint8_t m_b0;             // +0x2f9
    uint8_t m_b1;             // +0x2fa
    uint8_t m_b2;             // +0x2fb
    uint8_t m_b3;             // +0x2fc
    uint8_t _pad2fd[0x23];
    uint8_t m_ButtonFlags;    // +0x320
    uint8_t _pad321[0x14f];
    MenuV2* m_pCascadeMenu;   // +0x470
    uint8_t m_bCheckable;     // +0x478
    uint8_t m_bChecked;       // +0x479
    uint8_t _pad47a[6];
    IImage* m_pCascadeArrow;  // +0x480
    IImage* m_pCheck;         // +0x488
    void* m_pBlankCheck;      // +0x490
    IImage* m_pCurrentKeyBinding; // +0x498
    KeyValues* m_pUserData;   // +0x4a0
};

struct MenuBar : public Panel {
    virtual void AddButton(MenuButton* btn) = 0;               // 0x778 (239)

    MenuButton** m_pMenus;    // +0x280
    int64_t m_nMenusAlloc;    // +0x288
    int64_t m_nMenusGrow;     // +0x290
    int m_nMenusCount;        // +0x298
    int _pad29c;
    int m_nRightEdge;         // +0x2a0
};

// External globals
extern IMemAlloc* g_pMemAlloc;
extern IPanel* g_pIPanel;
extern ISchemeManager* g_pSchemeManager;
extern ISurface* g_pSurface;
extern IInput* g_pInput;
extern IVGui* g_pIVGui;
extern ILocalize* g_pLocalize;
extern uint8_t g_KeyValuesSystemBuf[64];

static __forceinline IKeyValuesSystem* KeyValuesSystem() {
    return (IKeyValuesSystem*)g_KeyValuesSystemBuf;
}

extern const void* g_CheckImageVTable;
extern const void* g_MenuItemTypeDesc;
extern const void* g_PanelTypeDesc;

// External helpers
extern IMemAlloc* CreateGlobalMemAlloc();
extern void* Panel_GetClassNameList();
extern const char* Panel_RegisterClassName(void* list, const char* name);
extern void* Panel_GetMessageMapTable();
extern void* Panel_FindOrCreateMessageMap(void* table, const char* name);
extern void* Panel_GetPanelMapTable();
extern void* Panel_FindOrCreatePanelMap(void* table, const char* name);
extern double Plat_FloatTime();

extern KeyValues* KeyValues_CtorStr(KeyValues* kv, const char* name, const char* key, const char* value);
extern KeyValues* KeyValues_CtorIntInt(KeyValues* kv, const char* name, const char* k1, int v1, const char* k2, int v2);
extern KeyValues* KeyValues_FindKey(KeyValues* kv, const char* keyName, bool bCreate);
extern void KeyValues_SetUint64(KeyValues* kv, const char* keyName, void* val);

extern void Panel_OnCommand(void* panel, const char* cmd);
extern void Panel_ApplySchemeSettings(void* panel, IScheme* pScheme);
extern void Panel_PostActionSignal(void* panel, KeyValues* msg);
extern void Button_Paint(void* btn);
extern void Button_PerformLayout(void* btn);
extern void Button_OnKeyCodeTyped(void* btn, int code);
extern void Button_FireActionSignal(void* btn);
extern void Label_GetContentSize(void* lbl, int& w, int& h);
extern void Label_SetTextW(void* lbl, const wchar_t* text, bool b);
extern void TextImage_SetText(void* img, const char* text, int a, int b);
extern void* TextImage_Ctor(void* mem, const char* text);

extern MenuItem* MenuItem_CtorA(void* mem, MenuV2* parent, const char* panelName, const char* text, MenuV2* cascadeMenu, bool checkable);
extern MenuItem* MenuItem_CtorW(void* mem, MenuV2* parent, const char* panelName, const wchar_t* text, MenuV2* cascadeMenu, bool checkable);
extern void MenuItem_SetUserData(MenuItem* item, KeyValues* kv);
extern void MenuItem_OpenCascadeMenu(MenuItem* item);
extern int Menu_AddMenuItemInternal(MenuV2* menu, MenuItem* item, const char* command, void* target, KeyValues* userData);
extern void Menu_CloseOtherMenus(MenuV2* menu, MenuItem* item);
extern void Menu_LayoutMenuTable(MenuV2* menu);
extern void Menu_MoveAlongMenuItemList(MenuV2* menu, int itemID);
extern void* MenuSeparator_Ctor(void* mem, MenuV2* parent);
extern int UtlLinkedList_AllocInternal(void* list);
extern void UtlLinkedList_Grow(void* list);
extern void UtlVectorInt_GrowVector(UtlVectorInt* vec, int64_t num);
extern void UtlVectorPtr_AddToTail(UtlVectorPtr* vec, void** elem);
extern MenuButton* MenuButton_Ctor(void* mem, MenuBar* parent, const char* name, const char* text);
extern void MenuButton_DoClick(MenuButton* btn);
extern int V_stricmp(const char* s1, const char* s2);
extern int wcsnicmp_ext(const wchar_t* s1, const wchar_t* s2, size_t n);
extern wint_t towlower_ext(wint_t c);
extern void* memmove_ext(void* dst, const void* src, size_t n);
extern void* __RTDynamicCast(void* ptr, long vfDelta, const void* srcType, const void* targetType, int isReference);

static __forceinline KeyValues* AllocKeyValuesNamed(const char* name) {
    KeyValues* kv = (KeyValues*)KeyValuesSystem()->AllocKeyValuesMemory(0x50);
    if (kv) {
        kv->m_iKeyName &= 0xFF000000u;
        ((uint8_t*)kv)[3] = 0;
        int caseInsensitiveKeyName = -1;
        kv->m_iDataType = 0;
        kv->m_pSub = nullptr;
        kv->m_pPeer = nullptr;
        kv->m_pChain = nullptr;
        kv->m_sValue = nullptr;
        kv->m_wsValue = nullptr;
        kv->m_pValue = nullptr;
        int sym = KeyValuesSystem()->GetSymbolForStringCaseSensitive(caseInsensitiveKeyName, name, true);
        kv->m_iKeyName = (kv->m_iKeyName & 0xFF000000u) | (caseInsensitiveKeyName & 0x00FFFFFFu);
        ((uint8_t*)kv)[3] = (uint8_t)sym;
        *(int16_t*)((uint8_t*)kv + 0x2a) = (int16_t)(sym >> 8);
    } else {
        kv = nullptr;
    }
    return kv;
}

static __forceinline bool Menu_IsValidItemID(MenuV2* self, int itemID) {
    if ((uint32_t)itemID >= (uint32_t)self->m_MenuItemsAllocCount)
        return false;
    if (itemID > self->m_MenuItemsMaxIndex)
        return false;
    UtlLinkedListElem* elems = self->m_MenuItemsMemory;
    // The second eight-byte slot in each entry holds the two list links.
    struct Links { int previous, next; };
    static_assert(sizeof(*elems) == 2 * sizeof(Links), "Invalid entry stride");
    auto& link = reinterpret_cast<const Links*>(elems)[static_cast<ptrdiff_t>(itemID) * 2 + 1];
    return link.previous != itemID || link.next == itemID;
}

extern "C" {

// @decomp va=0x14050db00 symbol=Menu_SetFixedWidth status=cleaned name=vgui::Menu::vfunc_273 subsys=vgui_and_input
void Menu_SetFixedWidth(MenuV2* self, int width) {
    self->m_iFixedWidth = width;
    self->InvalidateLayout(false, false);
}

// @decomp va=0x14050ee40 symbol=Menu_SetNumberOfVisibleItems status=cleaned name=vgui::Menu::vfunc_276 subsys=vgui_and_input
void Menu_SetNumberOfVisibleItems(MenuV2* self, int numItems) {
    self->m_iNumVisibleLines = numItems;
    self->InvalidateLayout(false, false);
}

// @decomp va=0x1404ba7e0 symbol=MenuBar_GetClassName status=cleaned name=vgui::MenuBar::vfunc_35 subsys=vgui_and_input
const char* MenuBar_GetClassName(MenuBar* self) {
    return Panel_RegisterClassName(Panel_GetClassNameList(), "MenuBar");
}

// @decomp va=0x1404bc370 symbol=MenuItem_GetClassName status=cleaned name=vgui::MenuItem::vfunc_35 subsys=vgui_and_input
const char* MenuItem_GetClassName(MenuItem* self) {
    return Panel_RegisterClassName(Panel_GetClassNameList(), "MenuItem");
}

// @decomp va=0x14050bd80 symbol=Menu_GetClassName status=cleaned name=vgui::Menu::vfunc_35 subsys=vgui_and_input
const char* Menu_GetClassName(MenuV2* self) {
    return Panel_RegisterClassName(Panel_GetClassNameList(), "Menu");
}

// @decomp va=0x14050d210 symbol=Menu_AddMenuItemSimple status=cleaned name=vgui::Menu::vfunc_241 subsys=vgui_and_input
int Menu_AddMenuItemSimple(MenuV2* self, const char* itemText, const char* command, void* target) {
    return self->AddMenuItemSimpleImpl(itemText, itemText, command, target);
}

// @decomp va=0x14050d570 symbol=Menu_AddCheckableMenuItemSimple status=cleaned name=vgui::Menu::vfunc_248 subsys=vgui_and_input
int Menu_AddCheckableMenuItemSimple(MenuV2* self, const char* itemText, const char* command, void* target) {
    return self->AddCheckableMenuItemSimpleImpl(itemText, itemText, command, target);
}

// @decomp va=0x1405108e0 symbol=Menu_GetMenuID status=cleaned name=vgui::Menu::vfunc_283 subsys=vgui_and_input
int Menu_GetMenuID(MenuV2* self, int index) {
    if (index < 0 || index >= self->m_SortedItems.m_Size)
        return -1;
    return self->m_SortedItems.m_pMemory[index];
}

// @decomp va=0x140510ad0 symbol=Menu_MakeScrollerVisible status=cleaned name=vgui::Menu::vfunc_288 subsys=vgui_and_input
void Menu_MakeScrollerVisible(MenuV2* self) {
    self->m_pScroller->SetVisible(true);
    self->m_Flags |= 1;
}

// @decomp va=0x140510b00 symbol=Menu_MakeScrollerInvisible status=cleaned name=vgui::Menu::vfunc_289 subsys=vgui_and_input
void Menu_MakeScrollerInvisible(MenuV2* self) {
    self->m_pScroller->SetVisible(false);
    self->m_Flags &= ~1u;
}

// @decomp va=0x140510b30 symbol=Menu_OnSliderMoved status=cleaned name=vgui::Menu::vfunc_290 subsys=vgui_and_input
void Menu_OnSliderMoved(MenuV2* self) {
    Menu_CloseOtherMenus(self, nullptr);
    self->InvalidateLayout(false, false);
    self->Repaint();
}

// @decomp va=0x14050eea0 symbol=Menu_IsValidMenuID status=cleaned name=vgui::Menu::vfunc_267 subsys=vgui_and_input
bool Menu_IsValidMenuID(MenuV2* self, int itemID) {
    return Menu_IsValidItemID(self, itemID);
}

void Menu_CalculateWidth(MenuV2* menu);

// @decomp va=0x1404bd280 size=115 status=cleaned symbol=MenuItem_RefreshParent name=vgui::MenuItem::RefreshParent subsys=vgui_and_input
void MenuItem_RefreshParent(MenuItem* self)
{
    if (!self->m_pCascadeMenu)
    {
        unsigned char flags;
        _addcarry_u8(0, static_cast<unsigned char>(self->m_ButtonFlags >> 5), 0, &flags);
        if (!(flags & 1))
            self->SetArmed(false);
    }

    auto* parent = static_cast<MenuV2*>(self->GetParent());
    if (parent)
    {
        parent->m_Flags |= 4;
        Menu_CalculateWidth(parent);
        parent->PerformLayout();
    }
    self->Repaint();
}

// @decomp va=0x1404bd1c0 symbol=MenuItem_OnKeyCodeTyped status=cleaned name=vgui::MenuItem::vfunc_131 subsys=vgui_and_input
void MenuItem_OnKeyCodeTyped(MenuItem* self, int code) {
    MenuV2* parent = (MenuV2*)self->GetParent();
    if (parent->m_iInputMode != 1 || !self->m_pCascadeMenu) {
        Button_OnKeyCodeTyped(self, code);
    }
}

// @decomp va=0x140511680 symbol=Menu_SetFont status=cleaned name=vgui::Menu::vfunc_284 subsys=vgui_and_input
void Menu_SetFont(MenuV2* self, int font) {
    self->m_hFont = font;
    if (font) {
        self->m_iMenuItemHeight = g_pSurface->GetFontTall(font) + 2;
    }
    self->InvalidateLayout(false, false);
}

// @decomp va=0x14050ef80 symbol=Menu_OnCommand status=cleaned name=vgui::Menu::vfunc_101 subsys=vgui_and_input
void Menu_OnCommand(MenuV2* self, const char* command) {
    KeyValues* mem = (KeyValues*)KeyValuesSystem()->AllocKeyValuesMemory(0x50);
    KeyValues* kv = mem ? KeyValues_CtorStr(mem, "Command", "command", command) : nullptr;
    self->PostActionSignal(kv);
    Panel_OnCommand(self, command);
}

// @decomp va=0x1404bb160 symbol=MenuBar_ApplySchemeSettings status=cleaned name=vgui::MenuBar::vfunc_94 subsys=vgui_and_input
void MenuBar_ApplySchemeSettings(MenuBar* self, IScheme* pScheme) {
    Panel_ApplySchemeSettings(self, pScheme);
    self->SetBorder(pScheme->GetBorder("ButtonBorder"));
    Color col;
    self->SetBgColor(*pScheme->GetColor(&col, "MenuBar.BgColor", self->m_BgColor));
}

// @decomp va=0x1404bad70 symbol=MenuBar_AddMenu status=cleaned name=vgui::MenuBar::vfunc_240 subsys=vgui_and_input
void MenuBar_AddMenu(MenuBar* self, const char* pMenuName, MenuV2* pMenu) {
    IMemAlloc* alloc = g_pMemAlloc;
    if (!alloc) {
        alloc = CreateGlobalMemAlloc();
        g_pMemAlloc = alloc;
    }
    void* mem = alloc->Alloc(0x498);
    MenuButton* btn = mem ? MenuButton_Ctor(mem, self, pMenuName, pMenuName) : nullptr;
    btn->SetMenu((Menu*)pMenu);
    self->AddButton(btn);
}

// @decomp va=0x1404bcf00 symbol=MenuItem_OnCursorMoved status=cleaned name=vgui::MenuItem::vfunc_107 subsys=vgui_and_input
void MenuItem_OnCursorMoved(MenuItem* self, int x, int y) {
    if (((MenuV2*)self->GetParent())->m_iInputMode == 1) {
        self->SetKeyMode();
    }
    KeyValues* mem = (KeyValues*)KeyValuesSystem()->AllocKeyValuesMemory(0x50);
    KeyValues* kv = mem ? KeyValues_CtorIntInt(mem, "OnCursorMoved", "x", x, "y", y) : nullptr;
    Panel_PostActionSignal(self, kv);
}

// @decomp va=0x14050d0a0 symbol=Menu_AddMenuItemStrA status=cleaned name=vgui::Menu::vfunc_245 subsys=vgui_and_input
int Menu_AddMenuItemStrA(MenuV2* self, const char* itemName, const char* itemText, const char* command, void* target, KeyValues* userData) {
    IMemAlloc* alloc = g_pMemAlloc;
    if (!alloc) {
        alloc = CreateGlobalMemAlloc();
        g_pMemAlloc = alloc;
    }
    void* mem = alloc->Alloc(0x4a8);
    MenuItem* item = mem ? MenuItem_CtorA(mem, self, itemName, itemText, nullptr, false) : nullptr;
    return Menu_AddMenuItemInternal(self, item, command, target, userData);
}

// @decomp va=0x14050d140 symbol=Menu_AddMenuItemStrW status=cleaned name=vgui::Menu::vfunc_244 subsys=vgui_and_input
int Menu_AddMenuItemStrW(MenuV2* self, const char* itemName, const wchar_t* itemText, const char* command, void* target, KeyValues* userData) {
    IMemAlloc* alloc = g_pMemAlloc;
    if (!alloc) {
        alloc = CreateGlobalMemAlloc();
        g_pMemAlloc = alloc;
    }
    void* mem = alloc->Alloc(0x4a8);
    MenuItem* item = mem ? MenuItem_CtorW(mem, self, itemName, itemText, nullptr, false) : nullptr;
    return Menu_AddMenuItemInternal(self, item, command, target, userData);
}

// @decomp va=0x14050d400 symbol=Menu_AddCheckableMenuItemStrA status=cleaned name=vgui::Menu::vfunc_252 subsys=vgui_and_input
int Menu_AddCheckableMenuItemStrA(MenuV2* self, const char* itemName, const char* itemText, const char* command, void* target, KeyValues* userData) {
    IMemAlloc* alloc = g_pMemAlloc;
    if (!alloc) {
        alloc = CreateGlobalMemAlloc();
        g_pMemAlloc = alloc;
    }
    void* mem = alloc->Alloc(0x4a8);
    MenuItem* item = mem ? MenuItem_CtorA(mem, self, itemName, itemText, nullptr, true) : nullptr;
    return Menu_AddMenuItemInternal(self, item, command, target, userData);
}

// @decomp va=0x14050d4a0 symbol=Menu_AddCheckableMenuItemStrW status=cleaned name=vgui::Menu::vfunc_251 subsys=vgui_and_input
int Menu_AddCheckableMenuItemStrW(MenuV2* self, const char* itemName, const wchar_t* itemText, const char* command, void* target, KeyValues* userData) {
    IMemAlloc* alloc = g_pMemAlloc;
    if (!alloc) {
        alloc = CreateGlobalMemAlloc();
        g_pMemAlloc = alloc;
    }
    void* mem = alloc->Alloc(0x4a8);
    MenuItem* item = mem ? MenuItem_CtorW(mem, self, itemName, itemText, nullptr, true) : nullptr;
    return Menu_AddMenuItemInternal(self, item, command, target, userData);
}

// @decomp va=0x14050d770 symbol=Menu_AddCascadingMenuItemStrA status=cleaned name=vgui::Menu::vfunc_259 subsys=vgui_and_input
int Menu_AddCascadingMenuItemStrA(MenuV2* self, const char* itemName, const char* itemText, const char* command, void* target, MenuV2* cascadeMenu, KeyValues* userData) {
    IMemAlloc* alloc = g_pMemAlloc;
    if (!alloc) {
        alloc = CreateGlobalMemAlloc();
        g_pMemAlloc = alloc;
    }
    void* mem = alloc->Alloc(0x4a8);
    MenuItem* item = mem ? MenuItem_CtorA(mem, self, itemName, itemText, cascadeMenu, false) : nullptr;
    return Menu_AddMenuItemInternal(self, item, command, target, userData);
}

// @decomp va=0x14050d820 symbol=Menu_AddCascadingMenuItemStrW status=cleaned name=vgui::Menu::vfunc_258 subsys=vgui_and_input
int Menu_AddCascadingMenuItemStrW(MenuV2* self, const char* itemName, const wchar_t* itemText, const char* command, void* target, MenuV2* cascadeMenu, KeyValues* userData) {
    IMemAlloc* alloc = g_pMemAlloc;
    if (!alloc) {
        alloc = CreateGlobalMemAlloc();
        g_pMemAlloc = alloc;
    }
    void* mem = alloc->Alloc(0x4a8);
    MenuItem* item = mem ? MenuItem_CtorW(mem, self, itemName, itemText, cascadeMenu, false) : nullptr;
    return Menu_AddMenuItemInternal(self, item, command, target, userData);
}

// @decomp va=0x14050d590 symbol=Menu_AddCascadingMenuItemKVA status=cleaned name=vgui::Menu::vfunc_261 subsys=vgui_and_input
int Menu_AddCascadingMenuItemKVA(MenuV2* self, const char* itemName, const char* itemText, KeyValues* message, void* target, MenuV2* cascadeMenu, KeyValues* userData) {
    IMemAlloc* alloc = g_pMemAlloc;
    if (!alloc) {
        alloc = CreateGlobalMemAlloc();
        g_pMemAlloc = alloc;
    }
    void* mem = alloc->Alloc(0x4a8);
    MenuItem* item = mem ? MenuItem_CtorA(mem, self, itemName, itemText, cascadeMenu, false) : nullptr;
    item->SetCommandKV2(message);
    item->AddActionSignalTarget(target);
    MenuItem_SetUserData(item, userData);
    return self->AddMenuItemObj(item);
}

// @decomp va=0x14050d660 symbol=Menu_AddCascadingMenuItemKVW status=cleaned name=vgui::Menu::vfunc_260 subsys=vgui_and_input
int Menu_AddCascadingMenuItemKVW(MenuV2* self, const char* itemName, const wchar_t* itemText, KeyValues* message, void* target, MenuV2* cascadeMenu, KeyValues* userData) {
    IMemAlloc* alloc = g_pMemAlloc;
    if (!alloc) {
        alloc = CreateGlobalMemAlloc();
        g_pMemAlloc = alloc;
    }
    void* mem = alloc->Alloc(0x4a8);
    MenuItem* item = mem ? MenuItem_CtorW(mem, self, itemName, itemText, cascadeMenu, false) : nullptr;
    item->SetCommandKV2(message);
    item->AddActionSignalTarget(target);
    MenuItem_SetUserData(item, userData);
    return self->AddMenuItemObj(item);
}

// @decomp va=0x14050ced0 symbol=Menu_AddMenuItemKVA status=cleaned name=vgui::Menu::vfunc_247 subsys=vgui_and_input
int Menu_AddMenuItemKVA(MenuV2* self, const char* itemName, const char* itemText, KeyValues* message, void* target, KeyValues* userData) {
    IMemAlloc* alloc = g_pMemAlloc;
    if (!alloc) {
        alloc = CreateGlobalMemAlloc();
        g_pMemAlloc = alloc;
    }
    void* mem = alloc->Alloc(0x4a8);
    MenuItem* item = mem ? MenuItem_CtorA(mem, self, itemName, itemText, nullptr, false) : nullptr;
    item->SetCommandKV2(message);
    item->AddActionSignalTarget(target);
    MenuItem_SetUserData(item, userData);
    return self->AddMenuItemObj(item);
}

// @decomp va=0x14050cfa0 symbol=Menu_AddMenuItemKVW status=cleaned name=vgui::Menu::vfunc_246 subsys=vgui_and_input
int Menu_AddMenuItemKVW(MenuV2* self, const char* itemName, const wchar_t* itemText, KeyValues* message, void* target, KeyValues* userData) {
    IMemAlloc* alloc = g_pMemAlloc;
    if (!alloc) {
        alloc = CreateGlobalMemAlloc();
        g_pMemAlloc = alloc;
    }
    void* mem = alloc->Alloc(0x4a8);
    MenuItem* item = mem ? MenuItem_CtorW(mem, self, itemName, itemText, nullptr, false) : nullptr;
    item->SetCommandKV2(message);
    item->AddActionSignalTarget(target);
    MenuItem_SetUserData(item, userData);
    return self->AddMenuItemObj(item);
}

// @decomp va=0x14050d230 symbol=Menu_AddCheckableMenuItemKVA status=cleaned name=vgui::Menu::vfunc_254 subsys=vgui_and_input
int Menu_AddCheckableMenuItemKVA(MenuV2* self, const char* itemName, const char* itemText, KeyValues* message, void* target, KeyValues* userData) {
    IMemAlloc* alloc = g_pMemAlloc;
    if (!alloc) {
        alloc = CreateGlobalMemAlloc();
        g_pMemAlloc = alloc;
    }
    void* mem = alloc->Alloc(0x4a8);
    MenuItem* item = mem ? MenuItem_CtorA(mem, self, itemName, itemText, nullptr, true) : nullptr;
    item->SetCommandKV2(message);
    item->AddActionSignalTarget(target);
    MenuItem_SetUserData(item, userData);
    return self->AddMenuItemObj(item);
}

// @decomp va=0x14050d300 symbol=Menu_AddCheckableMenuItemKVW status=cleaned name=vgui::Menu::vfunc_253 subsys=vgui_and_input
int Menu_AddCheckableMenuItemKVW(MenuV2* self, const char* itemName, const wchar_t* itemText, KeyValues* message, void* target, KeyValues* userData) {
    IMemAlloc* alloc = g_pMemAlloc;
    if (!alloc) {
        alloc = CreateGlobalMemAlloc();
        g_pMemAlloc = alloc;
    }
    void* mem = alloc->Alloc(0x4a8);
    MenuItem* item = mem ? MenuItem_CtorW(mem, self, itemName, itemText, nullptr, true) : nullptr;
    item->SetCommandKV2(message);
    item->AddActionSignalTarget(target);
    MenuItem_SetUserData(item, userData);
    return self->AddMenuItemObj(item);
}

// ============================================================================
// vgui::FrameSystemButton
// ============================================================================

struct FrameSystemMenu {
    VP32(fsm0)
    VP4(fsm32)
    VP2(fsm36)
    virtual void SetVisible(bool state) = 0;                   // 0x130 (slot 38)
    VP8(fsm39)
    VP2(fsm47)
    virtual void SetParent(void* parent) = 0;                  // 0x188 (slot 49)
    VP4(fsm50)
    virtual void AddActionSignalTarget(void* target) = 0;      // 0x1b0 (slot 54)
};

struct FrameSystemButton {
    VP4(fsb0)
    VP1(fsb4)
    virtual void Repaint() = 0;                                // 0x28 (slot 5)
    VP32(fsb6)
    VP16(fsb38)
    VP2(fsb54)
    virtual void PostActionSignal(KeyValues* msg) = 0;         // 0x1c0 (slot 56)
    VP256(fsb57)
    VP8(fsb313)
    VP1(fsb321)
    virtual void PositionMenu(FrameSystemMenu* menu) = 0;      // 0xa10 (slot 322)
    VP2(fsb323)
    virtual void CloseMenu() = 0;                              // 0xa28 (slot 325)

    uint8_t _pad008[0x468];
    FrameSystemMenu* m_pMenu;                                  // +0x470
};

extern void Button_SetSelectedBase(void* self, bool state);

// @decomp va=0x1404bb980 symbol=FrameSystemButton_OnMenuClose status=cleaned name=vgui::FrameSystemButton::vfunc_325 subsys=vgui_and_input
void FrameSystemButton_OnMenuClose(FrameSystemButton* self) {
    if (self->m_pMenu) {
        self->m_pMenu->SetVisible(false);
        Button_SetSelectedBase(self, false);
        self->Repaint();
        self->PositionMenu(self->m_pMenu);
    }
}

// @decomp va=0x1404bb910 symbol=FrameSystemButton_SetMenu status=cleaned name=vgui::FrameSystemButton::vfunc_324 subsys=vgui_and_input
void FrameSystemButton_SetMenu(FrameSystemButton* self, FrameSystemMenu* menu) {
    self->m_pMenu = menu;
    if (menu) {
        menu->SetVisible(false);
        self->m_pMenu->AddActionSignalTarget(self);
        self->m_pMenu->SetParent(self);
    }
}

// @decomp va=0x1404bbaf0 symbol=FrameSystemButton_OnMenuCloseSignal status=cleaned name=vgui::FrameSystemButton::vfunc_326 subsys=vgui_and_input
void FrameSystemButton_OnMenuCloseSignal(FrameSystemButton* self) {
    self->CloseMenu();
    KeyValues* kv = AllocKeyValuesNamed("MenuClose");
    self->PostActionSignal(kv);
}

} // extern "C"
