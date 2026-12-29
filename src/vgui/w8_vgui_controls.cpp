#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// VGUI controls: Panel initialization, settings, scheme, and selection logic
// ---------------------------------------------------------------------------

namespace W8Vgui
{

struct Color32
{
    u32 rgba;
};

struct IMemAlloc
{
    virtual void vf000() = 0;
    virtual void* Alloc(size_t nSize) = 0; // +0x08
    virtual void vf010() = 0;
    virtual void vf018() = 0;
    virtual void vf020() = 0;
    virtual void Free(void* pMem) = 0;     // +0x28
};

struct IKeyValuesSystem
{
    void** vtbl;
    void* AllocKeyValuesMemory(int size)
    {
        return reinterpret_cast<void*(*)(void*, int)>(vtbl[1])(this, size);
    }
    int GetSymbolForStringCaseSensitive(int& pCaseInsensitive, const char* name, bool bCreate)
    {
        return reinterpret_cast<int(*)(void*, int&, const char*, bool)>(vtbl[10])(this, pCaseInsensitive, name, bCreate);
    }
};

struct KeyValues
{
    u32 m_iKeyName; // +0x00 (24-bit sym + byte3 case sensitive high bits)
    u32 pad_04;
    union
    {
        int         m_iValue;
        float       m_flValue;
        void*       m_pValue;
        const char* m_sValue;
        const wchar_t* m_wsValue;
    };
    u8 pad_0c[0x10];
    // Real layout from disassembly:
    // +0x00: u32 keyName (low 24 bits) | (symLow8 << 24)
    // +0x08: char* m_sValue
    // +0x10: wchar_t* m_wsValue
    // +0x18: int/float m_iValue
    // +0x20: ?
    // +0x28: char m_iDataType
    // +0x2a: u16 m_iKeyNameCaseSensitive (sym >> 8)
    // +0x30: KeyValues* m_pPeer
    // +0x38: KeyValues* m_pSub
    // +0x40: KeyValues* m_pChain
    // sizeof == 0x50
};

struct KVLayout
{
    u32   m_iKeyName;    // +0x00
    u32   pad_04;        // +0x04
    const char* m_sValue;   // +0x08
    const wchar_t* m_wsValue; // +0x10
    union
    {
        int   m_iValue;  // +0x18
        float m_flValue; // +0x18
    };
    u32   pad_1c;        // +0x1c
    u64   pad_20;        // +0x20
    u8    m_iDataType;   // +0x28
    u8    m_hasEscape;   // +0x29
    u16   m_iKeyNameCS;  // +0x2a
    u32   pad_2c;        // +0x2c
    void* m_pPeer;       // +0x30
    void* m_pSub;        // +0x38
    void* m_pChain;      // +0x40
    u64   pad_48;        // +0x48
};

struct IScheme
{
    virtual void vf000() = 0;
    virtual const char* GetResourceString(const char* name) = 0;              // +0x08
    virtual void vf010() = 0;
    virtual u32 GetFont(const char* fontName, bool proportional) = 0;         // +0x18
};

struct UtlVecInt
{
    int* m_pMemory;  // +0x00
    u64  m_nAlloc;   // +0x08
    u64  m_nGrow;    // +0x10
    int  m_Size;     // +0x18
    int  pad_1c;
};

struct UtlVecPtr
{
    void** m_pMemory; // +0x00
    u64    m_nAlloc;  // +0x08
    u64    m_nGrow;   // +0x10
    int    m_Size;    // +0x18
    int    pad_1c;
};

struct TreeNode
{
    void* m_pItem;   // +0x00
    int   m_nPrev;   // +0x08
    int   m_nNext;   // +0x0c
};

struct ListPanelNode
{
    void* m_pItem;   // +0x00
    int   m_nPrev;   // +0x08
    int   m_nNext;   // +0x0c
};

struct TreeItem
{
    u8 pad_00[0x2c0];
    struct PanelBase* m_pSub; // +0x2c0
};

struct ListViewItem
{
    virtual void vf000() = 0; virtual void vf008() = 0; virtual void vf010() = 0; virtual void vf018() = 0;
    virtual void vf020() = 0;
    virtual void* GetVPanel() = 0; // +0x28
    virtual void vf030() = 0; virtual void vf038() = 0; virtual void vf040() = 0; virtual void vf048() = 0;
    virtual void vf050() = 0; virtual void vf058() = 0; virtual void vf060() = 0; virtual void vf068() = 0;
    virtual void vf070() = 0;
    virtual void InvalidateLayout(bool now) = 0; // +0x78
    virtual void vf080() = 0; virtual void vf088() = 0; virtual void vf090() = 0; virtual void vf098() = 0;
    virtual void vf0a0() = 0; virtual void vf0a8() = 0; virtual void vf0b0() = 0; virtual void vf0b8() = 0;
    virtual void vf0c0() = 0; virtual void vf0c8() = 0; virtual void vf0d0() = 0; virtual void vf0d8() = 0;
    virtual void vf0e0() = 0; virtual void vf0e8() = 0; virtual void vf0f0() = 0; virtual void vf0f8() = 0;
    virtual void vf100() = 0; virtual void vf108() = 0; virtual void vf110() = 0; virtual void vf118() = 0;
    virtual void vf120() = 0; virtual void vf128() = 0; virtual void vf130() = 0; virtual void vf138() = 0;
    virtual void vf140() = 0; virtual void vf148() = 0; virtual void vf150() = 0; virtual void vf158() = 0;
    virtual void vf160() = 0; virtual void vf168() = 0; virtual void vf170() = 0; virtual void vf178() = 0;
    virtual void vf180() = 0; virtual void vf188() = 0; virtual void vf190() = 0; virtual void vf198() = 0;
    virtual void vf1a0() = 0; virtual void vf1a8() = 0; virtual void vf1b0() = 0; virtual void vf1b8() = 0;
    virtual void vf1c0() = 0; virtual void vf1c8() = 0; virtual void vf1d0() = 0; virtual void vf1d8() = 0;
    virtual void vf1e0() = 0; virtual void vf1e8() = 0; virtual void vf1f0() = 0; virtual void vf1f8() = 0;
    virtual void vf200() = 0; virtual void vf208() = 0; virtual void vf210() = 0; virtual void vf218() = 0;
    virtual void vf220() = 0; virtual void vf228() = 0; virtual void vf230() = 0; virtual void vf238() = 0;
    virtual void Repaint(int a, int b) = 0; // +0x240

    u8 pad_008[0x340];
    u8 m_bSelected; // +0x348
};

struct PanelBase
{
    virtual void vf000() = 0; virtual void vf008() = 0; virtual void vf010() = 0; virtual void vf018() = 0;
    virtual void vf020() = 0; virtual void vf028() = 0; virtual void vf030() = 0; virtual void vf038() = 0;
    virtual void vf040() = 0; virtual void vf048() = 0; virtual void vf050() = 0; virtual void vf058() = 0;
    virtual void vf060() = 0; virtual void vf068() = 0; virtual void vf070() = 0;
    virtual void InvalidateLayout(bool now) = 0; // +0x78
    virtual void vf080() = 0; virtual void vf088() = 0; virtual void vf090() = 0; virtual void vf098() = 0;
    virtual void vf0a0() = 0; virtual void vf0a8() = 0; virtual void vf0b0() = 0; virtual void vf0b8() = 0;
    virtual void vf0c0() = 0; virtual void vf0c8() = 0; virtual void vf0d0() = 0;
    virtual bool IsProportional() = 0; // +0xd8
    virtual void vf0e0() = 0; virtual void vf0e8() = 0; virtual void vf0f0() = 0; virtual void vf0f8() = 0;
    virtual void vf100() = 0; virtual void vf108() = 0;
    virtual void ApplySchemeSettingsSub(IScheme* pScheme, bool prop) = 0; // +0x110
    virtual void vf118() = 0; virtual void vf120() = 0; virtual void vf128() = 0;
    virtual void SetVisible(bool bVisible) = 0; // +0x130
    virtual void vf138() = 0; virtual void vf140() = 0; virtual void vf148() = 0; virtual void vf150() = 0;
    virtual void vf158() = 0; virtual void vf160() = 0; virtual void vf168() = 0; virtual void vf170() = 0;
    virtual void vf178() = 0; virtual void vf180() = 0; virtual void vf188() = 0; virtual void vf190() = 0;
    virtual void vf198() = 0; virtual void vf1a0() = 0; virtual void vf1a8() = 0;
    virtual void AddActionSignalTarget(PanelBase* pTarget) = 0; // +0x1b0
    virtual void vf1b8() = 0;
    virtual void PostActionSignal(KVLayout* msg) = 0; // +0x1c0
    virtual void vf1c8() = 0; virtual void vf1d0() = 0; virtual void vf1d8() = 0; virtual void vf1e0() = 0;
    virtual void vf1e8() = 0; virtual void vf1f0() = 0; virtual void vf1f8() = 0; virtual void vf200() = 0;
    virtual void vf208() = 0;
    virtual void SetBgColor(Color32 c) = 0; // +0x210
    virtual void SetFgColor(Color32 c) = 0; // +0x218
    virtual void vf220() = 0; virtual void vf228() = 0; virtual void vf230() = 0; virtual void vf238() = 0;
    virtual void Repaint(int a, int b) = 0; // +0x240
    virtual void vf248() = 0; virtual void vf250() = 0; virtual void vf258() = 0; virtual void vf260() = 0;
    virtual void SetPaintBackgroundEnabled(bool state) = 0; // +0x268
    virtual void vf270() = 0; virtual void vf278() = 0; virtual void vf280() = 0; virtual void vf288() = 0;
    virtual void vf290() = 0; virtual void vf298() = 0; virtual void vf2a0() = 0; virtual void vf2a8() = 0;
    virtual void vf2b0() = 0; virtual void vf2b8() = 0; virtual void vf2c0() = 0; virtual void vf2c8() = 0;
    virtual void vf2d0() = 0; virtual void vf2d8() = 0;
    virtual Color32 GetSchemeColorDef(const char* keyName, Color32 defaultColor, IScheme* pScheme) = 0; // +0x2e0
    virtual Color32 GetSchemeColor(const char* keyName, IScheme* pScheme) = 0;                          // +0x2e8
    virtual void vf2f0() = 0; virtual void vf2f8() = 0; virtual void vf300() = 0; virtual void vf308() = 0;
    virtual void vf310() = 0; virtual void vf318() = 0; virtual void vf320() = 0; virtual void vf328() = 0;
    virtual void vf330() = 0; virtual void vf338() = 0; virtual void vf340() = 0; virtual void vf348() = 0;
    virtual void vf350() = 0; virtual void vf358() = 0; virtual void vf360() = 0; virtual void vf368() = 0;
    virtual void vf370() = 0; virtual void vf378() = 0; virtual void vf380() = 0; virtual void vf388() = 0;
    virtual void vf390() = 0; virtual void vf398() = 0; virtual void vf3a0() = 0; virtual void vf3a8() = 0;
    virtual void vf3b0() = 0; virtual void vf3b8() = 0; virtual void vf3c0() = 0; virtual void vf3c8() = 0;
    virtual void vf3d0() = 0; virtual void vf3d8() = 0; virtual void vf3e0() = 0; virtual void vf3e8() = 0;
    virtual void vf3f0() = 0; virtual void vf3f8() = 0; virtual void vf400() = 0; virtual void vf408() = 0;
    virtual void vf410() = 0; virtual void vf418() = 0; virtual void vf420() = 0; virtual void vf428() = 0;
    virtual void vf430() = 0; virtual void vf438() = 0; virtual void vf440() = 0; virtual void vf448() = 0;
    virtual void vf450() = 0; virtual void vf458() = 0; virtual void vf460() = 0; virtual void vf468() = 0;
    virtual void vf470() = 0; virtual void vf478() = 0; virtual void vf480() = 0; virtual void vf488() = 0;
    virtual void vf490() = 0; virtual void vf498() = 0; virtual void vf4a0() = 0; virtual void vf4a8() = 0;
    virtual void vf4b0() = 0; virtual void vf4b8() = 0; virtual void vf4c0() = 0; virtual void vf4c8() = 0;
    virtual void vf4d0() = 0; virtual void vf4d8() = 0; virtual void vf4e0() = 0; virtual void vf4e8() = 0;
    virtual void vf4f0() = 0; virtual void vf4f8() = 0; virtual void vf500() = 0; virtual void vf508() = 0;
    virtual void vf510() = 0; virtual void vf518() = 0; virtual void vf520() = 0; virtual void vf528() = 0;
    virtual void vf530() = 0; virtual void vf538() = 0; virtual void vf540() = 0; virtual void vf548() = 0;
    virtual void vf550() = 0; virtual void vf558() = 0; virtual void vf560() = 0; virtual void vf568() = 0;
    virtual void vf570() = 0; virtual void vf578() = 0; virtual void vf580() = 0; virtual void vf588() = 0;
    virtual void vf590() = 0; virtual void vf598() = 0; virtual void vf5a0() = 0; virtual void vf5a8() = 0;
    virtual void vf5b0() = 0; virtual void vf5b8() = 0; virtual void vf5c0() = 0; virtual void vf5c8() = 0;
    virtual void vf5d0() = 0; virtual void vf5d8() = 0; virtual void vf5e0() = 0; virtual void vf5e8() = 0;
    virtual void vf5f0() = 0; virtual void vf5f8() = 0; virtual void vf600() = 0; virtual void vf608() = 0;
    virtual void vf610() = 0; virtual void vf618() = 0; virtual void vf620() = 0; virtual void vf628() = 0;
    virtual void vf630() = 0; virtual void vf638() = 0; virtual void vf640() = 0; virtual void vf648() = 0;
    virtual void vf650() = 0; virtual void vf658() = 0; virtual void vf660() = 0; virtual void vf668() = 0;
    virtual void vf670() = 0; virtual void vf678() = 0; virtual void vf680() = 0; virtual void vf688() = 0;
    virtual void vf690() = 0; virtual void vf698() = 0; virtual void vf6a0() = 0; virtual void vf6a8() = 0;
    virtual void vf6b0() = 0; virtual void vf6b8() = 0; virtual void vf6c0() = 0; virtual void vf6c8() = 0;
    virtual void vf6d0() = 0; virtual void vf6d8() = 0; virtual void vf6e0() = 0; virtual void vf6e8() = 0;
    virtual void vf6f0() = 0; virtual void vf6f8() = 0; virtual void vf700() = 0; virtual void vf708() = 0;
    virtual void vf710() = 0; virtual void vf718() = 0; virtual void vf720() = 0; virtual void vf728() = 0;
    virtual void vf730() = 0; virtual void vf738() = 0; virtual void vf740() = 0; virtual void vf748() = 0;
    virtual void vf750() = 0; virtual void vf758() = 0; virtual void vf760() = 0; virtual void vf768() = 0;
    virtual void vf770() = 0; virtual void vf778() = 0; virtual void vf780() = 0; virtual void vf788() = 0;
    virtual void SetImageOrRadioAlign(int align) = 0; // +0x790
    virtual void SetContentAlignment(int align, bool reset) = 0; // +0x798
    virtual void vf7a0() = 0; virtual void vf7a8() = 0; virtual void vf7b0() = 0; virtual void vf7b8() = 0;
    virtual void vf7c0() = 0; virtual void vf7c8() = 0; virtual void vf7d0() = 0;
    virtual void MakeItemVisible() = 0; // +0x7d8
    virtual void vf7e0() = 0; virtual void vf7e8() = 0; virtual void vf7f0() = 0; virtual void vf7f8() = 0;
    virtual void vf800() = 0; virtual void vf808() = 0; virtual void vf810() = 0; virtual void vf818() = 0;
    virtual void vf820() = 0;
    virtual void SetTextImage(int idx, void* pImg, int gap) = 0; // +0x828
    virtual void vf830() = 0; virtual void vf838() = 0; virtual void vf840() = 0; virtual void vf848() = 0;
    virtual void vf850() = 0; virtual void vf858() = 0; virtual void vf860() = 0; virtual void vf868() = 0;
    virtual void SetCloseButtonVisible(bool b) = 0; // +0x870
    virtual void vf878() = 0; virtual void vf880() = 0;
    virtual void ExpandItem(int itemIndex) = 0; // +0x888
    virtual void SetMargins(int mx, int my) = 0; // +0x890
    virtual void vf898() = 0; virtual void vf8a0() = 0;
    virtual void SetMenuButtonVisible(bool b) = 0; // +0x8a8
    virtual void vf8b0() = 0; virtual void vf8b8() = 0;
    virtual void SetMoveable(bool b) = 0; // +0x8c0
    virtual void vf8c8() = 0; virtual void vf8d0() = 0; virtual void vf8d8() = 0;
    virtual int GetSelectedItemsCount() = 0; // +0x8e0
    virtual void vf8e8() = 0; virtual void vf8f0() = 0; virtual void vf8f8() = 0;
    virtual void vf900() = 0; virtual void vf908() = 0; virtual void vf910() = 0; virtual void vf918() = 0;
    virtual void vf920() = 0;
    virtual void SelectItem(int itemID, int col) = 0; // +0x928
    virtual void vf930() = 0; virtual void vf938() = 0; virtual void vf940() = 0;
    virtual void SetMouseClickEnabled(int btn, bool enabled) = 0; // +0x948
    virtual void vf950() = 0;
    virtual void SetButtonActivationType(int t) = 0; // +0x958
    virtual void vf960() = 0; virtual void vf968() = 0; virtual void vf970() = 0; virtual void vf978() = 0;
    virtual void vf980() = 0;
    virtual void SetDefaultColor(Color32 fg, Color32 bg) = 0; // +0x988
    virtual void SetArmedColor(Color32 fg, Color32 bg) = 0;   // +0x990
    virtual void vf998() = 0; virtual void vf9a0() = 0;
    virtual void SetButtonBorderEnabled(bool a, bool b) = 0;  // +0x9a8
    virtual void vf9b0() = 0; virtual void vf9b8() = 0; virtual void vf9c0() = 0; virtual void vf9c8() = 0;
    virtual void vf9d0() = 0; virtual void vf9d8() = 0;
    virtual void SetCommand(const char* cmd) = 0;             // +0x9e0
    void SetSizeable(bool b) { reinterpret_cast<void(*)(void*, bool)>((*reinterpret_cast<void***>(this))[0x890/8])(this, b); }
};

struct LabelPanel : PanelBase
{
    u8      pad_008[0x0d8];
    Color32 m_fgColor;         // +0x0e0
    Color32 m_bgColor;         // +0x0e4
    u8      pad_0e8[0x198];
    int     m_d280;            // +0x280
    u8      pad_284[0x02c];
    u64     m_p2b0;            // +0x2b0
    Color32 m_disabledFg1;     // +0x2b8
    Color32 m_disabledFg2;     // +0x2bc
    u8      pad_2c0[0x008];
    u32     m_d2c8;            // +0x2c8
    u32     pad_2cc;
    u64     m_font;            // +0x2d0 (two ints = -1)
    u64     m_p2d8;            // +0x2d8
    u64     m_p2e0;            // +0x2e0
    u64     m_p2e8;            // +0x2e8
    u64     m_p2f0;            // +0x2f0
#pragma pack(push, 1)
    u8      pad_2f8;           // +0x2f8
    u16     m_w2f9;            // +0x2f9
    u32     m_d2fb;            // +0x2fb
    u8      pad_2ff;           // +0x2ff
    u16     m_w300;            // +0x300
    u16     pad_302;
    u32     m_d304;            // +0x304
    u64     m_p308;            // +0x308
    u64     m_p310;            // +0x310
#pragma pack(pop)
    u64     m_pad_318;         // pads LabelPanel to 0x320
};

struct ButtonPanel : LabelPanel
{
    u16     m_flags;           // +0x320 (after LabelPanel ending at 0x318? wait: LabelPanel ends at 0x318 + 8 vptr = 0x320!)
    u16     pad_322;
    u32     m_d324;            // +0x324
    u64     m_p328;            // +0x328
    u64     pad_330;
    u64     m_p338;            // +0x338
    u64     m_p340;            // +0x340
    u64     m_p348;            // +0x348
    Color32 m_defFg;           // +0x350
    Color32 m_defBg;           // +0x354
    Color32 m_armFg;           // +0x358
    Color32 m_armBg;           // +0x35c
    Color32 m_depFg;           // +0x360
    Color32 m_depBg;           // +0x364
    Color32 m_kbdFocus;        // +0x368
    Color32 m_blinkFg;         // +0x36c
    int     m_n370;            // +0x370
    u16     m_w374;            // +0x374
    u8      m_b376;            // +0x376
    u8      m_b377;            // +0x377
    u8      pad_378[0x0e8];
    u32     m_d460;            // +0x460
    int     m_n464;            // +0x464
};

struct RadioButtonPanel : ButtonPanel
{
#pragma pack(push, 1)
    u8      pad_468[0x003];
    Color32 m_selectedText;    // +0x46b
    u8      pad_46f[0x009];
    PanelBase* m_pRadioImage;  // +0x478
    u32     pad_480;
    Color32 m_selFg;           // +0x484
#pragma pack(pop)
};

struct RichTextPanel : PanelBase
{
    u8      pad_008[0x0d8];
    Color32 m_fgColor;         // +0x0e0
    u8      pad_0e4[0x230];
    u32     m_hFont;           // +0x314
    u32     m_hFontUnderline;  // +0x318
    u8      pad_31c[0x02c];
    Color32 m_selBg;           // +0x348
    Color32 m_selFg;           // +0x34c
};

struct PanelListPanelObj : PanelBase
{
    u8 pad_008[0x2f8];
    u8 m_bShowScrollBar;      // +0x300
    u8 m_bAllowMouseWheel;    // +0x301
    u8 m_bSetChildPanelWidth; // +0x302
};

struct MsgBoxLabel
{
    u8 pad_00[0x4b8];
    u8 m_b4b8; // +0x4b8
};

struct MsgBoxPanel : PanelBase
{
    u8           pad_008[0x360];
    MsgBoxLabel* m_pMessageLabel; // +0x368
    u8           pad_370[0x048];
    PanelBase*   m_pOkButton;     // +0x3b8
    PanelBase*   m_pCancelButton; // +0x3c0
    u8           pad_3c8[0x010];
    u64          m_p3d8;          // +0x3d8
    u64          m_p3e0;          // +0x3e0
    u64          m_p3e8;          // +0x3e8
    u8           m_flags;         // +0x3f0
};

struct TreeViewPanel : PanelBase
{
    u8        pad_008[0x278];
    TreeNode* m_pNodes;        // +0x280
    u32       m_nNodeAlloc;    // +0x288
    u8        pad_28c[0x020];
    int       m_nNodeMax;      // +0x2ac
    u8        pad_2b0[0x040];
    UtlVecPtr m_SelectedItems; // +0x2f0 (count at +0x308)
    u8        pad_310[0x008];
    int       m_nLastSelected; // +0x318
};

struct ListPanelObj : PanelBase
{
    u8             pad_008[0x2f0];
    ListPanelNode* m_pNodes;      // +0x2f8
    u32            m_nNodeAlloc;  // +0x300
    u8             pad_304[0x020];
    int            m_nNodeMax;    // +0x324
    u8             pad_328[0x008];
    int*           m_pSortedRows; // +0x330
    u8             pad_338[0x010];
    int            m_nRowCount;   // +0x348
    u8             pad_34c[0x034];
    int            m_nActiveCol;  // +0x380
    u8             pad_384[0x00c];
    int*           m_pSelItems;   // +0x390
    u8             pad_398[0x010];
    int            m_nSelCount;   // +0x3a8
    int            pad_3ac;
    int            m_nFocusItem;  // +0x3b0
};

struct ListViewPanelObj : PanelBase
{
    u8             pad_008[0x280];
    ListPanelNode* m_pNodes;      // +0x288
    u8             pad_290[0x068];
    UtlVecInt      m_Selected;    // +0x2f8 (count at +0x310)
    int            m_nLastSel;    // +0x318
    int            m_nSelAnchor;  // +0x31c
};

} // namespace W8Vgui

using namespace W8Vgui;

extern "C"
{
    extern IMemAlloc* g_pMemAlloc_w8v;
    extern IKeyValuesSystem g_KVSystem_w8v;

    IMemAlloc* w8v_create_memalloc();
    void w8v_add_color_override(PanelBase* pPanel, Color32* pColor, const char* name);
    void w8v_apply_settings_base(PanelBase* pPanel, KVLayout* pKV);
    void w8v_button_apply_scheme(PanelBase* pPanel, IScheme* pScheme);
    void w8v_panel_apply_scheme(PanelBase* pPanel, IScheme* pScheme);
    void w8v_panel_on_key_pressed(PanelBase* pPanel, int code);
    KVLayout* w8v_kv_find(KVLayout* pKV, const char* name, bool bCreate);
    KVLayout* w8v_kv_ctor_int(KVLayout* pKV, const char* name, const char* key, int val);
    KVLayout* w8v_kv_ctor_int2(KVLayout* pKV, const char* name, const char* k1, int v1, const char* k2, int v2);
    void* w8v_msgbox_ctor(void* pMem, const char* title, const char* text, void* pParent);
    void* w8v_button_ctor(void* pMem, PanelBase* pParent, const char* name, const char* text, void* pTarget, const char* cmd);
    void w8v_vec_remove(UtlVecPtr* pVec, int idx);
    void w8v_vec_grow(UtlVecPtr* pVec);
    void w8v_vecint_ensure(UtlVecInt* pVec, int count);
    void w8v_listview_item_changed(ListViewItem* pItem);
    int w8v_atoi(const char* s);
    int w8v_wtoi(const wchar_t* s);
}

static inline IMemAlloc* w8v_memalloc()
{
    IMemAlloc* p = g_pMemAlloc_w8v;
    if (!p)
    {
        p = w8v_create_memalloc();
        g_pMemAlloc_w8v = p;
    }
    return p;
}

static __forceinline KVLayout* w8v_kv_new_name(const char* name)
{
    KVLayout* kv = reinterpret_cast<KVLayout*>(g_KVSystem_w8v.AllocKeyValuesMemory(sizeof(KVLayout)));
    if (!kv)
        return nullptr;
    kv->m_iKeyName &= 0xff000000u;
    kv->m_iKeyName &= 0x00ffffffu;
    *reinterpret_cast<u32*>(&kv->m_iDataType) = 0;
    kv->m_pSub = nullptr;
    kv->m_pPeer = nullptr;
    kv->m_pChain = nullptr;
    kv->m_sValue = nullptr;
    kv->m_wsValue = nullptr;
    kv->m_iValue = 0;
    kv->pad_1c = 0;
    int ci = -1;
    int cs = g_KVSystem_w8v.GetSymbolForStringCaseSensitive(ci, name, true);
    kv->m_iKeyName = (kv->m_iKeyName & 0xff000000u) | (static_cast<u32>(ci) & 0x00ffffffu);
    reinterpret_cast<u8*>(&kv->m_iKeyName)[3] = static_cast<u8>(cs);
    kv->m_iKeyNameCS = static_cast<u16>(cs >> 8);
    return kv;
}

static __forceinline int w8v_kv_get_int(KVLayout* pKV, const char* name, int defaultVal)
{
    KVLayout* p = w8v_kv_find(pKV, name, false);
    if (p)
    {
        switch (static_cast<s8>(p->m_iDataType))
        {
        case 1:
            return w8v_atoi(p->m_sValue);
        case 2:
            return p->m_iValue;
        case 3:
            return static_cast<int>(p->m_flValue);
        case 5:
            return w8v_wtoi(p->m_wsValue);
        case 7:
            return defaultVal;
        default:
            return p->m_iValue;
        }
    }
    return defaultVal;
}

// Factory allocating and constructing a vgui::GuiMessageBox instance (0x3f8 bytes).
// @decomp va=0x1404bdcd0 symbol=W8_MessageBox_Factory status=cleaned name=CreateGuiMessageBox subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void* W8_MessageBox_Factory()
{
    void* pMem = w8v_memalloc()->Alloc(0x3f8);
    if (pMem)
        return w8v_msgbox_ctor(pMem, "GuiMessageBox", "MessageBoxText", nullptr);
    return nullptr;
}

// @decomp va=0x140497820 symbol=W8_Button_Init status=cleaned name=vgui::Button::Init subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void W8_Button_Init(ButtonPanel* self)
{
    self->m_flags |= 0x18;
    self->m_d324 = 0;
    self->m_w374 = 0xffff;
    self->m_p328 = 0;
    self->m_p338 = 0;
    self->m_p340 = 0;
    self->m_p348 = 0;
    self->m_b376 = 0;
    self->m_n370 = -1;
    self->SetContentAlignment(6, false);
    self->SetMouseClickEnabled(0x6c, true);
    self->SetButtonActivationType(0);
    self->SetPaintBackgroundEnabled(true);
    self->m_b377 = 1;
    self->m_d460 = 0;
    self->m_n464 = -1;
    w8v_add_color_override(self, &self->m_defFg, "defaultFgColor_override");
    w8v_add_color_override(self, &self->m_defBg, "defaultBgColor_override");
    w8v_add_color_override(self, &self->m_armFg, "armedFgColor_override");
    w8v_add_color_override(self, &self->m_armBg, "armedBgColor_override");
    w8v_add_color_override(self, &self->m_depFg, "depressedFgColor_override");
    w8v_add_color_override(self, &self->m_depBg, "depressedBgColor_override");
    w8v_add_color_override(self, &self->m_kbdFocus, "keyboardFocusColor_override");
    w8v_add_color_override(self, &self->m_blinkFg, "blinkFgColor_override");
    self->SetButtonBorderEnabled(false, true);
}

// @decomp va=0x1404bdfa0 symbol=W8_GuiMessageBox_Init status=cleaned name=vgui::GuiMessageBox::Init subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void W8_GuiMessageBox_Init(MsgBoxPanel* self)
{
    self->SetCloseButtonVisible(true);
    self->m_flags &= ~0x02;
    self->m_p3e8 = 0;
    self->m_pMessageLabel->m_b4b8 = 0;
    self->SetMenuButtonVisible(false);
    self->SetMoveable(false);
    self->SetSizeable(false);
    void* pOkMem = w8v_memalloc()->Alloc(0x468);
    self->m_pOkButton = pOkMem ? reinterpret_cast<PanelBase*>(w8v_button_ctor(pOkMem, self, nullptr, "#MessageBox_OK", nullptr, nullptr)) : nullptr;
    self->m_pOkButton->SetCommand("OnOk");
    self->m_pOkButton->AddActionSignalTarget(self);
    void* pCancelMem = w8v_memalloc()->Alloc(0x468);
    self->m_pCancelButton = pCancelMem ? reinterpret_cast<PanelBase*>(w8v_button_ctor(pCancelMem, self, nullptr, "#MessageBox_Cancel", nullptr, nullptr)) : nullptr;
    self->m_pCancelButton->SetCommand("OnCancel");
    self->m_pCancelButton->AddActionSignalTarget(self);
    self->m_pCancelButton->SetVisible(false);
    self->m_flags &= ~0x01;
    self->m_p3e0 = 0;
    self->m_p3d8 = 0;
}
