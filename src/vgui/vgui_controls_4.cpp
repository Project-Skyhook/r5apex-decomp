#include "tier0/platform.h"
#include <math.h>
#include <string.h>

// ---------------------------------------------------------------------------
// Source Engine VGUI Controls: BuildModeDialog, NavCombo, AnimatingImagePanel,
// AnalogBar, Button, Frame, FrameButton, FrameSystemButton, CaptionGripPanel,
// EditablePanel, FocusNavGroup, Label, ListPanel, ListViewPanel, MessageBox,
// Panel, and VGUI interface helpers
// ---------------------------------------------------------------------------

#define VP4_1(n) virtual void _vp_##n() = 0;
#define VP4_4(n) VP4_1(n##_0) VP4_1(n##_1) VP4_1(n##_2) VP4_1(n##_3)
#define VP4_8(n) VP4_4(n##_a) VP4_4(n##_b)
#define VP4_16(n) VP4_8(n##_a) VP4_8(n##_b)
#define VP4_32(n) VP4_16(n##_a) VP4_16(n##_b)

namespace vgui {

struct Color4
{
    u8 r, g, b, a;
};

struct IVGuiPanel4
{
    VP4_1(p0)
    virtual void SetVisible08(bool bVis) = 0;                                   // +0x08
    VP4_1(p2) VP4_1(p3)
    virtual void SetItem20(void* a, void* b, void* c, void* d) = 0;             // +0x20
    virtual void Repaint() = 0;                                                 // +0x28
    VP4_8(p6) VP4_1(p14)
    virtual void RequestFocus78(int dir) = 0;                                   // +0x78
    VP4_16(p16) VP4_1(p32) VP4_1(p33)
    virtual void GetPanelMap110() = 0;                                          // +0x110
    virtual void SetFlag118(int a) = 0;                                         // +0x118
    VP4_1(p36)
    virtual void SetEnabled128(int b) = 0;                                      // +0x128
    virtual void SetVisible130(bool bVis) = 0;                                  // +0x130
    virtual bool IsVisible138() = 0;                                            // +0x138
    VP4_4(p40) VP4_1(p44) VP4_1(p45)
    virtual IVGuiPanel4* GetParent170() = 0;                                    // +0x170
    VP4_1(p47) VP4_1(p48)
    virtual void SetParent188(void* pParent) = 0;                               // +0x188
    VP4_8(p50) VP4_4(p58)
    virtual void SetEnabled1f0(bool b) = 0;                                     // +0x1f0
    virtual bool IsEnabled1f8() = 0;                                            // +0x1f8
    VP4_1(p64)
    virtual void MoveToFront208() = 0;                                          // +0x208
    virtual void SetFgColor210(Color4 col) = 0;                                 // +0x210
    VP4_1(p67) VP4_1(p68) VP4_1(p69)
    virtual bool HasFocus230() = 0;                                             // +0x230
    VP4_1(p71)
    virtual void InvalidateLayout240(bool now, bool reload) = 0;                // +0x240
    VP4_8(p73) VP4_1(p81) VP4_1(p82)
    virtual bool IsCursorOver298() = 0;                                         // +0x298
    VP4_1(p84)
    virtual bool IsEditable2a8() = 0;                                           // +0x2a8
    VP4_8(p86) VP4_4(p94) VP4_1(p98)
    virtual void ApplyDialog318(void* pRes) = 0;                                // +0x318
    VP4_1(p100)
    virtual void OnCommand328(const char* cmd) = 0;                             // +0x328
    VP4_4(p102)
    virtual void OnTick350() = 0;                                               // +0x350
    VP4_1(p107)
    virtual void OnMenuShow360() = 0;                                           // +0x360
    VP4_1(p109) VP4_1(p110)
    virtual void OnMouseReleased378(int code) = 0;                              // +0x378
    virtual void OnMousePressed380(int code) = 0;                               // +0x380
    VP4_4(p113) VP4_1(p117) VP4_1(p118) VP4_1(p119)
    virtual int GetAlpha3c0() = 0;                                              // +0x3c0
    VP4_8(p121)
    virtual void OnKeyCodeTyped408(int code) = 0;                               // +0x408
    VP4_1(p130) VP4_1(p131) VP4_1(p132)
    virtual void OnCursorExited428() = 0;                                       // +0x428
    VP4_4(p134) VP4_1(p138)
    virtual void PerformLayout458() = 0;                                        // +0x458
    VP4_32(p140) VP4_32(p172) VP4_16(p204) VP4_8(p220) VP4_4(p228) VP4_1(p232) VP4_1(p233)
    virtual void GetInset750(int* l, int* t, int* r, int* b) = 0;               // +0x750
    VP4_4(p235)
    virtual void OnMoveDelta778(int dx, int dy) = 0;                            // +0x778
    VP4_8(p240) VP4_1(p248) VP4_1(p249)
    virtual void OnSelect7d0(void* pItem) = 0;                                  // +0x7d0
    VP4_1(p251)
    virtual void SortList7e0() = 0;                                             // +0x7e0
    virtual void UpdateSortHeader7e8() = 0;                                     // +0x7e8
    VP4_4(p254) VP4_1(p258)
    virtual IVGuiPanel4* GetSubControl818() = 0;                                // +0x818
    VP4_1(p260)
    virtual void SetImageAtIndex828(int idx, void* pImg, int offset) = 0;       // +0x828
    VP4_4(p262) VP4_1(p266)
    virtual void NavV858() = 0;                                                 // +0x858
    virtual void FrameClose860() = 0;                                           // +0x860
    virtual void FrameCloseModal868() = 0;                                      // +0x868
    virtual void NavV870() = 0;                                                 // +0x870
    VP4_4(p271) VP4_1(p275)
    virtual int  NavV8a0() = 0;                                                 // +0x8a0
    VP4_1(p277) VP4_1(p278)
    virtual void NavV8b8() = 0;                                                 // +0x8b8
    VP4_1(p280)
    virtual void SetDepressed8c8(bool bVal) = 0;                                // +0x8c8
    virtual void NavV8d0() = 0;                                                 // +0x8d0
    VP4_1(p283) VP4_1(p284)
    virtual void RecalcDepressed8e8() = 0;                                      // +0x8e8
    virtual void SetSelected8f0(bool bSel) = 0;                                 // +0x8f0
    virtual bool IsSelected8f8() = 0;                                           // +0x8f8
    virtual void ClearFocus900() = 0;                                           // +0x900
    virtual void FireActionSignal908() = 0;                                     // +0x908
    VP4_1(p290) VP4_1(p291)
    virtual bool IsMouseClickEnabled920() = 0;                                  // +0x920
    VP4_1(p293) VP4_1(p294)
    virtual void DoClick938() = 0;                                              // +0x938
    VP4_1(p296) VP4_1(p297) VP4_1(p298)
    virtual void FrameMinimize958() = 0;                                        // +0x958
    virtual void FrameMinimizeToTray960() = 0;                                  // +0x960
    VP4_4(p301)
    virtual void SetDefaultColor988(int fg, int bg) = 0;                        // +0x988
    virtual void SetArmedColor990(int fg, int bg) = 0;                          // +0x990
    virtual void SetDepressedColor998(int fg, int bg) = 0;                      // +0x998
    VP4_1(p308)
    virtual void SetButtonState9a8(int state, bool bVal) = 0;                   // +0x9a8
    VP4_1(p310) VP4_1(p311)
    virtual void BuildModeApply9c0() = 0;                                       // +0x9c0
    VP4_8(p313)
    virtual void SetWideTextA08(const u16* buf) = 0;                            // +0xa08
    VP4_16(p322) VP4_8(p338) VP4_1(p346) VP4_1(p347)
    virtual void HideMenuAE0() = 0;                                             // +0xae0
};

struct ISubControl4
{
    VP4_1(s0)
    virtual IVGuiPanel4* GetTarget08() = 0;                                     // +0x08
};

struct IBuildMenuHost4 : public IVGuiPanel4
{
    // Helper cast to call slot 0x818 returning ISubControl4*
};

struct IMenuItem4
{
    VP4_32(m0) VP4_32(m32) VP4_32(m64) VP4_32(m96)
    VP4_32(m128) VP4_32(m160) VP4_32(m192) VP4_8(m224) VP4_4(m232) VP4_1(m236) VP4_1(m237) VP4_1(m238)
    virtual void GetText778(u16* buf, int bytes) = 0;                           // +0x778
};

struct IMenuItemSlot4
{
    IMenuItem4* m_pItem;
    int         m_Prev;
    int         m_Next;
};

struct IMenu4
{
    VP4_32(m0) VP4_32(m32) VP4_32(m64) VP4_32(m96)
    VP4_32(m128) VP4_32(m160) VP4_32(m192) VP4_32(m224)
    VP4_16(m256) VP4_8(m272) VP4_1(m280)
    virtual int GetCurrentlyHighlightedItem8c8() = 0;                           // +0x8c8

    u8              m_pad08[0x290];
    IMenuItemSlot4* m_pItems298;    // +0x298
    int             m_nAlloc2a0;    // +0x2a0
    u8              m_pad2a4[0x20];
    int             m_nMax2c4;      // +0x2c4
};

struct IScrollBar4
{
    VP4_32(b0) VP4_32(b32) VP4_32(b64) VP4_32(b96)
    VP4_32(b128) VP4_32(b160) VP4_32(b192) VP4_8(b224) VP4_4(b232) VP4_1(b236) VP4_1(b237) VP4_1(b238)
    virtual void SetValue778(int val) = 0;                                      // +0x778
    virtual int  GetValue780() = 0;                                             // +0x780
};

struct ISurface4
{
    VP4_16(s0) VP4_4(s16) VP4_1(s20)
    virtual void DrawPolyLineA8(int* px, int* py, int n) = 0;                   // +0xa8
    VP4_32(s22) VP4_16(s54) VP4_8(s70) VP4_4(s78) VP4_1(s82) VP4_1(s83)
    virtual void GetScreenSize1a8(int* w, int* h) = 0;                          // +0x1a8
    VP4_32(s85) VP4_16(s117) VP4_1(s133) VP4_1(s134)
    virtual void PlaySound338(const char* name) = 0;                            // +0x338
    VP4_8(s136) VP4_4(s144) VP4_1(s148) VP4_1(s149)
    virtual void GetWorkspaceBounds3a8(int* x, int* y, int* w, int* h) = 0;     // +0x3a8
};

struct IVGuiSystem4
{
    VP4_4(y0) VP4_1(y4)
    virtual double GetFrameTime28() = 0;                                        // +0x28
    virtual int    GetTimeMillis30() = 0;                                       // +0x30
    VP4_8(y7) VP4_1(y15)
    virtual void*  GetResource80(void* pKey, int idx) = 0;                      // +0x80
};

struct IVGui4
{
    VP4_16(v0) VP4_1(v16) VP4_1(v17) VP4_1(v18)
    virtual void* HandleToPanel(u64 handle) = 0;                                // +0x98
};

struct IVGuiInput4
{
    VP4_8(i0)
    virtual void GetCursorPos40(int* x, int* y) = 0;                            // +0x40
    VP4_4(i9)
    virtual bool IsMouseDown68(int code) = 0;                                   // +0x68
};

struct IVGuiIPanel4
{
    VP4_1(p0) VP4_1(p1) VP4_1(p2)
    virtual void GetPos18(void* vpanel, int* x, int* y) = 0;                    // +0x18
    VP4_8(p4)
    virtual void GetSize60(void* vpanel, int* w, int* h) = 0;                   // +0x60
    VP4_32(p13) VP4_32(p45) VP4_1(p77)
    virtual IVGuiPanel4* GetPanel270(void* vpanel, const char* mod) = 0;        // +0x270
};

struct ITooltip4
{
    VP4_4(t0) VP4_1(t4)
    virtual void PerformLayout28() = 0;                                         // +0x28
};

struct IChildLayout4
{
    VP4_1(c0)
    virtual void SetInset08(int l, int t, int r, int b) = 0;                    // +0x08
    virtual void ApplyDefault10() = 0;                                          // +0x10

    u8  m_pad08[0x20];
    int m_nVal28; // +0x28
    int m_nVal2c; // +0x2c
};

struct IHandleTarget4
{
    VP4_1(h0) VP4_1(h1)
    virtual bool IsMouseOver10() = 0;                                           // +0x10
    VP4_8(h3) VP4_4(h11) VP4_1(h15) VP4_1(h16)
    virtual bool IsActive88() = 0;                                              // +0x88
};

struct HandleEntry4
{
    u32             m_nSerial; // +0x00
    IHandleTarget4* m_pObj;    // +0x08
};

struct SoundNameEntry4
{
    u8  m_pad00[8];
    u16 m_nPoolIdx;  // +0x08
    u16 m_nOffset;   // +0x0a
};

struct PanelDesc4
{
    u8 m_pad00[0x30];
    const char* (*m_pfnGetClassName30)(); // +0x30
};

struct IGetClassNameHost4
{
    VP4_32(g0) VP4_1(g32) VP4_1(g33)
    virtual PanelDesc4* GetPanelDesc110() = 0; // +0x110
};

struct PanelFactoryNode4
{
    PanelFactoryNode4* m_pNext;        // +0x00
    void* (*m_pfnCreate)();            // +0x08
    const char*        m_pszName;      // +0x10
};

struct CUtlBufferName4
{
    char* m_pBuf;   // +0x00
    s64   m_nAlloc; // +0x08
    s64   m_nGrow;  // +0x10
    s64   m_nLen;   // +0x18
};

struct PanelObj4 : public IVGuiPanel4
{
    u8               m_pad08[0x38];
    ITooltip4*       m_pTooltip;       // +0x40
    u8               m_pad48[0x28];
    CUtlBufferName4  m_NameBuf70;      // +0x70
    u8               m_pad90[0x08];
    u32              m_nFlags98;       // +0x98
    u8               m_pad9c[0x44];
    u32              m_nBgColorE0;     // +0xe0
    u8               m_padE4[0x04];
    u32              m_hTargetE8;      // +0xe8
    u8               m_padEc[0x1c];
    u8               m_nFlags108;      // +0x108
    u8               m_pad109[0x137];
    IChildLayout4*   m_pChildLayout240;// +0x240
    u8               m_pad248[0x30];
    IVGuiPanel4*     m_pGripTarget278; // +0x278
    union {
        int          m_nAnimFrame27c;
        struct {
            int      m_nPad27c;
        };
    };                                 // +0x27c
    union {
        IVGuiPanel4* m_pChild280;
        int          m_nAnimNextTime280;
    };                                 // +0x280
    union {
        IVGuiPanel4* m_pChild288;
        struct {
            int      m_nAnimInterval284;
            bool     m_bDragging288;
        };
    };
};

// Separate clean layouts per concrete VGUI widget class
struct AnimatingImagePanel4 : public IVGuiPanel4
{
    u8   m_pad08[0x274];
    int  m_nCurrentFrame27c; // +0x27c
    int  m_nNextFrameTime280;// +0x280
    int  m_nFrameInterval284;// +0x284
    u8   m_pad288[0x18];
    int  m_nNumFrames2a0;    // +0x2a0
    u8   m_pad2a4[0x0c];
    bool m_bAnimating2b0;    // +0x2b0
};

struct CaptionGripPanel4 : public IVGuiPanel4
{
    u8           m_pad08[0x270];
    IVGuiPanel4* m_pParentFrame278; // +0x278
    u8           m_pad280[0x08];
    bool         m_bDragging288;    // +0x288
    u8           m_pad289[0x13];
    int          m_nDragStartX29c;  // +0x29c
    int          m_nDragStartY2a0;  // +0x2a0
};

struct EditablePanel4 : public IVGuiPanel4
{
    u8           m_pad08[0x278];
    IVGuiPanel4* m_pChild280;       // +0x280
    u8           m_pad288[0x38];
    void*        m_pDialogRes2c0;   // +0x2c0
    int          m_nDialogIdx2c8;   // +0x2c8
};

struct LabelPanel4 : public IVGuiPanel4
{
    u8           m_pad08[0x280];
    IVGuiPanel4* m_pTextImage288;   // +0x288
    u8           m_pad290[0x38];
    int          m_nField2c8;       // +0x2c8
    u8           m_pad2cc[0x04];
    u64          m_hAssocControl2d0;// +0x2d0
};

struct ButtonPanel4 : public IVGuiPanel4
{
    u8   m_pad08[0x100];
    u8   m_nPanelFlags108;  // +0x108
    u8   m_pad109[0x217];
    u16  m_wButtonFlags320; // +0x320
    u8   m_pad322[0x0e];
    int  m_nActivationType330; // +0x330
    u8   m_pad334[0x04];
    void* m_pBorder338;     // +0x338
    void* m_pBorder340;     // +0x340
    void* m_pBorder348;     // +0x348
    u8   m_pad350[0x24];
    u16  m_wSoundSym374;    // +0x374
    u8   m_pad376[0x10a];
    int  m_nColor480;       // +0x480
    int  m_nColor484;       // +0x484
    int  m_nColor488;       // +0x488
    int  m_nColor48c;       // +0x48c
    bool m_bFrameFocused490;// +0x490
    u8   m_pad491[0x0f];
    void* m_pEnabledImg4a0; // +0x4a0
    void* m_pDisabledImg4a8;// +0x4a8
    int  m_nEnabledCol4b0;  // +0x4b0
    int  m_nDisabledCol4b4; // +0x4b4
};

struct FramePanel4 : public IVGuiPanel4
{
    u8           m_pad08[0x278];
    IVGuiPanel4* m_pClientArea280;  // +0x280
    u8           m_pad288[0xc0];
    IVGuiPanel4* m_pBtn348;         // +0x348
    IVGuiPanel4* m_pBtn350;         // +0x350
    IVGuiPanel4* m_pBtn358;         // +0x358
    IVGuiPanel4* m_pBtn360;         // +0x360
    IVGuiPanel4* m_pBtn368;         // +0x368
    u8           m_pad370[0x2c];
    u8           m_nFrameFlags39c;  // +0x39c
    u8           m_nFrameFlags39d;  // +0x39d
    u8           m_pad39e[0x1a];
    IVGuiPanel4* m_pMsgBtn3b8;      // +0x3b8
    u8           m_pad3c0[0x08];
    void*        m_pBuildTarget3c8; // +0x3c8
    IVGuiPanel4* m_pBuildChild3d0;  // +0x3d0
    u8           m_pad3d8[0x10];
    void*        m_pMsgContext3e8;  // +0x3e8
    u8           m_pad3f0[0x08];
    IVGuiPanel4* m_pBuildBtn3f8;    // +0x3f8
    IVGuiPanel4* m_pBuildBtn400;    // +0x400
    u8           m_pad408[0x368];
    union {
        IVGuiPanel4* m_pNavMenu770;
        IMenu4*      m_pMenu770;
    };                              // +0x770
    IVGuiPanel4* m_pNavBtn778;      // +0x778
    bool         m_bComboOpen780;   // +0x780
};

struct ImageBase4
{
    void** m_pVftable; // +0x00
    int    m_nX;       // +0x08
    int    m_nY;       // +0x0c
};

struct FocusNavGroup4
{
    void** m_pVftable;       // +0x00
    u64    m_hDefaultButton; // +0x08
    u64    m_hCurrentFocus;  // +0x10
};

struct ListItemData4
{
    void* m_pKV;       // +0x00
    void* m_pUserData; // +0x08
};

struct ListItemSlot4
{
    ListItemData4* m_pData; // +0x00
    int            m_Prev;  // +0x08
    int            m_Next;  // +0x0c
};

struct ListPanel4 : public IVGuiPanel4
{
    u8             m_pad08[0x2f0];
    ListItemSlot4* m_pItems2f8;     // +0x2f8
    int            m_nItemsAlloc300;// +0x300
    u8             m_pad304[0x0c];
    int            m_nHead310;      // +0x310
    u8             m_pad314[0x10];
    int            m_nItemsMax324;  // +0x324
    u8             m_pad328[0x28];
    int            m_nSortCol350;   // +0x350
    int            m_nSortCol2_354; // +0x354
    u8             m_pad358[0x20];
    IScrollBar4*   m_pScrollBar378; // +0x378
    u8             m_pad380[0x04];
    u8             m_nSortFlags384; // +0x384
    u8             m_pad385[0x0b];
    int*           m_pSelected390;  // +0x390
    u8             m_pad398[0x10];
    int            m_nSelCount3a8;  // +0x3a8
    u8             m_pad3ac[0x18];
    float          m_flJoySpeed3c4; // +0x3c4
    float          m_flScrollAcc3c8;// +0x3c8
    float          m_flScrollMul3cc;// +0x3cc
    float          m_flDeadzone3d0; // +0x3d0
    u8             m_pad3d4[0x2c];
    void*          m_pEmptyText400; // +0x400
    u64            m_hEditPanel408; // +0x408
    u8             m_pad410[0x08];
    double         m_flLastThink418;// +0x418
};

struct ListViewItemObj4
{
    u8           m_pad00[0x338];
    void*        m_pKV338;       // +0x338
    IVGuiPanel4* m_pParent340;   // +0x340
};

struct ListViewPanel4 : public IVGuiPanel4
{
    u8    m_pad08[0x2d8];
    void* m_pSortFunc2e0; // +0x2e0
};

struct KeyValueNode4
{
    u8  m_pad00[0x18];
    int m_iValue18;  // +0x18
    u8  m_pad1c[0x0c];
    u8  m_iDataType28; // +0x28
};

struct AlphaLookupInfo4
{
    u8  m_pad00[4];
    u16 m_wValue04; // +0x04
};

struct UtlListSlot16_4
{
    u64 m_Elem; // +0x00
    int m_Prev; // +0x08
    int m_Next; // +0x0c
};

struct UtlLinkedListInt4
{
    UtlListSlot16_4* m_pElems;     // +0x00
    int              m_nAlloc;     // +0x08
    u8               m_pad0c[0x0c];
    int              m_Head;       // +0x18
    int              m_Tail;       // +0x1c
    int              m_FirstFree;  // +0x20
    int              m_ElemCount;  // +0x24
    int              m_MaxElem;    // +0x28
    int              m_NumAlloced; // +0x2c
};

struct UtlVectorInt4
{
    int* m_pMemory; // +0x00
    u8   m_pad08[0x10];
    int  m_Size;    // +0x18
};

struct AnimCtrl4
{
    u8    m_pad00[0x310];
    void* m_pVPanel310; // +0x310
    int   m_nPosX318;   // +0x318
    int   m_nPosY31c;   // +0x31c
    int   m_nWide320;   // +0x320
    int   m_nTall324;   // +0x324
};

struct MemBlock4
{
    MemBlock4* m_pNext;  // +0x00
    s64        m_nCount; // +0x08
    u8         m_Data[1];// +0x10
};

struct MemPoolIter4
{
    MemBlock4* m_pBlock; // +0x00
    s64        m_nIdx;   // +0x08
};

struct DListNode4
{
    u8          m_pad00[0x20];
    DListNode4* m_pPrev; // +0x20
    DListNode4* m_pNext; // +0x28
};

struct DListOwner4
{
    u8          m_pad00[0x18];
    DListNode4* m_pHead; // +0x18
    DListNode4* m_pTail; // +0x20
    u8          m_pad28[0x08];
    s64         m_nCount;// +0x30
    u8          m_pad38[0x08];
    MemPoolIter4 m_Iter; // +0x40
};

extern ISurface4*         g_pSurface4;
extern IVGuiSystem4*      g_pVGuiSystem4;
extern IVGui4*            g_pVGui4;
extern IVGuiInput4*       g_pVGuiInput4;
extern IVGuiIPanel4*      g_pVGuiIPanel4;
extern void*              g_pScheme4;
extern void*              g_pPanelMgr4;
extern PanelFactoryNode4* g_pPanelFactoryHead4;
extern IVGuiPanel4*       g_pCurrentDefaultBtn4;
extern HandleEntry4*      g_pHandleTable4;
extern u32                g_nHandleTableSize4;
extern SoundNameEntry4*   g_pSymEntries4;
extern const char**       g_pSymPools4;
extern char               g_szModuleName4[256];

extern void BuildMode_OnKeyCodeBase4(FramePanel4* self, int code);
extern void Panel_BaseV4c91e0(PanelObj4* self);
extern void Button_BaseV4981a0(PanelObj4* self);
extern void ListPanel_ClearSelectionImpl4(ListPanel4* self);
extern void TextImage_SetText4(void* pText, const char* psz, int a, int b);
extern void UtlBuf_EnsureCapacity4(CUtlBufferName4* pBuf, s64 nDelta);
extern AlphaLookupInfo4* Panel_LookupAlpha4(PanelObj4* self, int nAlpha);
extern void Panel_NotifyUpdate4();
extern const char* PanelMgr_LookupName4(void* pMgr, u16* pVal);
extern int  V_stricmp4(const char* a, const char* b);
extern int  Crt_isalnum4(int c);
extern int  Crt_tolower4(int c);
extern void Panel_ApplySchemeBase4(PanelObj4* self, void* pScheme);
extern KeyValueNode4* KeyValues_FindKey4(void* pKV, const char* name, bool bCreate);
extern void* CheckPanelA4(ButtonPanel4* self);
extern void* CheckPanelB4(ButtonPanel4* self);
extern void* CheckPanelC4(ButtonPanel4* self, int arg);
extern void* CheckPanelD4(ButtonPanel4* self, int arg);
extern void  EditablePanel_UpdateLayout4(FramePanel4* self);
extern void  ChildLayout_Reset4(IChildLayout4* pLayout);
extern void  ComboBox_SetEditable4(FramePanel4* self, bool bVal);
extern void  Panel_OnCursorExitedBase4(PanelObj4* self);
extern void  Panel_HandleHover4(PanelObj4* self, bool a, bool b, bool c);
extern void  Panel_OnCommandBase4(FramePanel4* self, const char* cmd);
extern void  V_strncpy4(char* dst, const char* src, int maxLen);
extern void  Crt_setlocale4(int cat, const char* loc);
extern int   Input_TranslateKey4(int code);
extern void  Panel_OnKeyCodeReleasedBase4(ButtonPanel4* self, int code);
extern bool  Panel_IsMouseOverHelper4(LabelPanel4* self);
extern void  Panel_OnThinkBase4(ListPanel4* self);
extern void  Panel_SetEnabledBase4(ButtonPanel4* self, bool bEnabled);
extern bool  MemPool_Contains4(DListOwner4* pOwner, DListNode4* pNode, MemPoolIter4* pIter);
extern void  MemMove4(void* dst, const void* src, u64 bytes);

} // namespace vgui

using namespace vgui;

extern "C" {

// --- Verified Exact Matches (Batch 1: 16B - 42B) ---

// @decomp va=0x140495960 symbol=BuildModeDialog_HideChild3d0 status=cleaned name=vgui::BuildModeDialog::vfunc_319 subsys=vgui_and_input
void BuildModeDialog_HideChild3d0(FramePanel4* self)
{
    self->m_pBuildChild3d0->SetVisible08(false);
}

// @decomp va=0x14049f1d0 symbol=EditablePanel_ShowChild280 status=cleaned name=shared_vfunc_49f1d0 subsys=vgui_and_input
void EditablePanel_ShowChild280(EditablePanel4* self)
{
    self->m_pChild280->SetVisible08(true);
}

// @decomp va=0x1404a6050 symbol=Frame_SetFlag39cBit1 status=cleaned name=shared_vfunc_4a6050 subsys=vgui_and_input
void Frame_SetFlag39cBit1(FramePanel4* self, bool bVal)
{
    self->m_nFrameFlags39c = (self->m_nFrameFlags39c & 0xfd) | ((u8)bVal << 1);
}

// @decomp va=0x14049b8b0 symbol=CBuildModeNavCombo_V332 status=cleaned name=CBuildModeNavCombo::vfunc_332 subsys=vgui_and_input
void CBuildModeNavCombo_V332(FramePanel4* self) { self->m_pNavMenu770->NavV8a0(); }

// @decomp va=0x14049bc60 symbol=CBuildModeNavCombo_V338 status=cleaned name=CBuildModeNavCombo::vfunc_338 subsys=vgui_and_input
void CBuildModeNavCombo_V338(FramePanel4* self) { self->m_pNavMenu770->NavV858(); }

// @decomp va=0x14049bc80 symbol=CBuildModeNavCombo_V340 status=cleaned name=CBuildModeNavCombo::vfunc_340 subsys=vgui_and_input
void CBuildModeNavCombo_V340(FramePanel4* self) { self->m_pNavMenu770->NavV870(); }

// @decomp va=0x14049bca0 symbol=CBuildModeNavCombo_V339 status=cleaned name=CBuildModeNavCombo::vfunc_339 subsys=vgui_and_input
void CBuildModeNavCombo_V339(FramePanel4* self) { self->m_pNavMenu770->FrameCloseModal868(); }

// @decomp va=0x14049bcc0 symbol=CBuildModeNavCombo_V335 status=cleaned name=CBuildModeNavCombo::vfunc_335 subsys=vgui_and_input
void CBuildModeNavCombo_V335(FramePanel4* self) { self->m_pNavMenu770->NavV8d0(); }

// @decomp va=0x14049bce0 symbol=CBuildModeNavCombo_V344 status=cleaned name=CBuildModeNavCombo::vfunc_344 subsys=vgui_and_input
void CBuildModeNavCombo_V344(FramePanel4* self) { self->m_pNavMenu770->NavV8b8(); }

// @decomp va=0x14049bf10 symbol=CBuildModeNavCombo_V343 status=cleaned name=CBuildModeNavCombo::vfunc_343 subsys=vgui_and_input
bool CBuildModeNavCombo_V343(FramePanel4* self) { return self->m_pNavMenu770->IsVisible138(); }

// @decomp va=0x14049bf80 symbol=CBuildModeNavCombo_V342 status=cleaned name=CBuildModeNavCombo::vfunc_342 subsys=vgui_and_input
void CBuildModeNavCombo_V342(FramePanel4* self, bool bVis) { self->m_pNavBtn778->SetVisible130(bVis); }

// @decomp va=0x1404a70b0 symbol=Frame_CloseCommand status=cleaned name=shared_vfunc_4a70b0 subsys=vgui_and_input
void Frame_CloseCommand(FramePanel4* self) { self->OnCommand328("Close"); }

// @decomp va=0x1404a7690 symbol=Frame_FocusBtn368 status=cleaned name=shared_vfunc_4a7690 subsys=vgui_and_input
void Frame_FocusBtn368(FramePanel4* self, bool bVis) { self->m_pBtn368->SetVisible130(bVis); }

// @decomp va=0x1404a76b0 symbol=Frame_FocusBtn348 status=cleaned name=shared_vfunc_4a76b0 subsys=vgui_and_input
void Frame_FocusBtn348(FramePanel4* self, bool bVis) { self->m_pBtn348->SetVisible130(bVis); }

// @decomp va=0x1404a76d0 symbol=Frame_FocusBtn350 status=cleaned name=shared_vfunc_4a76d0 subsys=vgui_and_input
void Frame_FocusBtn350(FramePanel4* self, bool bVis) { self->m_pBtn350->SetVisible130(bVis); }

// @decomp va=0x1404a76f0 symbol=Frame_FocusBtn358 status=cleaned name=shared_vfunc_4a76f0 subsys=vgui_and_input
void Frame_FocusBtn358(FramePanel4* self, bool bVis) { self->m_pBtn358->SetVisible130(bVis); }

// @decomp va=0x1404a7710 symbol=Frame_FocusBtn360 status=cleaned name=shared_vfunc_4a7710 subsys=vgui_and_input
void Frame_FocusBtn360(FramePanel4* self, bool bVis) { self->m_pBtn360->SetVisible130(bVis); }

// @decomp va=0x1404a7850 symbol=Frame_MarkClosing status=cleaned name=shared_vfunc_4a7850 subsys=vgui_and_input
void Frame_MarkClosing(FramePanel4* self, int fg, int bg)
{
    self->m_nFrameFlags39c |= 0x18;
    self->SetDefaultColor988(fg, bg);
}

// @decomp va=0x1404ab700 symbol=Label_ForwardText118 status=cleaned name=shared_vfunc_4ab700 subsys=vgui_and_input
void Label_ForwardText118(LabelPanel4* self, int a) { self->m_pTextImage288->SetFlag118(a); }

// @decomp va=0x1404ab720 symbol=Label_ForwardText110 status=cleaned name=shared_vfunc_4ab720 subsys=vgui_and_input
void Label_ForwardText110(LabelPanel4* self) { self->m_pTextImage288->GetPanelMap110(); }

// @decomp va=0x1404ac3e0 symbol=Label_ForwardText138 status=cleaned name=shared_vfunc_4ac3e0 subsys=vgui_and_input
bool Label_ForwardText138(LabelPanel4* self) { return self->m_pTextImage288->IsVisible138(); }

// @decomp va=0x1404bec60 symbol=GuiMessageBox_FocusBtn status=cleaned name=vgui::GuiMessageBox::vfunc_311 subsys=vgui_and_input
void GuiMessageBox_FocusBtn(FramePanel4* self, bool bVis) { self->m_pMsgBtn3b8->SetVisible130(bVis); }

// @decomp va=0x140495940 symbol=BuildModeDialog_EnableBtn3f8 status=cleaned name=vgui::BuildModeDialog::vfunc_318 subsys=vgui_and_input
void BuildModeDialog_EnableBtn3f8(FramePanel4* self) { self->m_pBuildBtn3f8->SetEnabled1f0(true); }

// @decomp va=0x140495970 symbol=BuildModeDialog_EnableBtn400 status=cleaned name=vgui::BuildModeDialog::vfunc_320 subsys=vgui_and_input
void BuildModeDialog_EnableBtn400(FramePanel4* self) { self->m_pBuildBtn400->SetEnabled1f0(true); }

// @decomp va=0x140495530 symbol=BuildModeDialog_OnKeyCodeTyped status=cleaned name=vgui::BuildModeDialog::vfunc_129 subsys=vgui_and_input
void BuildModeDialog_OnKeyCodeTyped(FramePanel4* self, int code)
{
    if (code == 0x40)
        self->BuildModeApply9c0();
    else
        BuildMode_OnKeyCodeBase4(self, code);
}

// @decomp va=0x1404939f0 symbol=BuildModeDialog_ApplyIfTarget status=cleaned name=vgui::BuildModeDialog::vfunc_321 subsys=vgui_and_input
void BuildModeDialog_ApplyIfTarget(FramePanel4* self)
{
    if (self->m_pBuildTarget3c8)
        self->BuildModeApply9c0();
}

// @decomp va=0x1404cde80 symbol=Panel_EnableIfNotNull status=cleaned name=shared_vfunc_4cde80 subsys=vgui_and_input
void Panel_EnableIfNotNull(PanelObj4* self)
{
    if (self)
        self->SetEnabled128(1);
}

// @decomp va=0x1404989c0 symbol=Button_SetBorder338 status=cleaned name=shared_vfunc_4989c0 subsys=vgui_and_input
void Button_SetBorder338(ButtonPanel4* self, void* pBorder)
{
    self->m_pBorder338 = pBorder;
    self->InvalidateLayout240(false, false);
}

// @decomp va=0x1404989e0 symbol=Button_SetBorder340 status=cleaned name=shared_vfunc_4989e0 subsys=vgui_and_input
void Button_SetBorder340(ButtonPanel4* self, void* pBorder)
{
    self->m_pBorder340 = pBorder;
    self->InvalidateLayout240(false, false);
}

// @decomp va=0x140498a00 symbol=Button_SetBorder348 status=cleaned name=shared_vfunc_498a00 subsys=vgui_and_input
void Button_SetBorder348(ButtonPanel4* self, void* pBorder)
{
    self->m_pBorder348 = pBorder;
    self->InvalidateLayout240(false, false);
}

// @decomp va=0x1404b8c00 symbol=ListViewPanel_SetSortFunc status=cleaned name=vgui::ListViewPanel::vfunc_249 subsys=vgui_and_input
void ListViewPanel_SetSortFunc(ListViewPanel4* self, void* pSortFunc)
{
    if (pSortFunc)
    {
        self->m_pSortFunc2e0 = pSortFunc;
        self->OnSelect7d0(pSortFunc);
    }
}

// @decomp va=0x1404b78d0 symbol=ListViewItem_OnMouseDoublePressed status=cleaned name=vgui::ListViewItem::vfunc_111 subsys=vgui_and_input
void ListViewItem_OnMouseDoublePressed(ListViewItemObj4* self, int code)
{
    IVGuiPanel4* pParent = self->m_pParent340;
    if (code == 0x6c)
        pParent->OnKeyCodeTyped408(0x40);
}

// @decomp va=0x140484080 symbol=Panel_CallBaseAndRepaint status=cleaned name=shared_vfunc_484080 subsys=vgui_and_input
void Panel_CallBaseAndRepaint(PanelObj4* self)
{
    Panel_BaseV4c91e0(self);
    self->Repaint();
}

// @decomp va=0x1404a3450 symbol=FrameButton_OnKillFocus status=cleaned name=vgui::FrameButton::vfunc_139 subsys=vgui_and_input
void FrameButton_OnKillFocus(PanelObj4* self)
{
    Button_BaseV4981a0(self);
    self->Repaint();
}

// @decomp va=0x1404ab380 symbol=Label_SetField2c8 status=cleaned name=shared_vfunc_4ab380 subsys=vgui_and_input
void Label_SetField2c8(LabelPanel4* self, int val)
{
    if (self->m_nField2c8 != val)
    {
        self->m_nField2c8 = val;
        self->InvalidateLayout240(false, false);
    }
}

// @decomp va=0x1404a8000 symbol=Frame_SetFlag39dBit3 status=cleaned name=shared_vfunc_4a8000 subsys=vgui_and_input
void Frame_SetFlag39dBit3(FramePanel4* self, bool bVal)
{
    self->m_nFrameFlags39d = (self->m_nFrameFlags39d & 0xf7) | ((u8)bVal << 3);
    self->InvalidateLayout240(false, false);
}

// @decomp va=0x1404a1c10 symbol=FocusNavGroup_GetCurrentFocus status=cleaned name=vgui::FocusNavGroup::vfunc_4 subsys=vgui_and_input
void* FocusNavGroup_GetCurrentFocus(FocusNavGroup4* self)
{
    u64 h = self->m_hCurrentFocus;
    if (h != (u64)-1 && g_pVGui4)
        return g_pVGui4->HandleToPanel(h);
    return nullptr;
}

// @decomp va=0x1404a1c40 symbol=FocusNavGroup_GetDefaultButton status=cleaned name=vgui::FocusNavGroup::vfunc_3 subsys=vgui_and_input
void* FocusNavGroup_GetDefaultButton(FocusNavGroup4* self)
{
    u64 h = self->m_hDefaultButton;
    if (h != (u64)-1 && g_pVGui4)
        return g_pVGui4->HandleToPanel(h);
    return nullptr;
}

// @decomp va=0x1404b1220 symbol=ListPanel_ClearSelectedAndLayout status=cleaned name=vgui::ListPanel::vfunc_267 subsys=vgui_and_input
void ListPanel_ClearSelectedAndLayout(ListPanel4* self)
{
    ListPanel_ClearSelectionImpl4(self);
    self->InvalidateLayout240(false, false);
}

// @decomp va=0x140499ae0 symbol=CheckButton_SetSelectedAndRepaint status=cleaned name=shared_vfunc_499ae0 subsys=vgui_and_input
void CheckButton_SetSelectedAndRepaint(PanelObj4* self, int state)
{
    self->SetSelected8f0(state != 0);
    self->Repaint();
}

// @decomp va=0x1404c37b0 symbol=Panel_GetDescriptionClassName status=cleaned name=shared_vfunc_4c37b0 subsys=vgui_and_input
const char* Panel_GetDescriptionClassName(IGetClassNameHost4* self)
{
    PanelDesc4* pDesc = self->GetPanelDesc110();
    if (pDesc)
        return pDesc->m_pfnGetClassName30();
    return "Panel";
}

// @decomp va=0x1404ac380 symbol=Label_FocusChildAndRepaint status=cleaned name=shared_vfunc_4ac380 subsys=vgui_and_input
void Label_FocusChildAndRepaint(LabelPanel4* self, bool bVis)
{
    self->m_pTextImage288->SetVisible130(bVis);
    self->Repaint();
}

// @decomp va=0x1404b5560 symbol=ListPanel_SetEmptyListText status=cleaned name=vgui::ListPanel::vfunc_297 subsys=vgui_and_input
void ListPanel_SetEmptyListText(ListPanel4* self, const char* pszText)
{
    TextImage_SetText4(self->m_pEmptyText400, pszText, 0, 0);
    self->Repaint();
}

// --- Batch 2 & 3 Clean Functions (73B - 251B) ---

// @decomp va=0x1404b5190 symbol=ListPanel_SortByColumn status=cleaned name=vgui::ListPanel::vfunc_305 subsys=vgui_and_input
void ListPanel_SortByColumn(ListPanel4* self, int col)
{
    int prevCol = self->m_nSortCol350;
    u8 flags = self->m_nSortFlags384;
    if (prevCol == col)
    {
        flags = (u8)(flags ^ (((~(flags >> 1)) << 1 ^ flags) & 2));
    }
    else
    {
        self->m_nSortCol2_354 = prevCol;
        flags = (u8)(flags ^ (((flags << 1) ^ flags) & 4));
    }
    self->m_nSortFlags384 = flags;
    self->SortList7e0();
    self->UpdateSortHeader7e8();
}

// @decomp va=0x140498040 symbol=Button_CheckDefaultFocus status=cleaned name=shared_vfunc_498040 subsys=vgui_and_input
void Button_CheckDefaultFocus(ButtonPanel4* self)
{
    if (CheckPanelA4(self) || CheckPanelB4(self) || CheckPanelC4(self, 0) || CheckPanelD4(self, 0))
    {
        IVGuiPanel4* pCur = g_pCurrentDefaultBtn4;
        if (pCur && pCur != self)
            pCur->ClearFocus900();
        g_pCurrentDefaultBtn4 = self;
    }
}

// @decomp va=0x1404b6fd0 symbol=UtlLinkedListInt_Unlink status=cleaned name=UtlLinkedListInt_Unlink subsys=vgui_and_input
void UtlLinkedListInt_Unlink(UtlLinkedListInt4* self, int elem)
{
    if ((u32)elem < (u32)self->m_nAlloc && elem <= self->m_NumAlloced)
    {
        UtlListSlot16_4* pElems = self->m_pElems;
        UtlListSlot16_4* pNode = &pElems[elem];
        int prev = pNode->m_Prev;
        if (prev != elem)
        {
            int next = pNode->m_Next;
            if (prev != -1)
                pElems[prev].m_Next = next;
            else
                self->m_Head = next;
            int n = pNode->m_Next;
            int p = pNode->m_Prev;
            if (n != -1)
                self->m_pElems[n].m_Prev = p;
            else
                self->m_Tail = p;
            pNode->m_Next = elem;
            pNode->m_Prev = elem;
            --self->m_ElemCount;
        }
    }
}

// @decomp va=0x1404be550 symbol=GuiMessageBox_DoModal status=cleaned name=vgui::GuiMessageBox::vfunc_308 subsys=vgui_and_input
void GuiMessageBox_DoModal(FramePanel4* self, void* pContext)
{
    self->m_pMsgContext3e8 = pContext;
    self->SetVisible130(true);
    self->SetEnabled1f0(true);
    self->MoveToFront208();
    if (self->m_pMsgBtn3b8->IsVisible138())
        self->m_pMsgBtn3b8->RequestFocus78(0);
    else
        self->RequestFocus78(0);
    self->InvalidateLayout240(false, false);
}

// @decomp va=0x14049c2b0 symbol=CBuildModeNavCombo_OnMenuHide status=cleaned name=CBuildModeNavCombo::vfunc_349 subsys=vgui_and_input
void CBuildModeNavCombo_OnMenuHide(FramePanel4* self)
{
    self->HideMenuAE0();
    if (self->HasFocus230())
    {
        ComboBox_SetEditable4(self, false);
        return;
    }
    if (self->m_bComboOpen780)
    {
        self->m_bComboOpen780 = false;
        self->RequestFocus78(0);
        return;
    }
    if (self->IsEditable2a8())
    {
        ComboBox_SetEditable4(self, false);
        self->OnMenuShow360();
        self->RequestFocus78(0);
        return;
    }
    self->m_pNavBtn778->SetDepressed8c8(false);
}

// @decomp va=0x14049db10 symbol=VGui_InitInterfacesList status=cleaned name=VGui_InitInterfacesList subsys=vgui_and_input
bool VGui_InitInterfacesList(const char* pszModuleName)
{
    V_strncpy4(g_szModuleName4, pszModuleName, 0x100);
    g_szModuleName4[0xff] = '\0';
    Crt_setlocale4(2, "");
    Crt_setlocale4(5, "");
    Crt_setlocale4(1, "");
    Crt_setlocale4(3, "");
    return g_pVGui4 && g_pVGuiInput4 && g_pVGuiIPanel4 && g_pSurface4 && g_pScheme4 && g_pVGuiSystem4;
}

} // extern "C"
