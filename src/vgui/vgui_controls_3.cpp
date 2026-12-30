// Source Engine vgui_controls: Panel constructors, GetDataMap, getters/setters, layout & paint helpers

#include "tier0/platform.h"
#include "tier1/keyvalues_lookup.h"

#define VPAD1(n) virtual void _vp_##n() = 0;
#define VPAD4(n) VPAD1(n##_0) VPAD1(n##_1) VPAD1(n##_2) VPAD1(n##_3)
#define VPAD8(n) VPAD4(n##_a) VPAD4(n##_b)
#define VPAD16(n) VPAD8(n##_a) VPAD8(n##_b)
#define VPAD32(n) VPAD16(n##_a) VPAD16(n##_b)

namespace vgui {

struct Color3 {
    u8 r, g, b, a;
    Color3() {}
    Color3(u8 _r, u8 _g, u8 _b, u8 _a) : r(_r), g(_g), b(_b), a(_a) {}
};

struct ColorInit0 {
    u8 r, g, b, a;
    ColorInit0() : r(0), g(0), b(0), a(0) {}
    ColorInit0(u8 _r, u8 _g, u8 _b, u8 _a) : r(_r), g(_g), b(_b), a(_a) {}
};

struct ColorPod3 {
    u8 r, g, b, a;
};

struct PanelMsgFunc3 {
    void* fn;
    u64 pad08;
    u32 pad10;
};

struct PanelMsgEntry3 {
    const char* name;
    u64 pad08;
    PanelMsgFunc3 func;
    int numParams;
    int param1Type;
    const char* param1Name;
    int param2Type;
    int pad3c;
    const char* param2Name;
    u64 pad48;
    u32 pad50;
};

struct PanelFlagsBits3 {
    u32 b0 : 1;
    u32 b1 : 1;
    u32 b2 : 1;
    u32 b3 : 1;
    u32 b4 : 1;
    u32 b5 : 1;
    u32 rest : 26;
};

struct PanelMap3 {
    u8 pad00[0x20];
    PanelMap3* m_pBase20;
    PanelMap3* m_pBase28;
    void* m_pClassFn30;
    u8 pad38[0x38];
    void* m_pClassFn70;
};

struct PanelMapData3 {
    u8 pad00[0x20];
    PanelMapData3* m_pBase20;
    void* m_pClassFn28;
};

struct ISurfaceCtrl3 {
    // slots 0..12
    VPAD8(s0) VPAD4(s1) VPAD1(s2)
    virtual void DrawSetColor(ColorPod3 col) = 0;                 // +0x068
    VPAD1(s3) VPAD1(s4)
    virtual void DrawFilledRect(int x0, int y0, int x1, int y1) = 0; // +0x080
    // slots 17..42 (26 slots)
    VPAD16(s5) VPAD8(s6) VPAD1(s7_0) VPAD1(s7_1)
    virtual void DrawSetTexture(int id) = 0;                      // +0x158
    VPAD1(s8)
    virtual void DrawTexturedRect(int x0, int y0, int x1, int y1) = 0; // +0x168
    // slots 46..53 (8 slots)
    VPAD8(s9)
    virtual void GetScreenSize(int& w, int& h) = 0;               // +0x1b0 (slot 54)
    // slots 55..87 (33 slots)
    VPAD32(s10) VPAD1(s11)
    virtual int GetFontTall(u32 font) = 0;                        // +0x2c0 (slot 88)
};

struct IVGuiCtrl3 {
    // slots 0..20
    VPAD16(v0) VPAD4(v1) VPAD1(v2)
    virtual void AddTickSignal(void* panel, int interval) = 0;    // +0x0a8
    VPAD1(v3)
    virtual void PostMessage(void* target, void* msg, void* from, float delay) = 0; // +0x0b8
};

struct IVGuiSystemCtrl3 {
    VPAD4(sy0) VPAD1(sy1)
    virtual double GetFrameTime() = 0;                            // +0x028
};

struct ICommandLineCtrl3 {
    VPAD8(cl0) VPAD1(cl1) VPAD1(cl2) VPAD1(cl3)
    virtual int FindParm(const char* name) = 0;                   // +0x058
};

struct IKeyValuesSystemCtrl3 {
    VPAD1(kv0)
    virtual void* AllocKeyValuesMemory(int size) = 0;             // +0x008
    VPAD8(kv1)
    virtual int GetSymbolForString(int& outSym, const char* name, bool create) = 0; // +0x050
};

struct ISchemeCtrl3 {
    VPAD1(sc0) VPAD1(sc1) VPAD1(sc2)
    virtual u64 GetFont(const char* name, bool proportional) = 0; // +0x018
};

struct IBorderCtrl3 {
    VPAD1(b0) VPAD1(b1)
    virtual void Paint(int x0, int y0, int x1, int y1) = 0;       // +0x010
};

struct PanelBase3 {
    virtual void* GetVPanel() = 0;                                // +0x000
    VPAD4(p0)
    virtual void Repaint() = 0;                                   // +0x028
    // slots 6..37 (32 slots)
    VPAD32(p1)
    virtual void SetVisible(bool b) = 0;                          // +0x130
    // slots 39..46 (8 slots)
    VPAD8(p2)
    virtual void* GetVParent() = 0;                               // +0x178
    virtual void SetParent(void* vpanel) = 0;                     // +0x180
    // slots 49..65 (17 slots)
    VPAD16(p4) VPAD1(p5)
    virtual void SetBgColor(Color3 col) = 0;                      // +0x210
    virtual void SetFgColor(Color3 col) = 0;                      // +0x218
    virtual void SetCursor(int c) = 0;                            // +0x220
    virtual int GetCursor() = 0;                                  // +0x228
    // slots 70..91 (22 slots)
    VPAD16(p6) VPAD4(p7) VPAD1(p8_0) VPAD1(p8_1)
    virtual Color3 GetSchemeColorDef(const char* key, Color3 def, void* scheme) = 0; // +0x2e0
    virtual Color3 GetSchemeColor(const char* key, void* scheme) = 0;                // +0x2e8
    // slots 94..107 (14 slots)
    VPAD8(p9) VPAD4(p10) VPAD1(p11_0) VPAD1(p11_1)
    virtual void OnCursorEntered() = 0;                           // +0x360
    // slots 109..119 (11 slots)
    VPAD8(p12) VPAD1(p13_0) VPAD1(p13_1) VPAD1(p13_2)
    virtual int GetAlpha3c0() = 0;                                // +0x3c0
    // slots 121..207 (87 slots)
    VPAD32(p14a) VPAD32(p14b) VPAD16(p14c) VPAD4(p14d) VPAD1(p14e0) VPAD1(p14e1) VPAD1(p14e2)
    virtual void SetEditable680(bool a, int b, bool c) = 0;       // +0x680 (slot 208)
    // slots 209..238 (30 slots)
    VPAD16(p15a) VPAD8(p15b) VPAD4(p15c) VPAD1(p15d0) VPAD1(p15d1)
    virtual void SetTextW(const u16* text) = 0;                   // +0x778 (slot 239)
    // slots 240..260 (21 slots)
    VPAD16(p16a) VPAD4(p16b) VPAD1(p16c)
    virtual void GetTrackRect(int& x, int& y, int& w, int& h) = 0;// +0x828 (slot 261)
    virtual void ValueToPos(int val, float& pos) = 0;             // +0x830 (slot 262)
    // slots 263..275 (13 slots)
    VPAD8(p20) VPAD4(p21) VPAD1(p22)
    virtual void DrawBorderLine(int x0, int y0, int x1, int y1, int a, int b) = 0; // +0x8a0 (slot 276)
    // slots 277..282 (6 slots)
    VPAD4(p23) VPAD1(p24_0) VPAD1(p24_1)
    virtual const u16* LookupLocalized(const char* key, u16* buf, int bufBytes) = 0; // +0x8d8 (slot 283)

    u8 m_pad008[0x28];
    u8* m_pDragDrop;               // +0x030
    u8 m_pad038[0x30];
    void* m_pVPanel;               // +0x068
    u8 m_pad070[0x28];
    union {
        u32 m_nFlags98;
        PanelFlagsBits3 m_FlagBits98;
    };                             // +0x098
    u8 m_pad09c[0x44];
    ColorPod3 m_BgColor;           // +0x0e0
    Color3 m_FgColor;              // +0x0e4
    u8 m_pad0e8[0x0c];
    int m_nCursorF4;               // +0x0f4
    u8 m_pad0f8[0x0a];
    bool m_bFlag102;               // +0x102
    u8 m_pad103[5];
    u8 m_nBitFlags108;             // +0x108
    u8 m_pad109[0x10b];
    int m_nCornerTex0;             // +0x214
    int m_nCornerPad0;
    int m_nCornerTex1;             // +0x21c
    int m_nCornerPad1;
    int m_nCornerTex2;             // +0x224
    int m_nCornerPad2;
    int m_nCornerTex3;             // +0x22c
};

#pragma pack(push, 4)
struct AnimatingImagePanel3 : PanelBase3 {
    u8 m_pad230[0x4c];
    int m_n27c;                    // +0x27c
    int m_n280;                    // +0x280
    int m_nFrameTime;              // +0x284
    u64 m_q288;                    // +0x288
    u64 m_q290;                    // +0x290
    u64 m_q298;                    // +0x298
    int m_n2a0;                    // +0x2a0
    int m_pad2a4;
    u64 m_q2a8;                    // +0x2a8
    bool m_bAnimRunning;           // +0x2b0
    bool m_b2b1;                   // +0x2b1
    bool m_b2b2;                   // +0x2b2
};

struct ImagePanel3 : PanelBase3 {
    u8 m_pad230[0x50];
    u64 m_q280;
    u64 m_q288;
    u64 m_q290;
    u64 m_q298;
    u64 m_q2a0;
    ColorPod3 m_FillColor;         // +0x2a8
    ColorPod3 m_DrawColor;         // +0x2ac
    int m_n2b0;                    // +0x2b0
    bool m_b2b4;                   // +0x2b4
    u8 m_pad2b5[3];
    int m_n2b8;                    // +0x2b8
    u64 m_q2bc;                    // +0x2bc
    u64 m_q2c4;                    // +0x2c4
    float m_flScaleAmount;         // +0x2cc
    int m_n2d0;                    // +0x2d0
};
#pragma pack(pop)

struct ClickPanel3 : PanelBase3 {
    u8 m_pad230[0x4c];
    int m_nClickIdx;               // +0x27c
};

struct ListViewItem3 : PanelBase3 {
    u8 m_pad230[0xeb];
    Color3 m_TextColor;            // +0x31b
    Color3 m_SelTextColor2;        // +0x31f
    Color3 m_TextBgColor;          // +0x323
    Color3 m_SelTextColor;         // +0x327
    Color3 m_SelBgColor;           // +0x32b
    Color3 m_SelOutOfFocusBg;      // +0x32f
    u8 m_pad333[0x0d];
    void* m_pParentList;           // +0x340
};

struct RadioImage3 {
    u8 pad00[0x20];
    PanelBase3* m_pPanel;          // +0x20
    Color3 m_Border1;              // +0x28
    Color3 m_Border2;              // +0x2c
    Color3 m_CheckColor;           // +0x30
    Color3 m_BgColor;              // +0x34
    u64 m_hFont;                   // +0x38
};

#pragma pack(push, 4)
struct Slider3 : PanelBase3 {
    u8 m_pad230[0x4b];
    bool m_bDragging;              // +0x27b
    int m_nNobPos[2];              // +0x27c, +0x280
    u8 m_pad284[0x10];
    u64 m_q294;                    // +0x294
    u64 m_q29c;                    // +0x29c
    int m_nValue;                  // +0x2a4
    int m_nRangeMax;               // +0x2a8
    u8 m_pad2ac[4];
    IBorderCtrl3* m_pSliderBorder; // +0x2b0
    u64 m_q2b8;                    // +0x2b8
    float m_flNobSize;             // +0x2c0
    u8 m_pad2c4[4];
    u64 m_q2c8;                    // +0x2c8
    u64 m_q2d0;                    // +0x2d0
    u64 m_q2d8;                    // +0x2d8
    u64 m_q2e0;                    // +0x2e0
    int m_nTicks;                  // +0x2e8
    u8 m_pad2ec[4];
    u8 m_nSliderFlags;             // +0x2f0
};
#pragma pack(pop)

#pragma pack(push, 1)
struct ToggleButton3 : PanelBase3 {
    u8 m_pad230[0x100];
    int m_nToggleState;            // +0x330
    u8 m_pad334[0x137];
    u32 m_nCheckBoxFlags;          // +0x46b
};
#pragma pack(pop)

struct ProgressBar3 : PanelBase3 {
    u8 m_pad230[0x50];
    int m_n280;                    // +0x280
    int m_n284;                    // +0x284
    int m_n288;                    // +0x288
    int m_n28c;                    // +0x28c
    int m_n290;                    // +0x290
    int m_n294;                    // +0x294
    u64 m_q298;                    // +0x298
};

struct MenuBar3 : PanelBase3 {
    u8 m_pad230[0x50];
    u64 m_q280;                    // +0x280
    u64 m_q288;                    // +0x288
    u64 m_q290;                    // +0x290
    int m_n298;                    // +0x298
    int m_pad29c;
    int m_n2a0;                    // +0x2a0
};

struct TreeNodeTextCtor3 : PanelBase3 {
    u8 m_pad230[0x53c];
    bool m_b76c;                   // +0x76c
    u8 m_pad76d[3];
    u64 m_q770;                    // +0x770
    u64 m_q778;                    // +0x778
    u64 m_q780;                    // +0x780
    u64 m_q788;                    // +0x788
    bool m_b790;                   // +0x790
    bool m_b791;                   // +0x791
    bool m_b792;                   // +0x792
    bool m_b793;                   // +0x793
    int m_n794;                    // +0x794
    int m_n798;                    // +0x798
    int m_pad79c;
    void* m_p7a0;                  // +0x7a0
};

struct RichTextFade3 {
    u8 pad00[3];
    u8 m_Alpha;                    // +0x03
    u8 pad04[4];
    float m_flFadeStart;           // +0x08
    float m_flFadeLength;          // +0x0c
    float m_flFadeSustain;         // +0x10
    int m_nFadeAlpha;              // +0x14
    int m_nTextIndex;              // +0x18
};

struct RichTextFull3 : PanelBase3 {
    u8 m_pad230[0x78];
    int m_nTextLen2a8;             // +0x2a8
    u8 m_pad2ac[0x24];
    RichTextFade3* m_pFades2d0;    // +0x2d0
    u8 m_pad2d8[0x10];
    int m_nFadeCount2e8;           // +0x2e8
    u8 m_pad2ec[0x20];
    int m_n30c;                    // +0x30c
    u8 m_pad310[4];
    u32 m_hFont314;                // +0x314
    u8 m_pad318[8];
    int m_n320;                    // +0x320
    int m_n324;                    // +0x324
    u8 m_pad328[0x58];
    int m_n380;                    // +0x380
    int m_n384;                    // +0x384
};

struct CvarToggleCheckButton3 : PanelBase3 {
    u8 m_pad230[0x268];
    void* m_pCvarRef498;           // +0x498
    u8* m_pCvarObj4a0;             // +0x4a0
    bool m_b4a8;                   // +0x4a8
};

struct AnimCmd3 {
    u16 m_wType00;
    u16 m_wVar02;
    float m_flVal0;
    float m_flVal1;
    float m_flVal2;
    float m_flVal3;
    u32 m_nInterp14;
    float m_flInterpParam18;
    float m_flStartTime1c;
    float m_flDuration20;
    u32 m_n24;
    u32 m_n28;
};

struct KeyValues3 {
    u32 m_iKeyNameCaseSensitive;   // +0x00 (24-bit sym + 8-bit case)
    u32 m_pad04;
    void* m_sValue;                // +0x08
    void* m_wsValue;               // +0x10
    u64 m_iValue;                  // +0x18
    u64 m_pad20;                   // +0x20
    u32 m_iDataType28;             // +0x28
    u16 m_wSymHigh2a;              // +0x2a
    u32 m_pad2c;
    void* m_pPeer;                 // +0x30
    void* m_pSub;                  // +0x38
    void* m_pChain;                // +0x40
    u64 m_pad48;
};

struct RichTextThreadSafe3 : PanelBase3 {
    u8 m_pad230[0x198];
    u8 m_cs[40];                   // +0x3c8
};

struct NavCombo3 : PanelBase3 {
    u8 m_pad230[0x540];
    void* m_pField770;             // +0x770
    PanelBase3* m_pSubPanel778;    // +0x778
    u8 m_pad780[0x13];
    bool m_b793;                   // +0x793
    u8 m_pad794[4];
    s64 m_hTarget798;              // +0x798
};

struct CheckButtonBorder3 : PanelBase3 {
    u8 m_pad230[0x138];
    ColorPod3 m_BorderColor368;    // +0x368
};

struct GuiMessageBox3 : PanelBase3 {
    u8 m_pad230[0x130];
    PanelBase3* m_pOkButton;       // +0x360
    u8 m_pad368[0x88];
    u8 m_nMsgBoxFlags;             // +0x3f0
};

struct TreeNodeEntry3 {
    u8 pad00[0x27c];
    int m_nItemIndex;              // +0x27c
    int m_nParentIndex;            // +0x280
    u8 pad284[0x0c];
    TreeNodeEntry3** m_pChildren;  // +0x290
    u8 pad298[0x10];
    int m_nChildCount;             // +0x2a8
};

struct TreeNodeSlot3 {
    TreeNodeEntry3* m_pNode;
    u32 m_nPad08;
    int m_nTag0c;
};

struct VGuiTree3 {
    u8 pad00[0x280];
    TreeNodeSlot3* m_pNodes;       // +0x280
    u8 pad288[0x50];
    TreeNodeEntry3* m_pRootNode;   // +0x2d8
    u8 pad2e0[0x10];
    TreeNodeEntry3** m_pSelected;  // +0x2f0
    u8 pad2f8[0x10];
    int m_nSelectedCount;          // +0x308
};

struct LabelImageSlot3 {
    void* m_pImage;
    u16 m_nPad08;
    s16 m_nXPos;
    s16 m_nYPos;
    bool m_bVisible;
    u8 m_nPad0f;
};

struct Label3 {
    u8 pad00[0x288];
    u8* m_pTextImage;              // +0x288
    LabelImageSlot3* m_pImages;    // +0x290
    u8 pad298[0x10];
    int m_nImageCount;             // +0x2a8
    u8 pad2ac[4];
    int m_nContentOffsetX;         // +0x2b0
    int m_nContentOffsetY;         // +0x2b4
    u8 pad2b8[0x0c];
    int m_nTextImageIdx;           // +0x2c4
    u8 pad2c8[8];
    s64 m_hAssociate;              // +0x2d0
    u8 pad2d8[0x1c];
    u16 m_wMnemonic;               // +0x2f4
    u8 pad2f6[0x0a];
    u16 m_wRuiFont300;             // +0x300
    u8 pad302[2];
    int m_nRuiFontSize304;         // +0x304
};

struct ListPanelCol3 {
    u8 pad00[0x68];
    int m_nTextAlign;              // +0x68
    u8 pad6c[0x0c];
};

struct ListPanel3 {
    u8 pad00[0x288];
    ListPanelCol3* m_pCols;        // +0x288
    u8 pad290[0x40];
    u8* m_pColOrder;               // +0x2d0
    u8 pad2d8[0x20];
    TreeNodeSlot3* m_pItems2f8;    // +0x2f8
    u8 pad300[0x30];
    int* m_pSortedItems;           // +0x330
    u8 pad338[0x10];
    int m_nSortedCount;            // +0x348
    u8 pad34c[4];
    int m_nSortCol0;               // +0x350
    int m_nSortCol1;               // +0x354
    u8 pad358[0x2c];
    u8 m_nListFlags;               // +0x384
    u8 pad385[0x0b];
    int* m_pSelectedItems;         // +0x390
    u8 pad398[0x10];
    int m_nSelectedCount;          // +0x3a8
    u8 pad3ac[8];
    int m_nLastHover;              // +0x3b4
    u8 pad3b8[8];
    bool m_bMouseDown;             // +0x3c0
};

struct ListViewPanel3 {
    u8 pad00[0x2c0];
    int* m_pSorted;                // +0x2c0
    u8 pad2c8[0x10];
    int m_nSortedCount;            // +0x2d8
    u8 pad2dc[0x1c];
    int* m_pSelected;              // +0x2f8
    u8 pad300[0x10];
    int m_nSelectedCount;          // +0x310
};

struct SectionInfo3 {
    u32 m_nId;
    bool m_bAlwaysVisible;
    u8 pad05[0x33];
};

struct SectionedListPanel3 {
    u8 pad00[0x290];
    void* m_pField290;             // +0x290
    SectionInfo3* m_pSections;     // +0x298
    u8 pad2a0[0x10];
    int m_nSectionCount;           // +0x2b0
};

struct TreeViewListCtrl3 {
    u8 pad00[0x2b0];
    int* m_pColumns;               // +0x2b0
    u8 pad2b8[0x10];
    int m_nColumnCount;            // +0x2c8
};

struct FrameButton3 {
    u8 pad00[0x468];
    void* m_pBorder0;              // +0x468
    void* m_pBorder1;              // +0x470
    void* m_pBorder2;              // +0x478
    u8 pad480[0x10];
    bool m_bUseAltBorder;          // +0x490
};

struct Frame3 {
    u8 pad00[0x39c];
    u8 m_nFrameFlags0;             // +0x39c
    u8 m_nFrameFlags1;             // +0x39d
};

struct Button3 {
    u8 pad00[0x324];
    u32 m_nMouseClickMask;         // +0x324
    void* m_pActionMsg;            // +0x328
};

struct BuildGroup3 {
    u8 pad00[0x90];
    void* m_pField90;              // +0x90
    u8 pad98[8];
    u8 m_szResourceName[0x80];     // +0xa0
    bool m_bEnabled;               // +0x120
};

struct RichTextCommon3 {
    u8 pad00[0x28c];
    bool m_b28c;                   // +0x28c
    u8 pad28d[0x73];
    bool m_b300;                   // +0x300
    bool m_b301;                   // +0x301
    u8 pad302[0x1a];
    u16 m_wRuiFont0;               // +0x31c
    u16 m_wRuiFont1;               // +0x31e
};

struct ScrollBarSlider3 {
    u8 pad00[0x27b];
    bool m_bVertical;              // +0x27b
    u8 pad27c;
    bool m_bMouseOver;             // +0x27d
};

struct ScrollBar3 {
    u8 pad00[0x290];
    void* m_pSlider;               // +0x290
};

struct TreeNodeText3 {
    u8 pad00[0x791];
    bool m_b791;                   // +0x791
};

// --- New structs for zero-blocker vgui_controls functions ---

struct DualBufSub3 {
    void* m_pVtbl;                 // +0x00
    u64 m_q08;                     // +0x08
    u64 m_q10;                     // +0x10
    u64 m_q18;                     // +0x18
    u32 m_n20;                     // +0x20
    u32 m_pad24;
    u64 m_q28;                     // +0x28
    u64 m_q30;                     // +0x30
    u64 m_q38;                     // +0x38
    u32 m_n40;                     // +0x40
    u32 m_pad44;
    u64 m_pad48;                   // sizeof = 0x50
};

struct DualBufPair3 {
    DualBufSub3 m_Sub0;            // +0x00
    DualBufSub3 m_Sub1;            // +0x50
    u64 m_qA0;                     // +0xa0
};

struct ILabelInit3 {
    // slots 0..76 (77 slots)
    VPAD32(li0) VPAD32(li1) VPAD8(li2) VPAD4(li3) VPAD1(li4)
    virtual void SetImageAtIndex(int idx) = 0;                     // +0x268 (slot 77)
};

#pragma pack(push, 1)
struct LabelInitObj3 : ILabelInit3 {
    u8 m_pad08[0x278];
    int m_n280;                    // +0x280
    u8 m_pad284[0x2c];
    u64 m_q2b0;                    // +0x2b0
    u32 m_Col2b8;                  // +0x2b8
    u32 m_Col2bc;                  // +0x2bc
    u8 m_pad2c0[8];
    u32 m_n2c8;                    // +0x2c8
    u32 m_pad2cc;
    s64 m_q2d0;                    // +0x2d0
    u64 m_q2d8;                    // +0x2d8
    u64 m_q2e0;                    // +0x2e0
    u64 m_q2e8;                    // +0x2e8
    u64 m_q2f0;                    // +0x2f0
    u8 m_pad2f8;                   // +0x2f8
    u16 m_w2f9;                    // +0x2f9
    u32 m_n2fb;                    // +0x2fb
    u8 m_pad2ff;                   // +0x2ff
    u16 m_w300;                    // +0x300
    u8 m_pad302[2];
    u32 m_n304;                    // +0x304
    u64 m_q308;                    // +0x308
    u64 m_q310;                    // +0x310
};
#pragma pack(pop)

struct IClassNamePanel3 {
    // slots 0..24
    VPAD16(cn0) VPAD8(cn1) VPAD1(cn2)
    virtual const char* GetClassName() = 0;                        // +0x0c8 (slot 25)
};

struct ITextLabel3 {
    VPAD1(tl0)
    virtual void SetText(const char* text) = 0;                    // +0x008 (slot 1)
};

struct IColHeader3 {
    // slots 0..296 (0x948 / 8 = 297)
    VPAD32(ch0) VPAD32(ch1) VPAD32(ch2) VPAD32(ch3) VPAD32(ch4) VPAD32(ch5)
    VPAD32(ch6) VPAD32(ch7) VPAD32(ch8) VPAD8(ch9) VPAD1(ch10)
    virtual void SetMouseClickEnabled(int code, bool enable) = 0;  // +0x948 (slot 297)
};

struct ListColFull3 {
    IColHeader3* m_pHeader;        // +0x00
    u8 m_pad08[0x18];
    void* m_pSortFunc20;           // +0x20
    bool m_bNoSort28;              // +0x28
    u8 m_pad29[0x4f];              // sizeof = 0x78
};

struct ListPanelFull3 {
    VPAD32(lp0) VPAD32(lp1) VPAD32(lp2) VPAD32(lp3) VPAD32(lp4) VPAD32(lp5)
    VPAD32(lp6) VPAD16(lp7)
    virtual void AddColumnHeaderEx(int idx, const char* name, const char* text, int w, int minW, int maxW, int flags) = 0; // +0x780 (slot 240)

    u8 m_pad08[0x280];
    ListColFull3* m_pCols288;      // +0x288
    u8 m_pad290[0x40];
    u8* m_pColOrder2d0;            // +0x2d0
    u8 m_pad2d8[0xac];
    u8 m_nFlags384;                // +0x384
    u8 m_pad385[0x3f];
    float m_flStick3c4;            // +0x3c4
    u8 m_pad3c8[8];
    float m_flDeadzone3d0;         // +0x3d0
    u8 m_pad3d4[0x24];
    void* m_pImageList3f8;         // +0x3f8
};

struct SecItemSlot3 {
    void* m_pItem;                 // +0x00
    u64 m_q08;                     // +0x08 (sizeof = 0x10)
};

struct SectionedListFull3 {
    // slot 249 = 0x7c8
    VPAD32(sl0) VPAD32(sl1) VPAD32(sl2) VPAD32(sl3) VPAD32(sl4) VPAD32(sl5)
    VPAD32(sl6) VPAD16(sl7) VPAD8(sl8) VPAD1(sl9)
    virtual void ModifyItem(int itemID, int sectionID, void* data) = 0; // +0x7c8 (slot 249)

    u8 m_pad08[0x2b0];
    SecItemSlot3* m_pItems2b8;     // +0x2b8
    u8 m_pad2c0[0x68];
    void** m_pSorted328;           // +0x328
    u8 m_pad330[0x10];
    int m_nSortedCount340;         // +0x340
    u8 m_pad344[0x2d];
    bool m_bSortNeeded371;         // +0x371
    u8 m_pad372[0x16];
    float m_flStick388;            // +0x388
    u8 m_pad38c[0x14];
    float m_flDeadzone3a0;         // +0x3a0
};

struct RotatingProgressBar3 {
    u8 m_pad00[0x284];
    float m_flProgress284;         // +0x284
    u8 m_pad288[0x28];
    float m_flStartAngle2b0;       // +0x2b0
    float m_flEndAngle2b4;         // +0x2b4
    float m_flCurAngle2b8;         // +0x2b8
    u32 m_pad2bc;
    float m_flMaxStep2c0;          // +0x2c0
};

struct IKeyValuesSysHolderV3 {
    void** m_pVftable;
    u8 m_pad[0x38];
};

struct IKeyValuesAllocFree3 {
    VPAD1(ka0)
    virtual void* AllocKeyValuesMemory(int size) = 0;              // +0x008
    virtual void FreeKeyValuesMemory(void* p) = 0;                 // +0x010
};

struct MenuItemFull3 {
    u8 m_pad00[0x498];
    void* m_pCheckImg498;          // +0x498
    void* m_pUserData4a0;          // +0x4a0
};

struct IImageSize3 {
    VPAD1(is0) VPAD1(is1) VPAD1(is2)
    virtual void GetSize(int& w, int& h) = 0;                      // +0x018 (slot 3)
};

struct RichTextFmtEntry3 {
    u32 m_Color;                   // +0x00
    u8 m_pad04[0x14];
    int m_nTextIndex;              // +0x18 (sizeof = 0x1c)
};

struct RichTextLineBreaks3 {
    int* m_pElems;                 // +0x00
    s64 m_nCapacity;               // +0x08
    u64 m_q10;                     // +0x10
    int m_nCount;                  // +0x18
};

struct RichTextOps3 {
    u8 m_pad00[0x2a8];
    int m_nTextLen2a8;             // +0x2a8
    u32 m_pad2ac;
    RichTextLineBreaks3 m_LineBreaks2b0; // +0x2b0
    u32 m_pad2cc;
    RichTextFmtEntry3* m_pFormats2d0; // +0x2d0
    u8 m_pad2d8[0x10];
    int m_nFormatCount2e8;         // +0x2e8
    u32 m_pad2ec;
    bool m_b2f0;                   // +0x2f0
    u8 m_pad2f1[3];
    int m_n2f4;                    // +0x2f4
};

struct GuiMsgBoxCmd3 {
    u8 m_pad00[0x3d8];
    void* m_pCmd3d8;               // +0x3d8
};

struct TreeColEntry3 {
    u32 m_NameSym;                 // +0x00
    int m_nWidth04;                // +0x04
    u8 m_pad08[8];
    int m_nFlags10;                // +0x10 (sizeof = 0x14)
};

struct ITreeListCtrl3 {
    // slot 72 = 0x240
    VPAD32(tc0) VPAD32(tc1) VPAD8(tc2)
    virtual void InvalidateLayout(bool now, bool reload) = 0;      // +0x240 (slot 72)

    u8 m_pad08[0x280];
    TreeColEntry3* m_pCols288;     // +0x288
    u8 m_pad290[0x10];
    int m_nColCount2a0;            // +0x2a0
};

struct VGuiTreeImgList3 {
    u8 m_pad00[0x27c];
    u8 m_nFlags27c;                // +0x27c
    u8 m_pad27d[0x53];
    void* m_pImageList2d0;         // +0x2d0
};

struct DLNode3 {
    u8 m_pad00[0x20];
    DLNode3* m_pNext;              // +0x20
    DLNode3* m_pPrev;              // +0x28
};

struct DLList3 {
    u8 m_pad00[0x18];
    DLNode3* m_pTail;              // +0x18
    DLNode3* m_pHead;              // +0x20
    u64 m_pad28;
    u64 m_nCount;                  // +0x30
};

struct PropDesc3 {
    const char* m_pszName;         // +0x00
    u8 m_pad08[0x20];
    void* (*m_pfnGetAddr)(void* obj); // +0x28
};

struct KVValNode3 {
    u8 m_pad00[0x18];
    union {
        int m_iVal;
        u8 m_Col[4];
    };                             // +0x18
    u8 m_pad1c[0x0c];
    u8 m_iDataType28;              // +0x28
};

struct AnimImgAdd3 {
    u8 m_pad00[0x288];
    u8 m_Images288[0x2a];          // +0x288
    bool m_b2b2;                   // +0x2b2
};

struct ISliderSize3 {
    // slot 81 = 0x288
    VPAD32(ss0) VPAD32(ss1) VPAD16(ss2) VPAD1(ss3)
    virtual void GetSize(int& w, int& h) = 0;                      // +0x288 (slot 81)

    u8 m_pad08[0x2b8];
    float m_flNobSize;             // +0x2c0
};

struct RBTreeObj3 {
    u8 m_pad00[0x20];
    u16 m_wRoot20;                 // +0x20
};

struct ITreeOwner3 {
    // slot 255 = 0x7f8
    VPAD32(to0) VPAD32(to1) VPAD32(to2) VPAD32(to3) VPAD32(to4) VPAD32(to5)
    VPAD32(to6) VPAD16(to7) VPAD8(to8) VPAD4(to9) VPAD1(to10_0) VPAD1(to10_1) VPAD1(to10_2)
    virtual bool IsMultipleRoot(int idx) = 0;                      // +0x7f8 (slot 255)
};

struct TreeNodeClick3 {
    u8 m_pad00[0x27c];
    int m_nItemIdx27c;             // +0x27c
    u8 m_pad280[0x40];
    u8* m_pText2c0;                // +0x2c0
    u8 m_pad2c8[0x18];
    ITreeOwner3* m_pTree2e0;       // +0x2e0
};

struct IButtonState3 {
    // slot 63 = 0x1f8
    VPAD32(bs0) VPAD16(bs1) VPAD8(bs2) VPAD4(bs3) VPAD1(bs4_0) VPAD1(bs4_1) VPAD1(bs4_2)
    virtual bool IsEnabled() = 0;                                  // +0x1f8 (slot 63)

    u8 m_pad08[0x318];
    u16 m_wFlags320;               // +0x320
};

struct UtlVec16_3 {
    u16* m_pElems;                 // +0x00
    u8 m_pad08[0x10];
    int m_nCount18;                // +0x18
};

struct IScrollBtn3 {
    // slot 62 = 0x1f0
    VPAD32(sb0) VPAD16(sb1) VPAD8(sb2) VPAD4(sb3) VPAD1(sb4_0) VPAD1(sb4_1)
    virtual void SetVisible(bool v) = 0;                           // +0x1f0 (slot 62)

    u8 m_pad08[0x36f];
    bool m_bFlag377;               // +0x377
};

struct ScrollBarBtns3 {
    u8 m_pad00[0x280];
    IScrollBtn3* m_pButtons[2];    // +0x280
};

struct IDragger3 {
    // slot 39 = 0x138, slot 68 = 0x220
    VPAD32(dg0) VPAD4(dg1) VPAD1(dg2_0) VPAD1(dg2_1) VPAD1(dg2_2)
    virtual bool IsVisible() = 0;                                  // +0x138 (slot 39)
    VPAD16(dg3) VPAD8(dg4) VPAD4(dg5)
    virtual void SetCursor(int c) = 0;                             // +0x220 (slot 68)

    u8 m_pad08[0x27c];
    bool m_bDraggable284;          // +0x284
};

struct ISubSlotPanel3 {
    VPAD1(ss0)
    virtual void SetVal8(int v) = 0;                               // +0x008 (slot 1)
    virtual void SetPtr10(void* p) = 0;                            // +0x010 (slot 2)
};

struct PanelSubSlots3 {
    u8 m_pad00[0x150];
    ISubSlotPanel3* m_pSlots[2];   // +0x150
};

struct NavComboSub3 {
    u8 m_pad00[0x770];
    u8* m_pSub770;                 // +0x770
};

struct IColTextHdr3 {
    // slot 240 = 0x780
    VPAD32(ct0) VPAD32(ct1) VPAD32(ct2) VPAD32(ct3) VPAD32(ct4) VPAD32(ct5)
    VPAD32(ct6) VPAD16(ct7)
    virtual void GetText(char* buf, int maxlen) = 0;               // +0x780 (slot 240)
};

struct ListPanelColText3 {
    u8 m_pad00[0x288];
    ListColFull3* m_pCols288;      // +0x288
    u8 m_pad290[0x40];
    u8* m_pColOrder2d0;            // +0x2d0
    u8 m_pad2d8[0x10];
    int m_nColCount2e8;            // +0x2e8
};

struct IPanelName3 {
    // slot 24 = 0xc0, slot 120 = 0x3c0, slot 208 = 0x680
    VPAD16(pn0) VPAD8(pn1)
    virtual void* GetNameC0() = 0;                                 // +0x0c0 (slot 24)
    VPAD32(pn2) VPAD32(pn3) VPAD32(pn4)
    virtual int GetBuildModeId() = 0;                              // +0x3c0 (slot 120)
    VPAD32(pn5) VPAD32(pn6) VPAD16(pn7) VPAD4(pn8) VPAD1(pn9_0) VPAD1(pn9_1) VPAD1(pn9_2)
    virtual void SetEditable680(bool a, int b, bool c) = 0;        // +0x680 (slot 208)

    u8 m_pad08[0x28];
    u8* m_pDragDrop30;             // +0x030
    u8 m_pad38[0x28];
    int m_nField60;                // +0x060
};

struct UtlVec16Add3 {
    u16* m_pElems;                 // +0x00
    s64 m_nCap08;                  // +0x08
    u64 m_q10;                     // +0x10
    int m_nCount18;                // +0x18
};

struct StdStr3 {
    char m_Buf[16];                // +0x00
    u64 m_nLen10;                  // +0x10
    u64 m_nCap18;                  // +0x18
};

struct PropDescVal3 {
    const char* m_pszName;         // +0x00
    u8 m_pad08[0x10];
    const char* m_pszDefault18;    // +0x18
    u64 m_q20;
    void* (*m_pfnGetAddr)(void* obj); // +0x28
};

struct ButtonColor3 {
    u8 m_pad00[0x320];
    u16 m_wFlags320;               // +0x320
    u8 m_pad322[0x32];
    u32 m_ColDefault354;           // +0x354
    u32 m_pad358;
    u32 m_ColArmed35c;             // +0x35c
    u32 m_pad360;
    u32 m_ColDepressed364;         // +0x364
};

struct IMenuAdd3 {
    // slots 0..244
    VPAD32(m0) VPAD32(m1) VPAD32(m2) VPAD32(m3) VPAD32(m4) VPAD32(m5)
    VPAD32(m6) VPAD16(m7) VPAD4(m8) VPAD1(m9)
    virtual int AddItem7A8(const char* a, const char* b, void* c, void* d, void* e) = 0; // +0x7a8 (slot 245)
    VPAD1(m10)
    virtual int AddItem7B8(const char* a, const char* b, void* c, void* d, void* e) = 0; // +0x7b8 (slot 247)
    VPAD4(m11)
    virtual int AddItem7E0(const char* a, const char* b, void* c, void* d, void* e) = 0; // +0x7e0 (slot 252)
    VPAD1(m12)
    virtual int AddItem7F0(const char* a, const char* b, void* c, void* d, void* e) = 0; // +0x7f0 (slot 254)
    VPAD1(m13) VPAD1(m14)
    virtual int AddItem808(const char* a, const char* b, void* c, void* d, void* e) = 0; // +0x808 (slot 257)
    VPAD1(m15)
    virtual int AddItem818(const char* a, const char* b, void* c, void* d, void* e, void* f) = 0; // +0x818 (slot 259)
    VPAD1(m16)
    virtual int AddItem828(const char* a, const char* b, void* c, void* d, void* e, void* f) = 0; // +0x828 (slot 261)
};

struct ICheckBtnSize3 {
    // slot 241 = 0x788
    VPAD32(cb0) VPAD32(cb1) VPAD32(cb2) VPAD32(cb3) VPAD32(cb4) VPAD32(cb5)
    VPAD32(cb6) VPAD16(cb7) VPAD1(cb8)
    virtual void GetContentSize(int& w, int& h) = 0;               // +0x788 (slot 241)
};

struct IComboPopup3 {
    // slot 254 = 0x7f0
    VPAD32(cp0) VPAD32(cp1) VPAD32(cp2) VPAD32(cp3) VPAD32(cp4) VPAD32(cp5)
    VPAD32(cp6) VPAD16(cp7) VPAD8(cp8) VPAD4(cp9) VPAD1(cp10_0) VPAD1(cp10_1)
    virtual void ShowMenu() = 0;                                   // +0x7f0 (slot 254)
};

struct ITooltipSys3 {
    VPAD4(ts0) VPAD1(ts1) VPAD1(ts2)
    virtual int GetTimeMillis() = 0;                               // +0x030 (slot 6)
};

struct TooltipData3 {
    u8 m_pad00[0x30];
    int m_nNextTime30;             // +0x30
    int m_nDelay34;                // +0x34
    u8 m_nFlags38;                 // +0x38
};

struct PanelTooltip3 {
    u8 m_pad00[0x40];
    TooltipData3* m_pTooltip40;    // +0x40
};

struct SecHdrSlot3 {
    u64 m_q00;
    u8* m_pHdr08;                  // +0x08
    u8 m_pad10[0x28];              // sizeof = 0x38
};

struct SecItemBtn3 {
    u8 m_pad00[0x328];
    int m_nItemId328;              // +0x328
};

struct SecListV243_3 {
    u8 m_pad00[0x298];
    SecHdrSlot3* m_pSecs298;       // +0x298
    u8 m_pad2a0[0x10];
    int m_nSecCount2b0;            // +0x2b0
    u8 m_pad2b4[0x74];
    SecItemBtn3** m_pSorted328;    // +0x328
    u8 m_pad330[0x10];
    int m_nSortedCount340;         // +0x340
};

struct ISurfColorRGBA3 {
    // slot 14 = 0x70, slot 25 = 0xc8
    VPAD8(sc0) VPAD4(sc1) VPAD1(sc2_0) VPAD1(sc2_1)
    virtual void DrawSetTextColorRGBA(int r, int g, int b, int a) = 0; // +0x070 (slot 14)
    VPAD8(sc3) VPAD1(sc4_0) VPAD1(sc4_1)
    virtual void DrawSetColorRGBA(int r, int g, int b, int a) = 0;     // +0x0c8 (slot 25)
};

struct ISliderCtorPanel3 {
    VPAD4(s0) VPAD1(s1)
    virtual void Repaint28() = 0;                                  // +0x028 (slot 5)
    VPAD32(s2) VPAD32(s3) VPAD32(s4) VPAD32(s5) VPAD32(s6) VPAD32(s7)
    VPAD32(s8) VPAD16(s9) VPAD8(s10) VPAD4(s11) VPAD1(s12_0) VPAD1(s12_1) VPAD1(s12_2)
    virtual void GetTrackRect828(int& x, int& y, int& w, int& h) = 0; // +0x828 (slot 261)
    virtual void ValueToPos830(int val, float& outPos) = 0;        // +0x830 (slot 262)

    u8 m_pad08[0x28];
    u8* m_pDragDrop30;             // +0x030
    u8 m_pad38[0x243];
    u8 m_b27b;                     // +0x27b
    int m_n27c;                    // +0x27c
    int m_n280;                    // +0x280
    u8 m_pad284[0x10];
    int m_n294;                    // +0x294
    int m_n298;                    // +0x298
    int m_n29c;                    // +0x29c
    int m_n2a0;                    // +0x2a0
    int m_n2a4;                    // +0x2a4
    int m_n2a8;                    // +0x2a8
    u32 m_pad2ac;
    u64 m_q2b0;                    // +0x2b0
    u64 m_q2b8;                    // +0x2b8
    float m_fl2c0;                 // +0x2c0
    u32 m_pad2c4;
    u64 m_q2c8;                    // +0x2c8
    u64 m_q2d0;                    // +0x2d0
    u64 m_q2d8;                    // +0x2d8
    u64 m_q2e0;                    // +0x2e0
    int m_n2e8;                    // +0x2e8
    u32 m_pad2ec;
    u8 m_nFlags2f0;                // +0x2f0
};

struct IImagePanelCtor3 {
    VPAD4(i0) VPAD1(i1)
    virtual void Repaint28() = 0;                                  // +0x028 (slot 5)

    u8 m_pad08[0x90];
    u32 m_nFlags98;                // +0x098
    u8 m_pad9c[0x1e4];
    u64 m_q280;                    // +0x280
    u64 m_q288;                    // +0x288
    u64 m_q290;                    // +0x290
    u64 m_q298;                    // +0x298
    u64 m_q2a0;                    // +0x2a0
    ColorInit0 m_Col2a8;           // +0x2a8
    ColorInit0 m_Col2ac;           // +0x2ac
    int m_n2b0;                    // +0x2b0
    u8 m_b2b4;                     // +0x2b4
    u8 m_pad2b5[3];
    int m_n2b8;                    // +0x2b8
    u64 m_q2bc;                    // +0x2bc (unaligned? wait: 2bc is 4-byte aligned!)
    u64 m_q2c4;                    // +0x2c4
    float m_fl2cc;                 // +0x2cc
    int m_n2d0;                    // +0x2d0
};

#pragma pack(push, 4)
struct IImagePanelCtor4_3 {
    void** m_pVftable;             // +0x000
    u8 m_pad08[0x90];
    u32 m_nFlags98;                // +0x098
    u8 m_pad9c[0x1e4];
    u64 m_q280;                    // +0x280
    u64 m_q288;                    // +0x288
    u64 m_q290;                    // +0x290
    u64 m_q298;                    // +0x298
    u64 m_q2a0;                    // +0x2a0
    u32 m_Col2a8;                  // +0x2a8
    u32 m_Col2ac;                  // +0x2ac
    int m_n2b0;                    // +0x2b0
    u8 m_b2b4;                     // +0x2b4
    u8 m_pad2b5[3];
    int m_n2b8;                    // +0x2b8
    u64 m_q2bc;                    // +0x2bc
    u64 m_q2c4;                    // +0x2c4
    float m_fl2cc;                 // +0x2cc
    int m_n2d0;                    // +0x2d0
};
#pragma pack(pop)

struct AnimImgCtorPanel3 {
    void** m_pVftable;             // +0x000
    u8 m_pad08[0x60];
    void* m_pVPanel68;             // +0x068
    u8 m_pad70[0x20c];
    u32 m_dw27c;                   // +0x27c
    u32 m_dw280;                   // +0x280
    int m_n284;                    // +0x284
    u64 m_q288;                    // +0x288
    u64 m_q290;                    // +0x290
    u64 m_q298;                    // +0x298
    int m_n2a0;                    // +0x2a0
    u32 m_pad2a4;
    u64 m_q2a8;                    // +0x2a8
    u8 m_b2b0;                     // +0x2b0
    u8 m_b2b1;                     // +0x2b1
    u8 m_b2b2;                     // +0x2b2
};

struct IVPanelOwner3 {
    virtual void* GetVPanel0() = 0;                                // +0x000 (slot 0)
    VPAD32(vp0) VPAD8(vp1) VPAD4(vp2) VPAD1(vp3_0) VPAD1(vp3_1) VPAD1(vp3_2)
    virtual void SetParent180(void* pParent) = 0;                  // +0x180 (slot 48)

    u8 m_pad08[0x90];
    union {
        u32 m_nFlags98;
        PanelFlagsBits3 m_FlagsBits98;
    };                             // +0x098
    u8 m_pad9c[0x58];
    int m_nCursorF4;               // +0x0f4
    u8 m_padf8[0x184];
    int m_n27c;                    // +0x27c
};

struct IIPanelSetSize3 {
    VPAD8(ip0) VPAD1(ip1) VPAD1(ip2) VPAD1(ip3)
    virtual void SetSize58(void* vp, int w, int h) = 0;            // +0x058 (slot 11)
};

struct SchemeMgrCtor3 {
    void** m_pVftable;             // +0x000
    u8 m_b08;                      // +0x008
    u8 m_pad09[7];
    u64 m_q10; u64 m_q18; u64 m_q20; u64 m_q28;
    u64 m_q30; u64 m_q38; u64 m_q40; u64 m_q48;
    u64 m_q50; u64 m_q58; u64 m_q60; u64 m_q68;
    u64 m_pad70;
    u64 m_q78; u64 m_q80; u64 m_q88; int m_n90; u32 m_pad94;
    u64 m_q98; u64 m_qa0;
    u64 m_qa8; u64 m_qb0; u64 m_qb8; int m_nc0; u32 m_padc4;
    u64 m_qc8;
    u64 m_qd0;
    int m_nd8; u32 m_paddc;
    u64 m_qe0; u64 m_qe8; u64 m_qf0; int m_nf8; u32 m_padfc;
    u64 m_q100; u64 m_q108; u64 m_q110; int m_n118;
};

struct ISecItemVis3 {
    VPAD32(si0) VPAD4(si1) VPAD1(si2_0) VPAD1(si2_1) VPAD1(si2_2)
    virtual bool IsVisible138() = 0;                               // +0x138 (slot 39)
};

struct SecItemEntry16_3 {
    ISecItemVis3* m_pPanel;        // +0x00
    u64 m_q08;                     // +0x08 (sizeof = 0x10)
};

struct ISecListBounds3 {
    // slot 272 = 0x880
    VPAD32(sl0) VPAD32(sl1) VPAD32(sl2) VPAD32(sl3) VPAD32(sl4) VPAD32(sl5)
    VPAD32(sl6) VPAD32(sl7) VPAD16(sl8)
    virtual bool IsItemIDValid880(int id) = 0;                     // +0x880 (slot 272)

    u8 m_pad08[0x2b0];
    SecItemEntry16_3* m_pItems2b8; // +0x2b8
};

struct PanelListSettings3 {
    u8 m_pad00[0x300];
    bool m_b300;                   // +0x300
    u8 m_pad301;
    bool m_b302;                   // +0x302
};

struct ISchemeReload3 {
    VPAD16(sr0) VPAD8(sr1) VPAD1(sr2_0) VPAD1(sr2_1)
    virtual void ReloadD0(const char* name) = 0;                   // +0x0d0 (slot 26)
};

struct ISchemeMgrLoad3 {
    VPAD16(sm0) VPAD1(sm1_0) VPAD1(sm1_1)
    virtual ISchemeReload3* GetScheme90() = 0;                     // +0x090 (slot 18)
};

struct DualBufElem3 {
    void** m_pVftable;             // +0x00
    u64 m_q08; u64 m_q10; u64 m_q18; int m_n20; u32 m_pad24;
    u64 m_q28; u64 m_q30; u64 m_q38; int m_n40; u32 m_pad44;
    u64 m_pad48;                   // sizeof = 0x50
};

struct DualBufPair3B {
    DualBufElem3 m_Buf0;           // +0x00
    DualBufElem3 m_Buf1;           // +0x50
    u64 m_qA0;                     // +0xa0
};

struct ILabelInit3B {
    // slot 77 = 0x268
    VPAD32(l0) VPAD32(l1) VPAD8(l2) VPAD4(l3) VPAD1(l4)
    virtual void SetHighlight268(bool b) = 0;                      // +0x268 (slot 77)

    u8 m_pad08[0x278];
    int m_n280;                    // +0x280
    u8 m_pad284[0x2c];
    u64 m_q2b0;                    // +0x2b0
    u32 m_Col2b8;                  // +0x2b8
    u32 m_Col2bc;                  // +0x2bc
    u64 m_pad2c0;
    int m_n2c8;                    // +0x2c8
    u32 m_pad2cc;
    u64 m_q2d0;                    // +0x2d0
    u64 m_q2d8;                    // +0x2d8
    u64 m_q2e0;                    // +0x2e0
    u64 m_q2e8;                    // +0x2e8
    u64 m_q2f0;                    // +0x2f0
    u8 m_pad2f8;
    u16 m_w2f9;                    // +0x2f9
    u32 m_dw2fb;                   // +0x2fb (unaligned)
    u8 m_pad2ff;
    u16 m_w300;                    // +0x300
    u16 m_pad302;
    int m_n304;                    // +0x304
    u64 m_q308;                    // +0x308
    u64 m_q310;                    // +0x310
};

#pragma pack(push, 1)
struct LabelInitPack3 {
    u8 m_pad00[0x2f9];
    u16 m_w2f9;                    // +0x2f9
    u32 m_dw2fb;                   // +0x2fb
};
#pragma pack(pop)

struct IListTooltip3 {
    VPAD1(lt0)
    virtual void SetText8(const char* text) = 0;                   // +0x008 (slot 1)

    u8 m_pad08[0x2c];
    int m_nDelay34;                // +0x34
    u8 m_nFlags38;                 // +0x38
};

struct IColHdrImg3 {
    // slot 261 = 0x828, slot 270 = 0x870
    VPAD32(c0) VPAD32(c1) VPAD32(c2) VPAD32(c3) VPAD32(c4) VPAD32(c5)
    VPAD32(c6) VPAD32(c7) VPAD4(c8) VPAD1(c9)
    virtual void SetImage828(int idx, void* img, int align) = 0;   // +0x828 (slot 261)
    VPAD8(c10)
    virtual void SetImageIdx870(int idx) = 0;                      // +0x870 (slot 270)
};

struct ListColSlot120_3 {
    IColHdrImg3* m_pHeader;        // +0x00
    u8 m_pad08[0x70];              // sizeof = 0x78
};

struct ImageListWrap3 {
    void** m_pImages;              // +0x00
};

struct ListPanelHdr3 {
    u8 m_pad00[0x288];
    ListColSlot120_3* m_pCols288;  // +0x288
    u8 m_pad290[0x40];
    u8* m_pColOrder2d0;            // +0x2d0
    u8 m_pad2d8[0x120];
    ImageListWrap3* m_pImgList3f8; // +0x3f8
};

struct ISecListAdd3 {
    // slot 249 = 0x7c8
    VPAD32(sa0) VPAD32(sa1) VPAD32(sa2) VPAD32(sa3) VPAD32(sa4) VPAD32(sa5)
    VPAD32(sa6) VPAD16(sa7) VPAD8(sa8) VPAD1(sa9)
    virtual void ModifyItem7C8(int itemID, int secID, void* data) = 0; // +0x7c8 (slot 249)

    u8 m_pad08[0x2b0];
    SecItemEntry16_3* m_pItems2b8; // +0x2b8
    u8 m_pad2c0[0x68];
    void** m_pSorted328;           // +0x328
    u8 m_pad330[0x10];
    int m_nSortedCount340;         // +0x340
    u8 m_pad344[0x2d];
    u8 m_bLayoutDirty371;          // +0x371
};

struct ILocalizeLookup3 {
    // slot 160 = 0x500
    VPAD32(ll0) VPAD32(ll1) VPAD32(ll2) VPAD32(ll3) VPAD32(ll4)
    virtual u16 FindIndex500(const char* token) = 0;               // +0x500 (slot 160)
};

struct IRichTextTS3 {
    // slot 245 = 0x7a8
    VPAD32(rt0) VPAD32(rt1) VPAD32(rt2) VPAD32(rt3) VPAD32(rt4) VPAD32(rt5)
    VPAD32(rt6) VPAD16(rt7) VPAD4(rt8) VPAD1(rt9)
    virtual void InsertChar7A8(u16 ch) = 0;                        // +0x7a8 (slot 245)

    u8 m_pad08[0x3c0];
    u8 m_CritSec3c8[0x28];         // +0x3c8
};

struct IRichTextTSFull3 {
    // slot 239 = 0x778, slot 265 = 0x848
    VPAD32(r0) VPAD32(r1) VPAD32(r2) VPAD32(r3) VPAD32(r4) VPAD32(r5)
    VPAD32(r6) VPAD8(r7) VPAD4(r8) VPAD1(r9_0) VPAD1(r9_1) VPAD1(r9_2)
    virtual void SetText778(const char* text) = 0;                 // +0x778 (slot 239)
    VPAD16(r10) VPAD8(r11) VPAD1(r12)
    virtual void OnMouseWheeled848(int delta) = 0;                 // +0x848 (slot 265)

    u8 m_pad08[0x278];
    ISecItemVis3* m_pSubPanel280;  // +0x280
    u8 m_pad288[0x140];
    u8 m_CritSec3c8[0x28];         // +0x3c8
};

struct IEditableLoad3 {
    // slot 239 = 0x778, slot 240 = 0x780
    VPAD32(e0) VPAD32(e1) VPAD32(e2) VPAD32(e3) VPAD32(e4) VPAD32(e5)
    VPAD32(e6) VPAD8(e7) VPAD4(e8) VPAD1(e9_0) VPAD1(e9_1) VPAD1(e9_2)
    virtual void LoadControlSettings778(const char* res, const char* path, void* kv, void* cond) = 0; // +0x778
    virtual void ApplyUserConfig780(const char* res, int a3) = 0;  // +0x780
};

struct IAnalogBarScheme3 {
    // slot 66 = 0x210
    VPAD32(a0) VPAD32(a1) VPAD1(a2_0) VPAD1(a2_1)
    virtual void SetBgColor210(ColorPod3 col) = 0;                 // +0x210 (slot 66)

    u8 m_pad08[0xd8];
    u32 m_BgColorE0;               // +0xe0
};

struct ICaptionParent3 {
    // slot 297 = 0x948
    VPAD32(c0) VPAD32(c1) VPAD32(c2) VPAD32(c3) VPAD32(c4) VPAD32(c5)
    VPAD32(c6) VPAD32(c7) VPAD32(c8) VPAD8(c9) VPAD1(c10)
    virtual void OnCaptionCursorExited948() = 0;                   // +0x948 (slot 297)
};

struct CaptionGripPanel3 {
    u8 m_pad00[0x40];
    TooltipData3* m_pTooltip40;    // +0x40
    u8 m_pad48[0x230];
    ICaptionParent3* m_pParent278; // +0x278
    u8 m_pad280[8];
    u8 m_bDragging288;             // +0x288
};

struct ISchemeBorder3 {
    VPAD1(sb0) VPAD1(sb1)
    virtual void* GetBorder10(const char* name) = 0;               // +0x010 (slot 2)
    virtual u64 GetFont18(const char* name, bool prop) = 0;        // +0x018 (slot 3)
};

struct IPanelBorderFont3 {
    // slot 74 = 0x250, slot 279 = 0x8b8
    VPAD32(p0) VPAD32(p1) VPAD8(p2) VPAD1(p3_0) VPAD1(p3_1)
    virtual void SetBorder250(void* b) = 0;                        // +0x250 (slot 74)
    VPAD32(p4) VPAD32(p5) VPAD32(p6) VPAD32(p7) VPAD32(p8) VPAD32(p9)
    VPAD8(p10) VPAD4(p11)
    virtual void SetFont8B8(u32 font) = 0;                         // +0x8b8 (slot 279)
};

struct NavComboV352_3 {
    u8 m_pad00[0x770];
    u8* m_pSub770;                 // +0x770
};

struct IConVarVal3 {
    VPAD1(cv0)
    virtual void SetInt8(int val) = 0;                             // +0x008 (slot 1)
};

struct ICvarToggle3 {
    // slot 287 = 0x8f8
    VPAD32(ct0) VPAD32(ct1) VPAD32(ct2) VPAD32(ct3) VPAD32(ct4) VPAD32(ct5)
    VPAD32(ct6) VPAD32(ct7) VPAD16(ct8) VPAD8(ct9) VPAD4(ct10) VPAD1(ct11_0) VPAD1(ct11_1) VPAD1(ct11_2)
    virtual bool IsSelected8F8() = 0;                              // +0x8f8 (slot 287)

    u8 m_pad08[0x490];
    IConVarVal3* m_pConVar498;     // +0x498
    u8 m_pad4a0[8];
    bool m_bStartValue4a8;         // +0x4a8
};

struct IImageSurfDraw3 {
    // slot 14 = 0x70, slot 16 = 0x80, slot 19 = 0x98, slot 20 = 0xa0
    // slot 25 = 0xc8, slot 26 = 0xd0, slot 30 = 0xf0, slot 35 = 0x118
    VPAD8(i0) VPAD4(i1) VPAD1(i2_0) VPAD1(i2_1)
    virtual void DrawSetTextColor70(int r, int g, int b, int a) = 0; // +0x070 (slot 14)
    VPAD1(i3)
    virtual void DrawFilledRect80(int x0, int y0, int x1, int y1) = 0; // +0x080 (slot 16)
    VPAD1(i4_0) VPAD1(i4_1)
    virtual void DrawOutlinedRect98(int x0, int y0, int x1, int y1) = 0; // +0x098 (slot 19)
    virtual void DrawLineA0(int x0, int y0, int x1, int y1) = 0;   // +0x0a0 (slot 20)
    VPAD4(i5)
    virtual void DrawSetColorC8(int r, int g, int b, int a) = 0;   // +0x0c8 (slot 25)
    virtual void DrawSetTextPosD0(int x, int y) = 0;               // +0x0d0 (slot 26)
    VPAD1(i6_0) VPAD1(i6_1) VPAD1(i6_2)
    virtual void DrawPrintTextF0(const u16* text, int len) = 0;    // +0x0f0 (slot 30)
    VPAD4(i7)
    virtual void DrawUnicodeChar118(u16 ch) = 0;                   // +0x118 (slot 35)
};

struct ImagePos3 {
    void* m_pVftable;              // +0x00
    int m_nX08;                    // +0x08
    int m_nY0c;                    // +0x0c
};

struct IButtonArmed3 {
    // slot 72 = 0x240
    VPAD32(ba0) VPAD32(ba1) VPAD8(ba2)
    virtual void InvalidateLayout240(bool now, bool reload) = 0;   // +0x240 (slot 72)

    u8 m_pad08[0x318];
    u16 m_wFlags320;               // +0x320
};

struct ILabelTextAlign3 {
    // slot 259 = 0x818, slot 265 = 0x848
    VPAD32(l0) VPAD32(l1) VPAD32(l2) VPAD32(l3) VPAD32(l4) VPAD32(l5)
    VPAD32(l6) VPAD32(l7) VPAD1(l8_0) VPAD1(l8_1) VPAD1(l8_2)
    virtual void SetText818(const void* a, int b) = 0;             // +0x818 (slot 259)
    VPAD4(l9) VPAD1(l10)
    virtual void PrepText848(const void* a, int b) = 0;            // +0x848 (slot 265)
};

struct LabelWrap3 {
    // slot 72 = 0x240
    VPAD32(lw0) VPAD32(lw1) VPAD8(lw2)
    virtual void InvalidateLayout240(bool now, bool reload) = 0;   // +0x240 (slot 72)

    u8 m_pad08[0x280];
    u8* m_pTextImg288;             // +0x288
    u8 m_pad290[0x66];
    u8 m_bWrap2f6;                 // +0x2f6
};

struct IBuildGroupLoad3 {
    VPAD4(bg0)
    virtual void LoadControlSettings20(const char* res, const char* path, void* kv, void* cond) = 0; // +0x020 (slot 4)
};

struct EditableLoadBg3 {
    // slot 72 = 0x240
    VPAD32(el0) VPAD32(el1) VPAD8(el2)
    virtual void InvalidateLayout240(bool now, bool reload) = 0;   // +0x240 (slot 72)

    u8 m_pad08[0x278];
    IBuildGroupLoad3* m_pBuildGroup280; // +0x280
};

struct IScrollBarVal3 {
    // slot 239 = 0x778, slot 240 = 0x780
    VPAD32(sb0) VPAD32(sb1) VPAD32(sb2) VPAD32(sb3) VPAD32(sb4) VPAD32(sb5)
    VPAD32(sb6) VPAD8(sb7) VPAD4(sb8) VPAD1(sb9_0) VPAD1(sb9_1) VPAD1(sb9_2)
    virtual void SetValue778(int v) = 0;                           // +0x778 (slot 239)
    virtual int GetValue780() = 0;                                 // +0x780 (slot 240)
};

struct ListViewWheel3 {
    u8 m_pad00[0x280];
    IScrollBarVal3* m_pScrollBar280; // +0x280
};

struct IMenuButtonScheme3 {
    // slot 261 = 0x828
    VPAD32(mb0) VPAD32(mb1) VPAD32(mb2) VPAD32(mb3) VPAD32(mb4) VPAD32(mb5)
    VPAD32(mb6) VPAD32(mb7) VPAD4(mb8) VPAD1(mb9)
    virtual void SetImage828(int idx, void* img, int align) = 0;   // +0x828 (slot 261)

    u8 m_pad08[0x480];
    void* m_pDropImg488;           // +0x488
};

struct ISliderPos3 {
    // slot 239 = 0x778, slot 249 = 0x7c8
    VPAD32(sp0) VPAD32(sp1) VPAD32(sp2) VPAD32(sp3) VPAD32(sp4) VPAD32(sp5)
    VPAD32(sp6) VPAD8(sp7) VPAD4(sp8) VPAD1(sp9_0) VPAD1(sp9_1) VPAD1(sp9_2)
    virtual void SetValue778(int v, bool trigger) = 0;             // +0x778 (slot 239)
    VPAD8(sp10) VPAD1(sp11)
    virtual int PosToValue7C8(int pos, int mode) = 0;              // +0x7c8 (slot 249)

    u8 m_pad08[0x274];
    int m_nNobPos27c;              // +0x27c
};

struct IToggleBtn3 {
    // slot 287 = 0x8f8, slot 321 = 0xa08
    VPAD32(tb0) VPAD32(tb1) VPAD32(tb2) VPAD32(tb3) VPAD32(tb4) VPAD32(tb5)
    VPAD32(tb6) VPAD32(tb7) VPAD16(tb8) VPAD8(tb9) VPAD4(tb10) VPAD1(tb11_0) VPAD1(tb11_1) VPAD1(tb11_2)
    virtual bool IsSelected8F8() = 0;                              // +0x8f8 (slot 287)
    VPAD32(tb12) VPAD1(tb13)
    virtual void SetSelectedA08(bool sel) = 0;                     // +0xa08 (slot 321)
};

struct UtlVecGrow3 {
    void* m_pElems;                // +0x00
    s64 m_nCap08;                  // +0x08
    u64 m_q10;                     // +0x10
    int m_nCount18;                // +0x18
};

struct ILocalizePanel3 {
    // slot 250 = 0x7d0
    VPAD32(lp0) VPAD32(lp1) VPAD32(lp2) VPAD32(lp3) VPAD32(lp4) VPAD32(lp5)
    VPAD32(lp6) VPAD16(lp7) VPAD8(lp8) VPAD1(lp9_0) VPAD1(lp9_1)
    virtual void GetDialogVarStr(const char* name, char* buf, int maxlen, void* arg) = 0; // +0x7d0 (slot 250)
};

} // namespace vgui

extern "C" {
extern vgui::IImageSurfDraw3* g_pImageSurfCtrl3;
void TextImg_RecalcWrap3(void* textImg);
void Button_ApplySchemeBaseCtrl3(void* self, void* scheme);
void UtlVec_GrowByDeltaCtrl3(void* vec, s64 delta);

int RichText_BaseV289_3(void* self, int a2, int a3);
void RichText_BaseV290_3(void* self, void* a2, void* a3);
void RichText_BaseV107_3(void* self, int a2, int a3);
void RichText_BaseV11_3(void* self, int a2, int a3);
void RichText_BaseV294_3(void* self, int a2, int a3);
bool RichText_BaseV14_3(void* self, void* a2);
int RichText_BaseV295_3(void* self, void* a2);
void RichText_BaseV266_3(void* self, bool a2);
void RichText_BaseV240_3(void* self, void* a2);
void RichText_BaseV239_3(void* self, void* a2);
void RichText_BaseV250_3(void* self, u16 a2);
void RichText_BaseV252_3(void* self, void* a2);
void RichText_BaseV251_3(void* self, void* a2);
void RichText_BaseV94_3(void* self, void* a2);
void RichText_BaseV95_3(void* self, void* a2);
void RichText_BaseV96_3(void* self, void* a2);
void RichText_BaseV243_3(void* self, int a2);
void RichText_BaseV268_3(void* self, int a2);
void RichText_BaseV269_3(void* self, int a2);
void Panel_ApplySchemeBaseCtrl3(void* self, void* scheme);
void TextEntry_ApplySchemeBaseCtrl3(void* self, void* scheme);
void NavCombo_BaseSub352_3(void* self, bool b, int v);
extern u8 g_EmptyConVarVal3[];

extern void* g_Vtbl_DualBufElem3[];
extern vgui::ILocalizeLookup3* g_pLocalizeCtrl3;
void DualBuf_ReserveCtrl3(void* vec, int count);
void DualBuf_InitElemCtrl3(void* elem);
vgui::IListTooltip3* Panel_GetTooltipCtrl3(void* panel);
void* RichText_BaseV283_3(void* self, void* a2, void* a3, void* a4);
void RichText_BaseV242_3(void* self, int a2, void* a3, int a4);
void RichText_BaseV241_3(void* self, int a2, void* a3, int a4);
void RichText_BaseV288_3(void* self, int a2, void* a3, void* a4);

extern void* g_Vtbl_SliderCtor3[];
extern void* g_Vtbl_ImagePanelCtor3[];
extern void* g_Vtbl_AnimImgCtor3[];
extern void* g_Vtbl_RichTextSubCtor3[];
extern void* g_Vtbl_DividerCtor3[];
extern void* g_Vtbl_TreeViewSubCtor3[];
extern void* g_Vtbl_SchemeMgrCtor3[];
extern vgui::IIPanelSetSize3* g_pIPanelCtrl3;
extern u64 g_nSchemePrefixLen3;
extern const char* g_pszLastSchemeTag3;
void RichTextSub_GetClassName3();
void TreeViewSub_GetClassName3();
void Panel_GetBoundsCtrl3(void* p, int* x, int* y, int* w, int* h);
void SecItem_GetCellBounds3(void* p, int col, int* x, int* w);
void Panel_GetSettingsCtrl3(void* p, void* kv);
int V_strnicmpCtrl3(const char* a, const char* b, u64 n);
char* strstr_ctrl3(const char* a, const char* b);

extern vgui::ISurfaceCtrl3* g_pSurfaceCtrl3;
extern vgui::IVGuiCtrl3* g_pVGuiCtrl3;
extern vgui::IVGuiSystemCtrl3* g_pVGuiSystemCtrl3;
extern u8 g_CommandLineObj3[];
extern bool g_bCommandLineInit3;
extern u8* g_pRuiFontCvar3;
extern u8 g_KeyValuesSysObj3[];
extern u8 g_AnimSymTable3[];
extern u8 g_EmptyCvarRef3[];
extern void* g_Vtbl_AnimatingImagePanel3;
extern void* g_Vtbl_ImagePanel3;
extern void* g_Vtbl_ClickPanel3;
extern void* g_Vtbl_NavCombo3;
extern void* g_Vtbl_RichTextThreadSafe3;
extern void* g_Vtbl_ToggleButton3;
extern void* g_Vtbl_MenuSeparator3;
extern void* g_Vtbl_InlineEditPanel3;
extern void* g_Vtbl_RichText3;
extern void* g_Vtbl_Slider3;
extern void* g_Vtbl_ProgressBar3;
extern void* g_Vtbl_TreeNodeText3;
extern void* g_Vtbl_MenuBar3;
extern u8 g_StaticPanelDataC37A0[];
extern u8 g_StaticPanelDescCC580[];
extern u8 g_StaticPanelObjCC690[];
extern void* g_Vtbl_DualBufSub3;
extern vgui::IKeyValuesSysHolderV3 g_KVHolderCtrl3;
extern char g_szRadioDescBuf1_3[0x400];
extern char g_szRadioDescBuf2_3[0x400];
extern char g_szRadioDescBuf3_3[0x400];
extern char g_szUrlDescBuf1_3[0x400];
extern char g_szUrlDescBuf2_3[0x400];
extern void* g_pSymTableCtrl3;
extern vgui::ISurfColorRGBA3* g_pSurfRgbaCtrl3;
extern vgui::ITooltipSys3* g_pTooltipSysCtrl3;
extern char g_szDialogVarTmp3[512];

void NavCombo_BaseV352_3(void* self, bool b, int v);
u16* BuildMode_FindEntryCtrl3(int id);
void SymTable_EnsureInitCtrl3();
const char* SymTable_StringCtrl3(void* tbl, const u16* pSym);
int KV_GetIntCtrl3(void* kv, const char* name, int def);
float KV_GetFloatCtrl3(void* kv, const char* name, float def);
void KV_SetWStringCtrl3(void* kv, const char* name, const u16* val);
void UtlVec16_GrowCtrl3(void* vec, int delta);
void StdStr_AssignCtrl3(void* str, const char* src, u64 len);
double atof_ctrl3(const char* s);
int atoi_ctrl3(const char* s);
void Panel_RegisterBuildIdCtrl3(int id, void* self);
void TextEntry_OnKillFocusCombo3(void* self);
void TextEntry_SelectNoneCombo3(void* self, bool b);

void DualBuf_InitMem3(void* pMem, int nSize);
void DualBuf_Reset3(void* pSub);
char* strncpy_ctrl3(char* dst, const char* src, u64 n);
int V_snprintf_ctrl3(char* dst, int sz, const char* fmt, ...);
int V_snprintf_url3(char* dst, int sz, const char* fmt, ...);
void* BuildGroup_FindPanel3(void* self, const char* name);
u8* ListHeader_GetLabel3(void* hdr);
int SectionedList_AllocItem3(void* self);
void Vec_GrowSorted3(void* vec);
void ListPanel_OnSortFuncChanged3(void* self, int col);
void* KV_InitTwoInt3(void* kv, const char* name, const char* k1, int v1, const char* k2, int v2);
void* KV_InitOneInt3(void* kv, const char* name, const char* k1, int v1);
void Panel_PostActionSignal3(void* self, void* kv);
void KV_DtorCtrl3(void* kv);
void* KV_MakeCopyCtrl3(void* kv);
void RichText_AddFmt3(void* vec, const vgui::RichTextFmtEntry3* entry);
void CUtlSymbol_AssignCtrl3(void* sym, const char* name);
void ImageList_DestroyCtrl3(void* list);
void Vec_GrowByCtrl3(void* vec, s64 delta);
void DLList_UnlinkCtrl3(void* list, vgui::DLNode3* node);
void AnimImg_PushCtrl3(void* vec, void** pImg);
void Panel_SetSizeCtrl3(void* self, int w, int h);
u16* RBTree_GetNodeCtrl3(void* tree, u16 idx);
void TreeNodeText_EndEditCtrl3(void* txt, bool b);
void TreeNodeText_BeginEditCtrl3(void* txt);
void Panel_OnMouseDblPressedCtrl3(void* self);
void Label_GetContentSizeCtrl3(void* self, int& w, int& h);
void* Memmove_Ctrl3(void* dst, const void* src, u64 n);
void* EditablePanel_GetDialogVars3(void* self);
void KV_SetStringValCtrl3(void* kvNode, const char* val);
void EditablePanel_OnDialogVarsChanged3(void* self);

void* Panel_GetMsgMapMgr3();
vgui::PanelMap3* Panel_FindMsgMap3(void* mgr, const char* name);
void* GetAnimations_140489E10();
vgui::PanelMapData3* FindAnimations_140489AF0(void* mgr, const char* name);
void* Panel_GetKbMapMgr3();
vgui::PanelMap3* Panel_FindKbMap3(void* mgr, const char* name);
void Panel_RegisterMsgMapEntry3(vgui::PanelMap3* map, const vgui::PanelMsgEntry3* entry);

void Panel_Ctor3(void* self, void* parent, const char* name);
void Panel_CtorNoName3(void* self);
void RichTextCommon_Ctor3(void* self, void* parent, const char* name);
void ComboBox_Ctor3(void* self, void* parent, const char* name, int numLines, bool allowEdit);
void Button_Ctor3(void* self, void* parent, const char* name, const char* text, void* target, const char* cmd);
void TextEntry_Ctor3(void* self, void* parent, const char* name);
void Panel_AddActionSignalTarget3(void* self, void* target);
void Panel_RegisterColorOverride3(void* self, void* pCol, const char* name);
void Label_ApplySchemeSettings3(void* self, void* scheme);
void ListViewItem_UpdateColors3(void* self);
void VPanelHandle_Set3(s64* h, void* panel);
void TextEntry_OnCursorEntered3(void* self);
void TextEntry_OnKillFocus3(void* self);
void TreeNodeText_FinishEdit3(void* self, bool b);
void QueryBox_OnCommand3(void* self, const char* cmd);
void Frame_OnKeyCodeTyped3(void* self, int code);
void TextImage_SetRuiFont3(void* textImg, u16 font);
void Frame_UpdateGrip3(void* self);
void ListViewPanel_OnItemMousePressed3(void* list, void* item, int code);
void ProgressBar_MsgSetProgress3();
void ProgressBar_MsgDialogVars3();
void TreeNodeText_MsgTextChanged3();
void MenuBar_MsgMenuClose3();
void MenuBar_MsgCursorEntered3();
u16* AnimSymTable_Add3(void* tbl, u16* outSym, const char* name);
void AnimCtrl_StopAnimForVar3(void* self, void* panel, u16 varSym, u16 subSym);
void AnimCtrl_StartAnimCmd3(void* self, void* panel, int idx, const vgui::AnimCmd3* cmd);
void RichText_AddFadeEntry3(void* vec, const vgui::RichTextFade3* entry);
void CheckButton_ApplySettings3(void* self, void* kv);
const char* KV_GetString3(void* kv, const char* key, const char* defVal);
int V_stricmp3(const char* a, const char* b);
void ConVarRef_Init3(void* ref, const char* name);
void CheckButton_SetSelected3(void* self, bool sel);
void KV_SetPtr3(void* kv, const char* key, void* val);

__declspec(dllimport) int InitializeCriticalSectionAndSpinCount(void* cs, u32 spin);
__declspec(dllimport) void EnterCriticalSection(void* cs);
__declspec(dllimport) void LeaveCriticalSection(void* cs);
__declspec(dllimport) int MultiByteToWideChar(u32 cp, u32 flags, const char* src, int srcLen, u16* dst, int dstLen);
}

#define DEFINE_GET_CLASS_NAME(vaHex, sym, strLit) \
const char* sym() { return strLit; }

#define DEFINE_GET_DATAMAP(sym, strLit) \
vgui::PanelMapData3* sym(void* self) { return FindAnimations_140489AF0(GetAnimations_140489E10(), strLit); }

#define INIT_VGUI_MAPS(clsName, baseName, fnRef) \
    do { \
        static bool s_msgInit = false; \
        if (!s_msgInit) { \
            s_msgInit = true; \
            vgui::PanelMap3* m = Panel_FindMsgMap3(Panel_GetMsgMapMgr3(), clsName); \
            m->m_pClassFn30 = (void*)&fnRef; \
            m->m_pBase28 = Panel_FindMsgMap3(Panel_GetMsgMapMgr3(), baseName); \
        } \
        static bool s_dataInit = false; \
        if (!s_dataInit) { \
            s_dataInit = true; \
            vgui::PanelMapData3* d = FindAnimations_140489AF0(GetAnimations_140489E10(), clsName); \
            d->m_pClassFn28 = (void*)&fnRef; \
            d->m_pBase20 = FindAnimations_140489AF0(GetAnimations_140489E10(), baseName); \
        } \
        static bool s_kbInit = false; \
        if (!s_kbInit) { \
            s_kbInit = true; \
            vgui::PanelMap3* k = Panel_FindKbMap3(Panel_GetKbMapMgr3(), clsName); \
            k->m_pClassFn70 = (void*)&fnRef; \
            k->m_pBase28 = Panel_FindKbMap3(Panel_GetKbMapMgr3(), baseName); \
        } \
    } while (0)

extern "C" {

// ---------------------------------------------------------------------------
// GetClassName helpers (8B each)
// ---------------------------------------------------------------------------

// @decomp va=0x140482df0 symbol=AnalogBar_GetClassName status=cleaned name=AnalogBar_GetClassName subsys=vgui_and_input
DEFINE_GET_CLASS_NAME(0x140482df0, AnalogBar_GetClassName, "AnalogBar")
// @decomp va=0x140482f00 symbol=ContinuousAnalogBar_GetClassName status=cleaned name=ContinuousAnalogBar_GetClassName subsys=vgui_and_input
DEFINE_GET_CLASS_NAME(0x140482f00, ContinuousAnalogBar_GetClassName, "ContinuousAnalogBar")
// @decomp va=0x140483dc0 symbol=AnimatingImagePanel_GetClassName status=cleaned name=AnimatingImagePanel_GetClassName subsys=vgui_and_input
DEFINE_GET_CLASS_NAME(0x140483dc0, AnimatingImagePanel_GetClassName, "AnimatingImagePanel")
// @decomp va=0x140484790 symbol=AnimationController_GetClassName status=cleaned name=AnimationController_GetClassName subsys=vgui_and_input
DEFINE_GET_CLASS_NAME(0x140484790, AnimationController_GetClassName, "AnimationController")
// @decomp va=0x140490160 symbol=BuildModeDialog_GetClassName status=cleaned name=BuildModeDialog_GetClassName subsys=vgui_and_input
DEFINE_GET_CLASS_NAME(0x140490160, BuildModeDialog_GetClassName, "BuildModeDialog")
// @decomp va=0x140490280 symbol=CSmallTextEntry_GetClassName status=cleaned name=CSmallTextEntry_GetClassName subsys=vgui_and_input
DEFINE_GET_CLASS_NAME(0x140490280, CSmallTextEntry_GetClassName, "CSmallTextEntry")
// @decomp va=0x140491250 symbol=CBuildModeNavCombo_GetClassName status=cleaned name=CBuildModeNavCombo_GetClassName subsys=vgui_and_input
DEFINE_GET_CLASS_NAME(0x140491250, CBuildModeNavCombo_GetClassName, "CBuildModeNavCombo")
// @decomp va=0x140496f80 symbol=Button_GetClassName status=cleaned name=Button_GetClassName subsys=vgui_and_input
DEFINE_GET_CLASS_NAME(0x140496f80, Button_GetClassName, "Button")
// @decomp va=0x14049b0a0 symbol=ComboBox_GetClassName status=cleaned name=ComboBox_GetClassName subsys=vgui_and_input
DEFINE_GET_CLASS_NAME(0x14049b0a0, ComboBox_GetClassName, "ComboBox")
// @decomp va=0x14049cb40 symbol=CControllerMap_GetClassName status=cleaned name=CControllerMap_GetClassName subsys=vgui_and_input
DEFINE_GET_CLASS_NAME(0x14049cb40, CControllerMap_GetClassName, "CControllerMap")
// @decomp va=0x14049dd10 symbol=CvarToggleCheckButton_GetClassName status=cleaned name=CvarToggleCheckButton_GetClassName subsys=vgui_and_input
DEFINE_GET_CLASS_NAME(0x14049dd10, CvarToggleCheckButton_GetClassName, "CvarToggleCheckButton")
// @decomp va=0x14049e340 symbol=Divider_GetClassName status=cleaned name=Divider_GetClassName subsys=vgui_and_input
DEFINE_GET_CLASS_NAME(0x14049e340, Divider_GetClassName, "Divider")
// @decomp va=0x1404a3640 symbol=FrameSystemButton_GetClassName status=cleaned name=FrameSystemButton_GetClassName subsys=vgui_and_input
DEFINE_GET_CLASS_NAME(0x1404a3640, FrameSystemButton_GetClassName, "FrameSystemButton")
// @decomp va=0x1404a82e0 symbol=GraphPanel_GetClassName status=cleaned name=GraphPanel_GetClassName subsys=vgui_and_input
DEFINE_GET_CLASS_NAME(0x1404a82e0, GraphPanel_GetClassName, "GraphPanel")
// @decomp va=0x1404a90b0 symbol=ImagePanel_GetClassName status=cleaned name=ImagePanel_GetClassName subsys=vgui_and_input
DEFINE_GET_CLASS_NAME(0x1404a90b0, ImagePanel_GetClassName, "ImagePanel")
// @decomp va=0x1404aa590 symbol=CInlineEditPanel_GetClassName status=cleaned name=CInlineEditPanel_GetClassName subsys=vgui_and_input
DEFINE_GET_CLASS_NAME(0x1404aa590, CInlineEditPanel_GetClassName, "CInlineEditPanel")
// @decomp va=0x1404aa9a0 symbol=Label_GetClassName status=cleaned name=Label_GetClassName subsys=vgui_and_input
DEFINE_GET_CLASS_NAME(0x1404aa9a0, Label_GetClassName, "Label")
// @decomp va=0x1404ae4f0 symbol=ListPanel_GetClassName status=cleaned name=ListPanel_GetClassName subsys=vgui_and_input
DEFINE_GET_CLASS_NAME(0x1404ae4f0, ListPanel_GetClassName, "ListPanel")
// @decomp va=0x1404b7790 symbol=ListViewPanel_GetClassName status=cleaned name=ListViewPanel_GetClassName subsys=vgui_and_input
DEFINE_GET_CLASS_NAME(0x1404b7790, ListViewPanel_GetClassName, "ListViewPanel")
// @decomp va=0x1404b78a0 symbol=ListViewItem_GetClassName status=cleaned name=ListViewItem_GetClassName subsys=vgui_and_input
DEFINE_GET_CLASS_NAME(0x1404b78a0, ListViewItem_GetClassName, "ListViewItem")
// @decomp va=0x1404ba870 symbol=MenuBar_GetClassName_1404BA870 status=cleaned name=MenuBar_GetClassName_1404BA870 subsys=vgui_and_input
DEFINE_GET_CLASS_NAME(0x1404ba870, MenuBar_GetClassName_1404BA870, "MenuBar")
// @decomp va=0x1404bb5a0 symbol=MenuButton_GetClassName status=cleaned name=MenuButton_GetClassName subsys=vgui_and_input
DEFINE_GET_CLASS_NAME(0x1404bb5a0, MenuButton_GetClassName, "MenuButton")
// @decomp va=0x1404bc400 symbol=MenuItem_GetClassName_1404BC400 status=cleaned name=MenuItem_GetClassName_1404BC400 subsys=vgui_and_input
DEFINE_GET_CLASS_NAME(0x1404bc400, MenuItem_GetClassName_1404BC400, "MenuItem")
// @decomp va=0x1404bdcc0 symbol=GuiMessageBox_GetClassName status=cleaned name=GuiMessageBox_GetClassName subsys=vgui_and_input
DEFINE_GET_CLASS_NAME(0x1404bdcc0, GuiMessageBox_GetClassName, "GuiMessageBox")
// @decomp va=0x1404befb0 symbol=CDragDropHelperPanel_GetClassName status=cleaned name=CDragDropHelperPanel_GetClassName subsys=vgui_and_input
DEFINE_GET_CLASS_NAME(0x1404befb0, CDragDropHelperPanel_GetClassName, "CDragDropHelperPanel")
// @decomp va=0x1404d63f0 symbol=PanelListPanel_GetClassName status=cleaned name=PanelListPanel_GetClassName subsys=vgui_and_input
DEFINE_GET_CLASS_NAME(0x1404d63f0, PanelListPanel_GetClassName, "PanelListPanel")
// @decomp va=0x1404d7a90 symbol=ProgressBar_GetClassName status=cleaned name=ProgressBar_GetClassName subsys=vgui_and_input
DEFINE_GET_CLASS_NAME(0x1404d7a90, ProgressBar_GetClassName, "ProgressBar")
// @decomp va=0x1404d7ba0 symbol=ContinuousProgressBar_GetClassName status=cleaned name=ContinuousProgressBar_GetClassName subsys=vgui_and_input
DEFINE_GET_CLASS_NAME(0x1404d7ba0, ContinuousProgressBar_GetClassName, "ContinuousProgressBar")
// @decomp va=0x1404d8680 symbol=QueryBox_GetClassName status=cleaned name=QueryBox_GetClassName subsys=vgui_and_input
DEFINE_GET_CLASS_NAME(0x1404d8680, QueryBox_GetClassName, "QueryBox")
// @decomp va=0x1404d8bc0 symbol=RadioButton_GetClassName status=cleaned name=RadioButton_GetClassName subsys=vgui_and_input
DEFINE_GET_CLASS_NAME(0x1404d8bc0, RadioButton_GetClassName, "RadioButton")
// @decomp va=0x1404d9d10 symbol=RichTextCommon_GetClassName status=cleaned name=RichTextCommon_GetClassName subsys=vgui_and_input
DEFINE_GET_CLASS_NAME(0x1404d9d10, RichTextCommon_GetClassName, "RichTextCommon")
// @decomp va=0x1404d9e50 symbol=RichText_GetClassName status=cleaned name=RichText_GetClassName subsys=vgui_and_input
DEFINE_GET_CLASS_NAME(0x1404d9e50, RichText_GetClassName, "RichText")
// @decomp va=0x1404d9f60 symbol=RichTextThreadSafe_GetClassName status=cleaned name=RichTextThreadSafe_GetClassName subsys=vgui_and_input
DEFINE_GET_CLASS_NAME(0x1404d9f60, RichTextThreadSafe_GetClassName, "RichTextThreadSafe")
// @decomp va=0x1404da070 symbol=ClickPanel_GetClassName status=cleaned name=ClickPanel_GetClassName subsys=vgui_and_input
DEFINE_GET_CLASS_NAME(0x1404da070, ClickPanel_GetClassName, "ClickPanel")
// @decomp va=0x1404e1e00 symbol=RotatingProgressBar_GetClassName status=cleaned name=RotatingProgressBar_GetClassName subsys=vgui_and_input
DEFINE_GET_CLASS_NAME(0x1404e1e00, RotatingProgressBar_GetClassName, "RotatingProgressBar")
// @decomp va=0x1404e28a0 symbol=ScalableImagePanel_GetClassName status=cleaned name=ScalableImagePanel_GetClassName subsys=vgui_and_input
DEFINE_GET_CLASS_NAME(0x1404e28a0, ScalableImagePanel_GetClassName, "ScalableImagePanel")
// @decomp va=0x1404e50d0 symbol=ScrollBarSlider_GetClassName status=cleaned name=ScrollBarSlider_GetClassName subsys=vgui_and_input
DEFINE_GET_CLASS_NAME(0x1404e50d0, ScrollBarSlider_GetClassName, "ScrollBarSlider")
// @decomp va=0x1404e6160 symbol=SectionedListPanel_GetClassName status=cleaned name=SectionedListPanel_GetClassName subsys=vgui_and_input
DEFINE_GET_CLASS_NAME(0x1404e6160, SectionedListPanel_GetClassName, "SectionedListPanel")
// @decomp va=0x1404e62a0 symbol=CSectionHeader_GetClassName status=cleaned name=CSectionHeader_GetClassName subsys=vgui_and_input
DEFINE_GET_CLASS_NAME(0x1404e62a0, CSectionHeader_GetClassName, "CSectionHeader")
// @decomp va=0x1404e6a40 symbol=CItemButton_GetClassName status=cleaned name=CItemButton_GetClassName subsys=vgui_and_input
DEFINE_GET_CLASS_NAME(0x1404e6a40, CItemButton_GetClassName, "CItemButton")
// @decomp va=0x1404ec5c0 symbol=Slider_GetClassName status=cleaned name=Slider_GetClassName subsys=vgui_and_input
DEFINE_GET_CLASS_NAME(0x1404ec5c0, Slider_GetClassName, "Slider")
// @decomp va=0x1405018c0 symbol=ToggleButton_GetClassName status=cleaned name=ToggleButton_GetClassName subsys=vgui_and_input
DEFINE_GET_CLASS_NAME(0x1405018c0, ToggleButton_GetClassName, "ToggleButton")
// @decomp va=0x140503930 symbol=TreeNodeText_GetClassName status=cleaned name=TreeNodeText_GetClassName subsys=vgui_and_input
DEFINE_GET_CLASS_NAME(0x140503930, TreeNodeText_GetClassName, "TreeNodeText")
// @decomp va=0x140504850 symbol=TreeNodeDropPanel_GetClassName status=cleaned name=TreeNodeDropPanel_GetClassName subsys=vgui_and_input
DEFINE_GET_CLASS_NAME(0x140504850, TreeNodeDropPanel_GetClassName, "TreeNodeDropPanel")
// @decomp va=0x1405049c0 symbol=TreeNode_GetClassName status=cleaned name=TreeNode_GetClassName subsys=vgui_and_input
DEFINE_GET_CLASS_NAME(0x1405049c0, TreeNode_GetClassName, "TreeNode")
// @decomp va=0x14050bf20 symbol=MenuSeparator_GetClassName status=cleaned name=MenuSeparator_GetClassName subsys=vgui_and_input
DEFINE_GET_CLASS_NAME(0x14050bf20, MenuSeparator_GetClassName, "MenuSeparator")

// ---------------------------------------------------------------------------
// GetDataMap vfuncs (28B each) + map lookup helpers (30B each)
// ---------------------------------------------------------------------------

// @decomp va=0x140489ec0 symbol=Panel_LookupDataMap status=cleaned name=Panel_LookupDataMap subsys=vgui_and_input
vgui::PanelMapData3* Panel_LookupDataMap(const char* name) {
    return FindAnimations_140489AF0(GetAnimations_140489E10(), name);
}

// @decomp va=0x1404d47e0 symbol=Panel_LookupMessageMap status=cleaned name=Panel_LookupDataMap subsys=vgui_and_input
vgui::PanelMap3* Panel_LookupMessageMap(const char* name) {
    return Panel_FindMsgMap3(Panel_GetMsgMapMgr3(), name);
}

// @decomp va=0x1404d4860 symbol=Panel_LookupKeyBindMap status=cleaned name=Panel_LookupDataMap subsys=vgui_and_input
vgui::PanelMap3* Panel_LookupKeyBindMap(const char* name) {
    return Panel_FindKbMap3(Panel_GetKbMapMgr3(), name);
}

// @decomp va=0x140482d60 symbol=AnalogBar_GetDataMap status=cleaned name=vgui::AnalogBar::vfunc_35 subsys=vgui_and_input
DEFINE_GET_DATAMAP(AnalogBar_GetDataMap, "AnalogBar")
// @decomp va=0x140482e70 symbol=ContinuousAnalogBar_GetDataMap status=cleaned name=vgui::ContinuousAnalogBar::vfunc_35 subsys=vgui_and_input
DEFINE_GET_DATAMAP(ContinuousAnalogBar_GetDataMap, "ContinuousAnalogBar")
// @decomp va=0x140483d30 symbol=AnimatingImagePanel_GetDataMap status=cleaned name=vgui::AnimatingImagePanel::vfunc_35 subsys=vgui_and_input
DEFINE_GET_DATAMAP(AnimatingImagePanel_GetDataMap, "AnimatingImagePanel")
// @decomp va=0x140484700 symbol=AnimationController_GetDataMap status=cleaned name=vgui::AnimationController::vfunc_35 subsys=vgui_and_input
DEFINE_GET_DATAMAP(AnimationController_GetDataMap, "AnimationController")
// @decomp va=0x1404900d0 symbol=BuildModeDialog_GetDataMap status=cleaned name=vgui::BuildModeDialog::vfunc_35 subsys=vgui_and_input
DEFINE_GET_DATAMAP(BuildModeDialog_GetDataMap, "BuildModeDialog")
// @decomp va=0x1404901f0 symbol=CSmallTextEntry_GetDataMap status=cleaned name=CSmallTextEntry::vfunc_35 subsys=vgui_and_input
DEFINE_GET_DATAMAP(CSmallTextEntry_GetDataMap, "CSmallTextEntry")
// @decomp va=0x1404911c0 symbol=CBuildModeNavCombo_GetDataMap status=cleaned name=CBuildModeNavCombo::vfunc_35 subsys=vgui_and_input
DEFINE_GET_DATAMAP(CBuildModeNavCombo_GetDataMap, "CBuildModeNavCombo")
// @decomp va=0x140496ef0 symbol=Button_GetDataMap status=cleaned name=Button_GetDataMap subsys=vgui_and_input
DEFINE_GET_DATAMAP(Button_GetDataMap, "Button")
// @decomp va=0x14049b010 symbol=ComboBox_GetDataMap status=cleaned name=vgui::ComboBox::vfunc_35 subsys=vgui_and_input
DEFINE_GET_DATAMAP(ComboBox_GetDataMap, "ComboBox")
// @decomp va=0x14049cab0 symbol=CControllerMap_GetDataMap status=cleaned name=CControllerMap::vfunc_35 subsys=vgui_and_input
DEFINE_GET_DATAMAP(CControllerMap_GetDataMap, "CControllerMap")
// @decomp va=0x14049dc80 symbol=CvarToggleCheckButton_GetDataMap status=cleaned name=CvarToggleCheckButton::vfunc_35 subsys=vgui_and_input
DEFINE_GET_DATAMAP(CvarToggleCheckButton_GetDataMap, "CvarToggleCheckButton")
// @decomp va=0x14049e2b0 symbol=Divider_GetDataMap status=cleaned name=vgui::Divider::vfunc_35 subsys=vgui_and_input
DEFINE_GET_DATAMAP(Divider_GetDataMap, "Divider")
// @decomp va=0x1404a22a0 symbol=Frame_GetDataMap status=cleaned name=vgui::Frame::vfunc_35 subsys=vgui_and_input
DEFINE_GET_DATAMAP(Frame_GetDataMap, "Frame")
// @decomp va=0x1404a35b0 symbol=FrameSystemButton_GetDataMap status=cleaned name=vgui::FrameSystemButton::vfunc_35 subsys=vgui_and_input
DEFINE_GET_DATAMAP(FrameSystemButton_GetDataMap, "FrameSystemButton")
// @decomp va=0x1404a8250 symbol=GraphPanel_GetDataMap status=cleaned name=vgui::GraphPanel::vfunc_35 subsys=vgui_and_input
DEFINE_GET_DATAMAP(GraphPanel_GetDataMap, "GraphPanel")
// @decomp va=0x1404a9020 symbol=ImagePanel_GetDataMap status=cleaned name=vgui::ImagePanel::vfunc_35 subsys=vgui_and_input
DEFINE_GET_DATAMAP(ImagePanel_GetDataMap, "ImagePanel")
// @decomp va=0x1404aa500 symbol=CInlineEditPanel_GetDataMap status=cleaned name=CInlineEditPanel::vfunc_35 subsys=vgui_and_input
DEFINE_GET_DATAMAP(CInlineEditPanel_GetDataMap, "CInlineEditPanel")
// @decomp va=0x1404aa910 symbol=Label_GetDataMap status=cleaned name=vgui::Label::vfunc_35 subsys=vgui_and_input
DEFINE_GET_DATAMAP(Label_GetDataMap, "Label")
// @decomp va=0x1404ae460 symbol=ListPanel_GetDataMap status=cleaned name=vgui::ListPanel::vfunc_35 subsys=vgui_and_input
DEFINE_GET_DATAMAP(ListPanel_GetDataMap, "ListPanel")
// @decomp va=0x1404b7700 symbol=ListViewPanel_GetDataMap status=cleaned name=vgui::ListViewPanel::vfunc_35 subsys=vgui_and_input
DEFINE_GET_DATAMAP(ListViewPanel_GetDataMap, "ListViewPanel")
// @decomp va=0x1404b7810 symbol=ListViewItem_GetDataMap status=cleaned name=vgui::ListViewItem::vfunc_35 subsys=vgui_and_input
DEFINE_GET_DATAMAP(ListViewItem_GetDataMap, "ListViewItem")
// @decomp va=0x1404bb510 symbol=MenuButton_GetDataMap status=cleaned name=vgui::MenuButton::vfunc_35 subsys=vgui_and_input
DEFINE_GET_DATAMAP(MenuButton_GetDataMap, "MenuButton")
// @decomp va=0x1404bdc30 symbol=GuiMessageBox_GetDataMap status=cleaned name=vgui::GuiMessageBox::vfunc_35 subsys=vgui_and_input
DEFINE_GET_DATAMAP(GuiMessageBox_GetDataMap, "GuiMessageBox")
// @decomp va=0x1404bef20 symbol=CDragDropHelperPanel_GetDataMap status=cleaned name=CDragDropHelperPanel::vfunc_35 subsys=vgui_and_input
DEFINE_GET_DATAMAP(CDragDropHelperPanel_GetDataMap, "CDragDropHelperPanel")
// @decomp va=0x1404d6360 symbol=PanelListPanel_GetDataMap status=cleaned name=vgui::PanelListPanel::vfunc_35 subsys=vgui_and_input
DEFINE_GET_DATAMAP(PanelListPanel_GetDataMap, "PanelListPanel")
// @decomp va=0x1404d7a00 symbol=ProgressBar_GetDataMap status=cleaned name=vgui::ProgressBar::vfunc_35 subsys=vgui_and_input
DEFINE_GET_DATAMAP(ProgressBar_GetDataMap, "ProgressBar")
// @decomp va=0x1404d7b10 symbol=ContinuousProgressBar_GetDataMap status=cleaned name=vgui::ContinuousProgressBar::vfunc_35 subsys=vgui_and_input
DEFINE_GET_DATAMAP(ContinuousProgressBar_GetDataMap, "ContinuousProgressBar")
// @decomp va=0x1404d85f0 symbol=QueryBox_GetDataMap status=cleaned name=vgui::QueryBox::vfunc_35 subsys=vgui_and_input
DEFINE_GET_DATAMAP(QueryBox_GetDataMap, "QueryBox")
// @decomp va=0x1404d8b30 symbol=RadioButton_GetDataMap status=cleaned name=vgui::RadioButton::vfunc_35 subsys=vgui_and_input
DEFINE_GET_DATAMAP(RadioButton_GetDataMap, "RadioButton")
// @decomp va=0x1404d9c80 symbol=RichTextCommon_GetDataMap status=cleaned name=vgui::RichTextCommon::vfunc_35 subsys=vgui_and_input
DEFINE_GET_DATAMAP(RichTextCommon_GetDataMap, "RichTextCommon")
// @decomp va=0x1404d9dc0 symbol=RichText_GetDataMap status=cleaned name=vgui::RichText::vfunc_35 subsys=vgui_and_input
DEFINE_GET_DATAMAP(RichText_GetDataMap, "RichText")
// @decomp va=0x1404d9ed0 symbol=RichTextThreadSafe_GetDataMap status=cleaned name=vgui::RichTextThreadSafe::vfunc_35 subsys=vgui_and_input
DEFINE_GET_DATAMAP(RichTextThreadSafe_GetDataMap, "RichTextThreadSafe")
// @decomp va=0x1404d9fe0 symbol=ClickPanel_GetDataMap status=cleaned name=vgui::ClickPanel::vfunc_35 subsys=vgui_and_input
DEFINE_GET_DATAMAP(ClickPanel_GetDataMap, "ClickPanel")
// @decomp va=0x1404e1d70 symbol=RotatingProgressBar_GetDataMap status=cleaned name=vgui::RotatingProgressBar::vfunc_35 subsys=vgui_and_input
DEFINE_GET_DATAMAP(RotatingProgressBar_GetDataMap, "RotatingProgressBar")
// @decomp va=0x1404e2810 symbol=ScalableImagePanel_GetDataMap status=cleaned name=vgui::ScalableImagePanel::vfunc_35 subsys=vgui_and_input
DEFINE_GET_DATAMAP(ScalableImagePanel_GetDataMap, "ScalableImagePanel")
// @decomp va=0x1404e60d0 symbol=SectionedListPanel_GetDataMap status=cleaned name=vgui::SectionedListPanel::vfunc_35 subsys=vgui_and_input
DEFINE_GET_DATAMAP(SectionedListPanel_GetDataMap, "SectionedListPanel")
// @decomp va=0x1404e6210 symbol=CSectionHeader_GetDataMap status=cleaned name=vgui::CSectionHeader::vfunc_35 subsys=vgui_and_input
DEFINE_GET_DATAMAP(CSectionHeader_GetDataMap, "CSectionHeader")
// @decomp va=0x1404e69b0 symbol=CItemButton_GetDataMap status=cleaned name=vgui::CItemButton::vfunc_35 subsys=vgui_and_input
DEFINE_GET_DATAMAP(CItemButton_GetDataMap, "CItemButton")
// @decomp va=0x140501830 symbol=ToggleButton_GetDataMap status=cleaned name=vgui::ToggleButton::vfunc_35 subsys=vgui_and_input
DEFINE_GET_DATAMAP(ToggleButton_GetDataMap, "ToggleButton")
// @decomp va=0x1405038a0 symbol=TreeNodeText_GetDataMap status=cleaned name=vgui::TreeNodeText::vfunc_35 subsys=vgui_and_input
DEFINE_GET_DATAMAP(TreeNodeText_GetDataMap, "TreeNodeText")
// @decomp va=0x1405047c0 symbol=TreeNodeDropPanel_GetDataMap status=cleaned name=vgui::TreeNodeDropPanel::vfunc_35 subsys=vgui_and_input
DEFINE_GET_DATAMAP(TreeNodeDropPanel_GetDataMap, "TreeNodeDropPanel")
// @decomp va=0x140504930 symbol=TreeNode_GetDataMap status=cleaned name=vgui::TreeNode::vfunc_35 subsys=vgui_and_input
DEFINE_GET_DATAMAP(TreeNode_GetDataMap, "TreeNode")
// @decomp va=0x14050a6d0 symbol=CTreeViewListControl_GetDataMap status=cleaned name=vgui::CTreeViewListControl::vfunc_35 subsys=vgui_and_input
DEFINE_GET_DATAMAP(CTreeViewListControl_GetDataMap, "CTreeViewListControl")
// @decomp va=0x14050b6f0 symbol=URLLabel_GetDataMap status=cleaned name=vgui::URLLabel::vfunc_35 subsys=vgui_and_input
DEFINE_GET_DATAMAP(URLLabel_GetDataMap, "URLLabel")
// @decomp va=0x14050be90 symbol=MenuSeparator_GetDataMap status=cleaned name=vgui::MenuSeparator::vfunc_35 subsys=vgui_and_input
DEFINE_GET_DATAMAP(MenuSeparator_GetDataMap, "MenuSeparator")

// ---------------------------------------------------------------------------
// Panel / control constructors (260B..528B)
// ---------------------------------------------------------------------------

// @decomp va=0x1404df850 symbol=RichText_Ctor status=cleaned name=RichText_Ctor subsys=vgui_and_input
vgui::PanelBase3* RichText_Ctor(vgui::PanelBase3* self, void* parent, const char* name) {
    RichTextCommon_Ctor3(self, parent, name);
    *(void**)self = &g_Vtbl_RichText3;
    INIT_VGUI_MAPS("RichText", "RichTextCommon", RichText_GetClassName);
    return self;
}

// @decomp va=0x1404aa5a0 symbol=CInlineEditPanel_Ctor status=cleaned name=CInlineEditPanel_Ctor subsys=vgui_and_input
vgui::PanelBase3* CInlineEditPanel_Ctor(vgui::PanelBase3* self) {
    Panel_Ctor3(self, nullptr, "InlineEditPanel");
    *(void**)self = &g_Vtbl_InlineEditPanel3;
    INIT_VGUI_MAPS("CInlineEditPanel", "vgui::Panel", CInlineEditPanel_GetClassName);
    return self;
}

// @decomp va=0x140501920 symbol=ToggleButton_Ctor status=cleaned name=ToggleButton_Ctor subsys=vgui_and_input
vgui::ToggleButton3* ToggleButton_Ctor(vgui::ToggleButton3* self, void* parent, const char* name, const char* text) {
    Button_Ctor3(self, parent, name, text, nullptr, nullptr);
    *(void**)self = &g_Vtbl_ToggleButton3;
    INIT_VGUI_MAPS("ToggleButton", "Button", ToggleButton_GetClassName);
    self->m_nCheckBoxFlags = 0;
    self->m_nToggleState = 1;
    return self;
}

// @decomp va=0x1404dfc70 symbol=RichTextThreadSafe_Ctor status=cleaned name=RichTextThreadSafe_Ctor subsys=vgui_and_input
vgui::RichTextThreadSafe3* RichTextThreadSafe_Ctor(vgui::RichTextThreadSafe3* self) {
    RichTextCommon_Ctor3(self, nullptr, nullptr);
    *(void**)self = &g_Vtbl_RichTextThreadSafe3;
    INIT_VGUI_MAPS("RichTextThreadSafe", "RichTextCommon", RichTextThreadSafe_GetClassName);
    InitializeCriticalSectionAndSpinCount(self->m_cs, 4000);
    EnterCriticalSection(self->m_cs);
    LeaveCriticalSection(self->m_cs);
    return self;
}

// @decomp va=0x140491260 symbol=CBuildModeNavCombo_Ctor status=cleaned name=CBuildModeNavCombo_Ctor subsys=vgui_and_input
vgui::NavCombo3* CBuildModeNavCombo_Ctor(vgui::NavCombo3* self, void* parent, void* a, void* b, void* c, bool flag, void* target) {
    ComboBox_Ctor3(self, parent, nullptr, 15, false);
    *(void**)self = &g_Vtbl_NavCombo3;
    INIT_VGUI_MAPS("CBuildModeNavCombo", "ComboBox", CBuildModeNavCombo_GetClassName);
    self->m_b793 = flag;
    self->m_hTarget798 = -1;
    VPanelHandle_Set3(&self->m_hTarget798, target);
    return self;
}

// ---------------------------------------------------------------------------
// Clean zero-blocker VGUI control methods
// ---------------------------------------------------------------------------

// @decomp va=0x1404c6fd0 symbol=Panel_PostTwoArgMsgInt1 status=cleaned name=Panel_PostTwoArgMsgInt1 subsys=vgui_and_input
void Panel_PostTwoArgMsgInt1(void* self, int a1, int a2) {
    void* kv = ((vgui::IKeyValuesAllocFree3*)&g_KVHolderCtrl3)->AllocKeyValuesMemory(0x50);
    if (kv) {
        kv = KV_InitTwoInt3(kv, "OnCursorMoved", "x", a1, "y", a2);
    }
    Panel_PostActionSignal3(self, kv);
}

// @decomp va=0x1404c7050 symbol=Panel_PostTwoArgMsgInt2 status=cleaned name=Panel_PostTwoArgMsgInt2 subsys=vgui_and_input
void Panel_PostTwoArgMsgInt2(void* self, int a1, int a2) {
    void* kv = ((vgui::IKeyValuesAllocFree3*)&g_KVHolderCtrl3)->AllocKeyValuesMemory(0x50);
    if (kv) {
        kv = KV_InitTwoInt3(kv, "JoystickMoved", "axis", a1, "value", a2);
    }
    Panel_PostActionSignal3(self, kv);
}

// @decomp va=0x140498ef0 symbol=Button_SetCommand status=cleaned name=Button_SetCommand subsys=vgui_and_input
void Button_SetCommand(vgui::Button3* self, void* kv) {
    void* old = self->m_pActionMsg;
    if (old) {
        KV_DtorCtrl3(old);
        ((vgui::IKeyValuesAllocFree3*)&g_KVHolderCtrl3)->FreeKeyValuesMemory(old);
    }
    self->m_pActionMsg = kv;
}

// @decomp va=0x1404beb30 symbol=GuiMessageBox_SetCommand status=cleaned name=vgui::GuiMessageBox::vfunc_309 subsys=vgui_and_input
void GuiMessageBox_SetCommand(vgui::GuiMsgBoxCmd3* self, void* kv) {
    void* old = self->m_pCmd3d8;
    if (old) {
        KV_DtorCtrl3(old);
        ((vgui::IKeyValuesAllocFree3*)&g_KVHolderCtrl3)->FreeKeyValuesMemory(old);
    }
    self->m_pCmd3d8 = kv;
}

// @decomp va=0x14050abd0 symbol=CTreeViewListControl_SetColumnInfo status=cleaned name=vgui::CTreeViewListControl::vfunc_244 subsys=vgui_and_input
void CTreeViewListControl_SetColumnInfo(vgui::ITreeListCtrl3* self, int col, const char* name, int width, int flags) {
    if (col < 0 || col >= self->m_nColCount2a0) {
        return;
    }
    vgui::TreeColEntry3* c = &self->m_pCols288[col];
    CUtlSymbol_AssignCtrl3(&c->m_NameSym, name);
    c->m_nFlags10 = flags;
    c->m_nWidth04 = width;
    self->InvalidateLayout(false, false);
}

// @decomp va=0x140480cd0 symbol=DLList_InsertAfter status=cleaned name=DLList_InsertAfter subsys=vgui_and_input
void DLList_InsertAfter(vgui::DLList3* self, vgui::DLNode3* after, vgui::DLNode3* node) {
    DLList_UnlinkCtrl3(self, node);
    node->m_pPrev = after;
    vgui::DLNode3* next;
    if (!after) {
        next = self->m_pHead;
        node->m_pNext = next;
        self->m_pHead = node;
    } else {
        next = after->m_pNext;
        node->m_pNext = next;
        after->m_pNext = node;
    }
    if (!next) {
        self->m_pTail = node;
    } else {
        next->m_pPrev = node;
    }
    self->m_nCount++;
}

// @decomp va=0x140481160 symbol=RBTree_Leftmost status=cleaned name=RBTree_Leftmost subsys=vgui_and_input
u16 RBTree_Leftmost(vgui::RBTreeObj3* self) {
    u16 cur = self->m_wRoot20;
    while (*RBTree_GetNodeCtrl3(self, cur) != 0xffff) {
        cur = *RBTree_GetNodeCtrl3(self, cur);
    }
    return cur;
}

// ---------------------------------------------------------------------------
// Additional clean VGUI control & property methods (35B..76B)
// ---------------------------------------------------------------------------

// @decomp va=0x1404a05b0 symbol=EditablePanel_SetDialogVariableWStr status=cleaned name=EditablePanel_SetDialogVariableWStr subsys=vgui_and_input
void EditablePanel_SetDialogVariableWStr(void* self, const char* varName, const u16* val) {
    KV_SetWStringCtrl3(EditablePanel_GetDialogVars3(self), varName, val);
    EditablePanel_OnDialogVarsChanged3(self);
}

// @decomp va=0x1404e19a0 symbol=UtlVec16_AddToTail status=cleaned name=UtlVec16_AddToTail subsys=vgui_and_input
int UtlVec16_AddToTail(vgui::UtlVec16Add3* self, const u16* pVal) {
    int idx = self->m_nCount18;
    UtlVec16_GrowCtrl3(self, 1);
    self->m_pElems[idx] = *pVal;
    return idx;
}

// @decomp va=0x1404c60f0 symbol=Panel_SetBuildModeId status=cleaned name=Panel_SetBuildModeId subsys=vgui_and_input
void Panel_SetBuildModeId(vgui::IPanelName3* self, int id) {
    if (self->GetNameC0()) {
        Panel_RegisterBuildIdCtrl3(id, self);
    }
    self->m_nField60 = id;
}

// @decomp va=0x14049a1d0 symbol=CheckButton_GetContentSize status=cleaned name=CheckButton_GetContentSize subsys=vgui_and_input
void CheckButton_GetContentSize(vgui::ICheckBtnSize3* self, int& w, int& h) {
    self->GetContentSize(w, h);
    w += 8;
    h += 8;
}

// @decomp va=0x1404ea380 symbol=SectionedListPanel_SetSectionMinimumHeight status=cleaned name=vgui::SectionedListPanel::vfunc_243 subsys=vgui_and_input
void SectionedListPanel_SetSectionMinimumHeight(vgui::SecListV243_3* self, int sec, int minH) {
    if (sec < 0 || sec >= self->m_nSecCount2b0) {
        return;
    }
    *(int*)(self->m_pSecs298[sec].m_pHdr08 + 0x320) = minH;
}

// @decomp va=0x14049c6d0 symbol=NavCombo_OnKillFocus status=cleaned name=CBuildModeNavCombo::vfunc_103 subsys=vgui_and_input
void NavCombo_OnKillFocus(vgui::IComboPopup3* self) {
    TextEntry_OnKillFocusCombo3(self);
    self->ShowMenu();
    TextEntry_SelectNoneCombo3(self, false);
}

// ---------------------------------------------------------------------------
// Crisp small getters, setters, flag toggles, and bounds helpers (8B..38B)
// ---------------------------------------------------------------------------

// @decomp va=0x140484640 symbol=AnimatingImagePanel_StartAnimation status=cleaned name=vgui::AnimatingImagePanel::vfunc_241 subsys=vgui_and_input
void AnimatingImagePanel_StartAnimation(vgui::AnimatingImagePanel3* self) { self->m_bAnimRunning = true; }

// @decomp va=0x140484650 symbol=AnimatingImagePanel_StopAnimation status=cleaned name=vgui::AnimatingImagePanel::vfunc_242 subsys=vgui_and_input
void AnimatingImagePanel_StopAnimation(vgui::AnimatingImagePanel3* self) { self->m_bAnimRunning = false; }

// @decomp va=0x14048bee0 symbol=BuildGroup_GetResourceName status=cleaned name=vgui::BuildGroup::vfunc_14 subsys=vgui_and_input
u8* BuildGroup_GetResourceName(vgui::BuildGroup3* self) { return self->m_szResourceName; }

// @decomp va=0x14048bef0 symbol=BuildGroup_IsEnabled status=cleaned name=vgui::BuildGroup::vfunc_17 subsys=vgui_and_input
bool BuildGroup_IsEnabled(vgui::BuildGroup3* self) { return self->m_bEnabled; }

// @decomp va=0x14048fe20 symbol=BuildGroup_SetField90 status=cleaned name=vgui::BuildGroup::vfunc_9 subsys=vgui_and_input
void BuildGroup_SetField90(vgui::BuildGroup3* self, void* p) { self->m_pField90 = p; }

// @decomp va=0x14048fe30 symbol=BuildGroup_GetField90 status=cleaned name=BuildGroup_GetField90 subsys=vgui_and_input
void* BuildGroup_GetField90(vgui::BuildGroup3* self) { return self->m_pField90; }

// @decomp va=0x140490170 symbol=NavCombo_GetField770 status=cleaned name=CBuildModeNavCombo::vfunc_346 subsys=vgui_and_input
void* NavCombo_GetField770(vgui::NavCombo3* self) { return self->m_pField770; }

// @decomp va=0x140498f60 symbol=Button_GetCommand status=cleaned name=Button_GetCommand subsys=vgui_and_input
void* Button_GetCommand(vgui::Button3* self) { return self->m_pActionMsg; }

// @decomp va=0x1404ab610 symbol=Label_SetMnemonic status=cleaned name=Label_SetMnemonic subsys=vgui_and_input
void Label_SetMnemonic(vgui::Label3* self, u16 w) { self->m_wMnemonic = w; }

// @decomp va=0x1404ab620 symbol=Label_GetMnemonic status=cleaned name=Label_GetMnemonic subsys=vgui_and_input
u16 Label_GetMnemonic(vgui::Label3* self) { return self->m_wMnemonic; }

// @decomp va=0x1404ac480 symbol=Label_GetTextImage status=cleaned name=Label_GetTextImage subsys=vgui_and_input
u8* Label_GetTextImage(vgui::Label3* self) { return self->m_pTextImage; }

// @decomp va=0x1404b3f30 symbol=ListPanel_OnCursorEntered status=cleaned name=vgui::ListPanel::vfunc_108 subsys=vgui_and_input
void ListPanel_OnCursorEntered(vgui::ListPanel3* self) { self->m_bMouseDown = true; }

// @decomp va=0x1404c37a0 symbol=Panel_GetStaticDataC37A0 status=cleaned name=Panel_GetStaticDataC37A0 subsys=vgui_and_input
u8* Panel_GetStaticDataC37A0() { return g_StaticPanelDataC37A0; }

// @decomp va=0x1404c8640 symbol=Panel_GetFlag102 status=cleaned name=Panel_GetFlag102 subsys=vgui_and_input
bool Panel_GetFlag102(vgui::PanelBase3* self) { return self->m_bFlag102; }

// @decomp va=0x1404cc580 symbol=Panel_GetDescriptionBase status=cleaned name=Panel_GetDescriptionBase subsys=vgui_and_input
u8* Panel_GetDescriptionBase() { return g_StaticPanelDescCC580; }

// @decomp va=0x1404cc690 symbol=Panel_GetStaticObjCC690 status=cleaned name=Panel_GetStaticObjCC690 subsys=vgui_and_input
u8* Panel_GetStaticObjCC690() { return g_StaticPanelObjCC690; }

// @decomp va=0x1404d02f0 symbol=Panel_IsDragEnabled status=cleaned name=Panel_IsDragEnabled subsys=vgui_and_input
u8 Panel_IsDragEnabled(vgui::PanelBase3* self) { return self->m_pDragDrop[0]; }

// @decomp va=0x1404d0300 symbol=Panel_SetDropEnabled status=cleaned name=Panel_SetDropEnabled subsys=vgui_and_input
void Panel_SetDropEnabled(vgui::PanelBase3* self, bool b) { self->m_pDragDrop[1] = b; }

// @decomp va=0x1404d0310 symbol=Panel_SetDragFlag78 status=cleaned name=Panel_SetDragFlag78 subsys=vgui_and_input
void Panel_SetDragFlag78(vgui::PanelBase3* self, bool b) { self->m_pDragDrop[0x78] = b; }

// @decomp va=0x1404d0330 symbol=Panel_GetDragStartTolerance status=cleaned name=Panel_GetDragStartTolerance subsys=vgui_and_input
int Panel_GetDragStartTolerance(vgui::PanelBase3* self) { return *(int*)(self->m_pDragDrop + 4); }

// @decomp va=0x1404d0340 symbol=Panel_SetDragStartTolerance status=cleaned name=Panel_SetDragStartTolerance subsys=vgui_and_input
void Panel_SetDragStartTolerance(vgui::PanelBase3* self, int v) { *(int*)(self->m_pDragDrop + 4) = v; }

// @decomp va=0x1404ddb20 symbol=RichTextCommon_OnCursorEntered status=cleaned name=vgui::RichTextCommon::vfunc_108 subsys=vgui_and_input
void RichTextCommon_OnCursorEntered(vgui::RichTextCommon3* self) { self->m_b301 = false; }

// @decomp va=0x1404dde60 symbol=RichTextCommon_OnMouseCaptureLost status=cleaned name=vgui::RichTextCommon::vfunc_102 subsys=vgui_and_input
void RichTextCommon_OnMouseCaptureLost(vgui::RichTextCommon3* self) { self->m_b300 = false; }

// @decomp va=0x1404dee50 symbol=RichTextCommon_SetRuiFont0 status=cleaned name=vgui::RichTextCommon::vfunc_245 subsys=vgui_and_input
void RichTextCommon_SetRuiFont0(vgui::RichTextCommon3* self, u16 f) { self->m_wRuiFont0 = f; }

// @decomp va=0x1404dee60 symbol=RichTextCommon_SetRuiFont1 status=cleaned name=RichTextCommon_SetRuiFont1 subsys=vgui_and_input
void RichTextCommon_SetRuiFont1(vgui::RichTextCommon3* self, u16 f) { self->m_wRuiFont1 = f; }

// @decomp va=0x1404df830 symbol=RichTextCommon_GetFlag28c status=cleaned name=vgui::RichTextCommon::vfunc_277 subsys=vgui_and_input
bool RichTextCommon_GetFlag28c(vgui::RichTextCommon3* self) { return self->m_b28c; }

// @decomp va=0x1404e49b0 symbol=ScrollBar_GetSlider status=cleaned name=vgui::ScrollBar::vfunc_250 subsys=vgui_and_input
void* ScrollBar_GetSlider(vgui::ScrollBar3* self) { return self->m_pSlider; }

// @decomp va=0x1404e5420 symbol=ScrollBarSlider_IsVertical status=cleaned name=vgui::ScrollBarSlider::vfunc_241 subsys=vgui_and_input
bool ScrollBarSlider_IsVertical(vgui::ScrollBarSlider3* self) { return self->m_bVertical; }

// @decomp va=0x1404e5fb0 symbol=ScrollBarSlider_OnCursorEntered status=cleaned name=vgui::ScrollBarSlider::vfunc_108 subsys=vgui_and_input
void ScrollBarSlider_OnCursorEntered(vgui::ScrollBarSlider3* self) { self->m_bMouseOver = true; }

// @decomp va=0x1404e5fc0 symbol=ScrollBarSlider_OnCursorExited status=cleaned name=vgui::ScrollBarSlider::vfunc_109 subsys=vgui_and_input
void ScrollBarSlider_OnCursorExited(vgui::ScrollBarSlider3* self) { self->m_bMouseOver = false; }

// @decomp va=0x1404eb480 symbol=SectionedListPanel_SetField290 status=cleaned name=vgui::SectionedListPanel::vfunc_267 subsys=vgui_and_input
void SectionedListPanel_SetField290(vgui::SectionedListPanel3* self, void* p) { self->m_pField290 = p; }

// @decomp va=0x1404ed250 symbol=Slider_ClearFlagBit3 status=cleaned name=vgui::Slider::vfunc_252 subsys=vgui_and_input
void Slider_ClearFlagBit3(vgui::Slider3* self) { self->m_nSliderFlags &= ~8u; }

// @decomp va=0x1404bed80 symbol=GuiMessageBox_SetOkButtonVisible status=cleaned name=vgui::GuiMessageBox::vfunc_314 subsys=vgui_and_input
void GuiMessageBox_SetOkButtonVisible(vgui::GuiMessageBox3* self, bool b) {
    self->m_pOkButton->SetVisible(b);
    self->m_nMsgBoxFlags |= 1;
}

// @decomp va=0x14049c540 symbol=NavCombo_OnCursorEntered status=cleaned name=CBuildModeNavCombo::vfunc_108 subsys=vgui_and_input
void NavCombo_OnCursorEntered(vgui::NavCombo3* self) {
    self->m_pSubPanel778->OnCursorEntered();
    TextEntry_OnCursorEntered3(self);
}

// @decomp va=0x140504520 symbol=TreeNodeText_OnKillFocus status=cleaned name=vgui::TreeNodeText::vfunc_104 subsys=vgui_and_input
void TreeNodeText_OnKillFocus(vgui::TreeNodeText3* self) {
    TextEntry_OnKillFocus3(self);
    TreeNodeText_FinishEdit3(self, false);
    self->m_b791 = true;
}

// @decomp va=0x1404a3370 symbol=FrameButton_GetBorder status=cleaned name=vgui::FrameButton::vfunc_319 subsys=vgui_and_input
void* FrameButton_GetBorder(vgui::FrameButton3* self, bool depressed) {
    if (self->m_bUseAltBorder) {
        return self->m_pBorder2;
    }
    return depressed ? self->m_pBorder1 : self->m_pBorder0;
}

// @decomp va=0x140498e30 symbol=Button_SetMouseClickEnabled status=cleaned name=Button_SetMouseClickEnabled subsys=vgui_and_input
void Button_SetMouseClickEnabled(vgui::Button3* self, int code, bool state) {
    if (state) {
        self->m_nMouseClickMask |= (1u << (code - 0x6c));
    } else {
        self->m_nMouseClickMask &= ~(1u << (code - 0x6c));
    }
}

// @decomp va=0x140498e60 symbol=Button_IsMouseClickEnabled status=cleaned name=Button_IsMouseClickEnabled subsys=vgui_and_input
bool Button_IsMouseClickEnabled(vgui::Button3* self, int code) {
    return (self->m_nMouseClickMask & (1u << (code - 0x6c))) != 0;
}

// @decomp va=0x1404aca80 symbol=Label_SetImageBounds status=cleaned name=Label_SetImageBounds subsys=vgui_and_input
void Label_SetImageBounds(vgui::Label3* self, int index, s16 x, s16 y) {
    self->m_pImages[index].m_nXPos = x;
    self->m_pImages[index].m_nYPos = y;
}

// @decomp va=0x1404acab0 symbol=Label_SetImageVisible status=cleaned name=Label_SetImageVisible subsys=vgui_and_input
void Label_SetImageVisible(vgui::Label3* self, int index, bool vis) {
    self->m_pImages[index].m_bVisible = vis;
}

// @decomp va=0x1404ac930 symbol=Label_GetImageAtIndex status=cleaned name=Label_GetImageAtIndex subsys=vgui_and_input
void* Label_GetImageAtIndex(vgui::Label3* self, int index) {
    if (index < 0 || index >= self->m_nImageCount) {
        return nullptr;
    }
    return self->m_pImages[index].m_pImage;
}

// @decomp va=0x1404ac850 symbol=Label_ClearImages status=cleaned name=Label_ClearImages subsys=vgui_and_input
void Label_ClearImages(vgui::Label3* self) {
    self->m_nImageCount = 0;
    self->m_nTextImageIdx = -1;
}

// @decomp va=0x1404ac350 symbol=Label_SetRuiFontSize status=cleaned name=Label_SetRuiFontSize subsys=vgui_and_input
void Label_SetRuiFontSize(vgui::Label3* self, int sz) {
    self->m_nRuiFontSize304 = sz;
    *(int*)(self->m_pTextImage + 0x330) = sz;
}

// @decomp va=0x1404ac330 symbol=Label_SetRuiFont status=cleaned name=Label_SetRuiFont subsys=vgui_and_input
void Label_SetRuiFont(vgui::Label3* self, u16 font) {
    self->m_wRuiFont300 = font;
    TextImage_SetRuiFont3(self->m_pTextImage, font);
}

// @decomp va=0x1404ab9c0 symbol=Label_GetContentOffset status=cleaned name=Label_GetContentOffset subsys=vgui_and_input
void Label_GetContentOffset(vgui::Label3* self, int* x, int* y) {
    *x = self->m_nContentOffsetX;
    *y = self->m_nContentOffsetY;
}

// @decomp va=0x1404acad0 symbol=Label_SetAssociatedControl status=cleaned name=Label_SetAssociatedControl subsys=vgui_and_input
void Label_SetAssociatedControl(vgui::Label3* self, void* ctrl) {
    if (ctrl != self) {
        VPanelHandle_Set3(&self->m_hAssociate, ctrl);
    } else {
        self->m_hAssociate = -1;
    }
}

// @decomp va=0x1404c5a60 symbol=Panel_SetFlagBit13 status=cleaned name=Panel_SetFlagBit13 subsys=vgui_and_input
void Panel_SetFlagBit13(vgui::PanelBase3* self, bool b) {
    if (b) self->m_nFlags98 |= (1u << 13); else self->m_nFlags98 &= ~(1u << 13);
}

// @decomp va=0x1404c6200 symbol=Panel_SetFlagBit10 status=cleaned name=Panel_SetFlagBit10 subsys=vgui_and_input
void Panel_SetFlagBit10(vgui::PanelBase3* self, bool b) {
    if (b) self->m_nFlags98 |= (1u << 10); else self->m_nFlags98 &= ~(1u << 10);
}

// @decomp va=0x1404c5060 symbol=Panel_SetFlagBit6 status=cleaned name=Panel_SetFlagBit6 subsys=vgui_and_input
void Panel_SetFlagBit6(vgui::PanelBase3* self, bool b) {
    if (b) self->m_nFlags98 |= 0x40u; else self->m_nFlags98 &= ~0x40u;
}

// @decomp va=0x1404c8af0 symbol=Panel_SetFlagBit2 status=cleaned name=Panel_SetFlagBit2 subsys=vgui_and_input
void Panel_SetFlagBit2(vgui::PanelBase3* self, bool b) {
    if (b) self->m_nFlags98 |= 4u; else self->m_nFlags98 &= ~4u;
}

// @decomp va=0x1404c8b10 symbol=Panel_SetFlagBit3 status=cleaned name=Panel_SetFlagBit3 subsys=vgui_and_input
void Panel_SetFlagBit3(vgui::PanelBase3* self, bool b) {
    if (b) self->m_nFlags98 |= 8u; else self->m_nFlags98 &= ~8u;
}

// @decomp va=0x1404c8b40 symbol=Panel_SetFlagBit4 status=cleaned name=Panel_SetFlagBit4 subsys=vgui_and_input
void Panel_SetFlagBit4(vgui::PanelBase3* self, bool b) {
    if (b) self->m_nFlags98 |= 0x10u; else self->m_nFlags98 &= ~0x10u;
}

// @decomp va=0x1404c8b60 symbol=Panel_SetFlagBit5 status=cleaned name=Panel_SetFlagBit5 subsys=vgui_and_input
void Panel_SetFlagBit5(vgui::PanelBase3* self, bool b) {
    if (b) self->m_nFlags98 |= 0x20u; else self->m_nFlags98 &= ~0x20u;
}

// @decomp va=0x1404c6140 symbol=Panel_HasValidAlpha3c0 status=cleaned name=Panel_HasValidAlpha3c0 subsys=vgui_and_input
bool Panel_HasValidAlpha3c0(vgui::PanelBase3* self) {
    return self->GetAlpha3c0() != -1;
}

// @decomp va=0x1404c93a0 symbol=Panel_IsCursorNone status=cleaned name=Panel_IsCursorNone subsys=vgui_and_input
bool Panel_IsCursorNone(vgui::PanelBase3* self) {
    return self->GetCursor() == 0;
}

// @decomp va=0x1404d8aa0 symbol=QueryBox_OnKeyCodeTyped status=cleaned name=vgui::QueryBox::vfunc_129 subsys=vgui_and_input
void QueryBox_OnKeyCodeTyped(vgui::PanelBase3* self, int code) {
    if (code == 0x46) {
        QueryBox_OnCommand3(self, "Cancel");
    } else {
        Frame_OnKeyCodeTyped3(self, code);
    }
}

// @decomp va=0x1404a5880 symbol=Frame_GetCornerSize status=cleaned name=Frame_GetCornerSize subsys=vgui_and_input
int Frame_GetCornerSize(vgui::Frame3* self) { return (self->m_nFrameFlags1 & 8) ? 3 : 5; }

// @decomp va=0x1404a58a0 symbol=Frame_GetBottomRightSize status=cleaned name=Frame_GetBottomRightSize subsys=vgui_and_input
int Frame_GetBottomRightSize(vgui::Frame3* self) { return (self->m_nFrameFlags1 & 8) ? 6 : 8; }

// @decomp va=0x1404a58c0 symbol=Frame_GetCaptionHeight status=cleaned name=Frame_GetCaptionHeight subsys=vgui_and_input
int Frame_GetCaptionHeight(vgui::Frame3* self) { return (self->m_nFrameFlags1 & 8) ? 12 : 18; }

// @decomp va=0x1404a58e0 symbol=Frame_GetTitleBarHeight status=cleaned name=Frame_GetTitleBarHeight subsys=vgui_and_input
int Frame_GetTitleBarHeight(vgui::Frame3* self) { return (self->m_nFrameFlags1 & 8) ? 12 : 23; }

// @decomp va=0x1404a6060 symbol=Frame_SetSizeable status=cleaned name=Frame_SetSizeable subsys=vgui_and_input
void Frame_SetSizeable(vgui::Frame3* self, bool b) {
    self->m_nFrameFlags0 = (self->m_nFrameFlags0 & ~1u) | (u8)b;
    Frame_UpdateGrip3(self);
}

// @decomp va=0x1404a6080 symbol=Frame_SetSmallCaption status=cleaned name=Frame_SetSmallCaption subsys=vgui_and_input
void Frame_SetSmallCaption(vgui::Frame3* self, bool b) {
    self->m_nFrameFlags1 = (self->m_nFrameFlags1 & ~4u) | ((u8)b << 2);
}

// @decomp va=0x1404b5540 symbol=ListPanel_SetFlagBit3 status=cleaned name=vgui::ListPanel::vfunc_292 subsys=vgui_and_input
void ListPanel_SetFlagBit3(vgui::ListPanel3* self, bool b) {
    self->m_nListFlags = (self->m_nListFlags & ~8u) | ((u8)b << 3);
}

// @decomp va=0x1404b5fb0 symbol=ListPanel_SetFlagBit5 status=cleaned name=vgui::ListPanel::vfunc_256 subsys=vgui_and_input
void ListPanel_SetFlagBit5(vgui::ListPanel3* self, bool b) {
    self->m_nListFlags = (self->m_nListFlags & ~0x20u) | ((u8)b << 5);
}

// @decomp va=0x1404cde50 symbol=Panel_SetBitFlags108Bit2 status=cleaned name=Panel_SetBitFlags108Bit2 subsys=vgui_and_input
void Panel_SetBitFlags108Bit2(vgui::PanelBase3* self, bool b) {
    self->m_nBitFlags108 = (self->m_nBitFlags108 & ~4u) | ((u8)b << 2);
}

// @decomp va=0x1404b0550 symbol=ListPanel_SetColumnTextAlignment status=cleaned name=vgui::ListPanel::vfunc_248 subsys=vgui_and_input
void ListPanel_SetColumnTextAlignment(vgui::ListPanel3* self, int col, int align) {
    self->m_pCols[self->m_pColOrder[col]].m_nTextAlign = align;
}

// @decomp va=0x1404b4bb0 symbol=ListPanel_SetSortColumns status=cleaned name=vgui::ListPanel::vfunc_310 subsys=vgui_and_input
void ListPanel_SetSortColumns(vgui::ListPanel3* self, int col0, int col1, bool asc) {
    self->m_nListFlags = (self->m_nListFlags & ~2u) | ((u8)asc << 1);
    self->m_nSortCol0 = col0;
    self->m_nSortCol1 = col1;
}

// @decomp va=0x1404b3f40 symbol=ListPanel_OnCursorExited status=cleaned name=vgui::ListPanel::vfunc_109 subsys=vgui_and_input
void ListPanel_OnCursorExited(vgui::ListPanel3* self) {
    self->m_bMouseDown = false;
    self->m_nLastHover = -1;
}

// @decomp va=0x1404b1110 symbol=ListPanel_GetItemIDFromRow status=cleaned name=vgui::ListPanel::vfunc_262 subsys=vgui_and_input
int ListPanel_GetItemIDFromRow(vgui::ListPanel3* self, int row) {
    if (row < 0 || row >= self->m_nSortedCount) return -1;
    return self->m_pSortedItems[row];
}

// @decomp va=0x1404b1140 symbol=ListPanel_GetItemTag status=cleaned name=vgui::ListPanel::vfunc_275 subsys=vgui_and_input
int ListPanel_GetItemTag(vgui::ListPanel3* self, int id) {
    return self->m_pItems2f8[id].m_nTag0c;
}

// @decomp va=0x1404b1a30 symbol=ListPanel_GetSelectedItem status=cleaned name=vgui::ListPanel::vfunc_285 subsys=vgui_and_input
int ListPanel_GetSelectedItem(vgui::ListPanel3* self, int idx) {
    if (idx < 0 || idx >= self->m_nSelectedCount) return -1;
    return self->m_pSelectedItems[idx];
}

// @decomp va=0x1404b8870 symbol=ListViewPanel_GetItemIDFromPos status=cleaned name=vgui::ListViewPanel::vfunc_245 subsys=vgui_and_input
int ListViewPanel_GetItemIDFromPos(vgui::ListViewPanel3* self, int pos) {
    if (pos < 0 || pos >= self->m_nSortedCount) return -1;
    return self->m_pSorted[pos];
}

// @decomp va=0x1404b9050 symbol=ListViewPanel_GetSelectedItem status=cleaned name=vgui::ListViewPanel::vfunc_254 subsys=vgui_and_input
int ListViewPanel_GetSelectedItem(vgui::ListViewPanel3* self, int idx) {
    if (idx < 0 || idx >= self->m_nSelectedCount) return -1;
    return self->m_pSelected[idx];
}

// @decomp va=0x1404b78b0 symbol=ListViewItem_OnMousePressed status=cleaned name=vgui::ListViewItem::vfunc_110 subsys=vgui_and_input
void ListViewItem_OnMousePressed(vgui::ListViewItem3* self, int code) {
    ListViewPanel_OnItemMousePressed3(self->m_pParentList, self, code);
}

// @decomp va=0x1404ea3b0 symbol=SectionedListPanel_SetSectionAlwaysVisible status=cleaned name=vgui::SectionedListPanel::vfunc_244 subsys=vgui_and_input
void SectionedListPanel_SetSectionAlwaysVisible(vgui::SectionedListPanel3* self, int idx, bool vis) {
    if (idx < 0 || idx >= self->m_nSectionCount) return;
    self->m_pSections[idx].m_bAlwaysVisible = vis;
}

// @decomp va=0x14050ac40 symbol=TreeViewListCtrl_GetColumnWidth status=cleaned name=vgui::CTreeViewListControl::vfunc_246 subsys=vgui_and_input
int TreeViewListCtrl_GetColumnWidth(vgui::TreeViewListCtrl3* self, int col) {
    if (col < 0 || col >= self->m_nColumnCount) return -1;
    return self->m_pColumns[col];
}

// @decomp va=0x140507e30 symbol=VGuiTree_GetRootItemIndex status=cleaned name=CVGuiTree::vfunc_240 subsys=vgui_and_input
int VGuiTree_GetRootItemIndex(vgui::VGuiTree3* self) {
    return self->m_pRootNode ? self->m_pRootNode->m_nItemIndex : -1;
}

// @decomp va=0x14050a450 symbol=VGuiTree_GetItemTag status=cleaned name=CVGuiTree::vfunc_293 subsys=vgui_and_input
int VGuiTree_GetItemTag(vgui::VGuiTree3* self, int itemIndex) {
    return self->m_pNodes[itemIndex].m_nTag0c;
}

// ---------------------------------------------------------------------------
// VGUI Panel Constructors & Control Helpers
// ---------------------------------------------------------------------------

// @decomp va=0x14050bf30 symbol=TreeViewSub_Ctor status=cleaned name=TreeViewSub_Ctor subsys=vgui_and_input
vgui::IVPanelOwner3* TreeViewSub_Ctor(vgui::IVPanelOwner3* self, void* parent) {
    Panel_Ctor3(self, parent, "MenuSeparator");
    *(void**)self = g_Vtbl_TreeViewSubCtor3;
    INIT_VGUI_MAPS("MenuSeparator", "Panel", TreeViewSub_GetClassName3);
    u32 f = *(volatile u32*)&self->m_nFlags98;
    f = (f & ~4u) | 0x18u;
    self->m_nFlags98 = f;
    return self;
}

// @decomp va=0x140523fe0 symbol=CSchemeManager_Ctor status=cleaned name=CSchemeManager_Ctor subsys=vgui_and_input
vgui::SchemeMgrCtor3* CSchemeManager_Ctor(vgui::SchemeMgrCtor3* self) {
    self->m_pVftable = g_Vtbl_SchemeMgrCtor3;
    self->m_q10 = 0; self->m_q18 = 0; self->m_q20 = 0; self->m_q28 = 0;
    self->m_q30 = 0; self->m_q38 = 0; self->m_q40 = 0; self->m_q48 = 0;
    self->m_q78 = 0; self->m_q80 = 0; self->m_q88 = 0; self->m_n90 = 0;
    self->m_qa8 = 0; self->m_qb0 = 0; self->m_qb8 = 0; self->m_nc0 = 0;
    self->m_qe0 = 0; self->m_qe8 = 0; self->m_qf0 = 0; self->m_nf8 = 0;
    self->m_q100 = 0; self->m_q108 = 0; self->m_q110 = 0; self->m_n118 = 0;
    self->m_q50 = 0; self->m_q58 = 0; self->m_q60 = 0; self->m_q68 = 0;
    self->m_q98 = 0; self->m_qa0 = 0;
    self->m_qc8 = 0; self->m_nd8 = 0;
    self->m_b08 = 0;
    *(volatile u64*)&self->m_qd0 = ~0ULL;
    return self;
}

// @decomp va=0x1404d75c0 symbol=PanelListPanel_GetSettings status=cleaned name=vgui::PanelListPanel::vfunc_96 subsys=vgui_and_input
void PanelListPanel_GetSettings(vgui::PanelListSettings3* self, void* kv) {
    Panel_GetSettingsCtrl3(self, kv);
    bool b0 = self->m_b300;
    vgui::KVValNode3* k0 = KeyValueTree::FindKey<vgui::KVValNode3>(kv, "showScrollBar", true);
    if (k0) {
        k0->m_iDataType28 = 2;
        k0->m_iVal = b0 ? 1 : 0;
    }
    bool b1 = self->m_b300;
    vgui::KVValNode3* k1 = KeyValueTree::FindKey<vgui::KVValNode3>(kv, "allowMouseWheel", true);
    if (k1) {
        k1->m_iDataType28 = 2;
        k1->m_iVal = b1 ? 1 : 0;
    }
    bool b2 = self->m_b302;
    vgui::KVValNode3* k2 = KeyValueTree::FindKey<vgui::KVValNode3>(kv, "overrideChildPanelWidth", true);
    if (k2) {
        k2->m_iDataType28 = 2;
        k2->m_iVal = b2 ? 1 : 0;
    }
}

// ---------------------------------------------------------------------------
// EditablePanel, Property, Image, Button, Slider & Menu Helpers
// ---------------------------------------------------------------------------

// @decomp va=0x14049f370 symbol=EditablePanel_LoadControlSettingsAndUserConfig status=cleaned name=EditablePanel_LoadControlSettingsAndUserConfig subsys=vgui_and_input
void EditablePanel_LoadControlSettingsAndUserConfig(vgui::IEditableLoad3* self, const char* res, int a3) {
    self->LoadControlSettings778(res, nullptr, nullptr, nullptr);
    self->ApplyUserConfig780(res, a3);
}

// @decomp va=0x1404a0550 symbol=EditablePanel_SetDialogVarStr status=cleaned name=EditablePanel_SetDialogVarStr subsys=vgui_and_input
void EditablePanel_SetDialogVarStr(void* self, const char* varName, const char* val) {
    void* vars = EditablePanel_GetDialogVars3(self);
    vgui::KVValNode3* node = KeyValueTree::FindKey<vgui::KVValNode3>(vars, varName, true);
    if (node) {
        KV_SetStringValCtrl3(node, val);
    }
    EditablePanel_OnDialogVarsChanged3(self);
}

// @decomp va=0x1404a0600 symbol=EditablePanel_SetDialogVarInt status=cleaned name=EditablePanel_SetDialogVarInt subsys=vgui_and_input
void EditablePanel_SetDialogVarInt(void* self, const char* varName, int val) {
    void* vars = EditablePanel_GetDialogVars3(self);
    vgui::KVValNode3* node = KeyValueTree::FindKey<vgui::KVValNode3>(vars, varName, true);
    if (node) {
        node->m_iVal = val;
        node->m_iDataType28 = 2;
    }
    EditablePanel_OnDialogVarsChanged3(self);
}

// @decomp va=0x14049bf30 symbol=CBuildModeNavCombo_ApplySchemeSettings status=cleaned name=CBuildModeNavCombo::vfunc_94 subsys=vgui_and_input
void CBuildModeNavCombo_ApplySchemeSettings(vgui::IPanelBorderFont3* self, vgui::ISchemeBorder3* scheme) {
    TextEntry_ApplySchemeBaseCtrl3(self, scheme);
    self->SetBorder250(scheme->GetBorder10("ComboBoxBorder"));
}

// @decomp va=0x1404aa7c0 symbol=CInlineEditPanel_ApplySchemeSettings status=cleaned name=CInlineEditPanel::vfunc_94 subsys=vgui_and_input
void CInlineEditPanel_ApplySchemeSettings(vgui::IPanelBorderFont3* self, vgui::ISchemeBorder3* scheme) {
    Panel_ApplySchemeBaseCtrl3(self, scheme);
    self->SetBorder250(scheme->GetBorder10("DepressedButtonBorder"));
}

// @decomp va=0x1404b06b0 symbol=ListPanel_GetColumnHeaderText status=cleaned name=vgui::ListPanel::vfunc_250 subsys=vgui_and_input
bool ListPanel_GetColumnHeaderText(vgui::ListPanelColText3* self, int col, char* buf, int bufLen) {
    if (col < self->m_nColCount2e8) {
        ((vgui::IColTextHdr3*)self->m_pCols288[self->m_pColOrder2d0[col]].m_pHeader)->GetText(buf, bufLen);
        return true;
    }
    return false;
}

// @decomp va=0x1404ac800 symbol=Label_SetTextAndPrep status=cleaned name=Label_SetTextAndPrep subsys=vgui_and_input
void Label_SetTextAndPrep(vgui::ILabelTextAlign3* self, const void* a, int b) {
    self->PrepText848(a, b);
    self->SetText818(a, b);
}

} // extern "C"
