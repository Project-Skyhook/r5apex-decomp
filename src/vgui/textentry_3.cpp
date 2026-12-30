// vgui::TextEntry control methods (part 3)

#include "tier0/platform.h"

#include <emmintrin.h>
#include <intrin.h>
#include <malloc.h>
#include <stdarg.h>
#include <wchar.h>

#pragma optimize("", off)

#define VPAD1(n) virtual void _vp_##n() = 0;
#define VPAD4(n) VPAD1(n##_0) VPAD1(n##_1) VPAD1(n##_2) VPAD1(n##_3)
#define VPAD8(n) VPAD4(n##_a) VPAD4(n##_b)
#define VPAD16(n) VPAD8(n##_a) VPAD8(n##_b)
#define VPAD32(n) VPAD16(n##_a) VPAD16(n##_b)

namespace vgui {
struct PanelMapData3;

struct ISurface3 {
    // slots 0..53 (54 slots)
    VPAD32(s0) VPAD16(s1) VPAD4(s2) VPAD1(s3_0) VPAD1(s3_1)
    virtual void GetScreenSize(int& wide, int& tall) = 0; // +0x1b0 (slot 54)
    // slots 55..87 (33 slots)
    VPAD32(s4) VPAD1(s5)
    virtual int GetFontTall(int font) = 0; // +0x2c0 (slot 88)
    // slots 89..94 (6 slots)
    VPAD4(s6a) VPAD1(s6b_0) VPAD1(s6b_1)
    virtual int MeasureRuiText(wchar_t ruiFont, const wchar_t* text, int fontSize, bool flag, int* outW, int* outH) = 0; // +0x2f8 (slot 95)
    // slots 96..157 (62 slots)
    VPAD32(s6c) VPAD16(s6d) VPAD8(s6e) VPAD4(s6f) VPAD1(s6g_0) VPAD1(s6g_1)
    virtual void FormatRuiText(const wchar_t* src, wchar_t* dst, int maxChars) = 0; // +0x4f0 (slot 158)
    // slots 159..161 (3 slots)
    VPAD1(s9_0) VPAD1(s9_1) VPAD1(s9_2)
    virtual wchar_t GetFontRuiHandle(int font) = 0; // +0x510 (slot 162)
};

struct IInput3 {
    VPAD8(i0)
    virtual void GetCursorPos(int& x, int& y) = 0; // +0x40 (slot 8)
    VPAD8(i1) VPAD1(i2)
    virtual bool IsKeyDown(int code) = 0; // +0x90 (slot 18)
    VPAD16(i3)
    virtual int SetIMEMode(int mode) = 0; // +0x118 (slot 35)
    virtual int SetIMECompositionString(const wchar_t* text) = 0; // +0x120 (slot 36)
    virtual int SetIMECompositionWindow(void* arg) = 0; // +0x128 (slot 37)
};

struct ILocalize3 {
    VPAD8(l0) VPAD1(l1_0) VPAD1(l1_1) VPAD1(l1_2)
    virtual const wchar_t* Find(const char* token) = 0; // +0x58 (slot 11)
    VPAD1(l2) VPAD1(l3)
    virtual int ConvertUnicodeToANSI(const wchar_t* unicode, char* ansi, s64 ansiBufferSize) = 0; // +0x70 (slot 14)
};

struct IEditMenu3 {
    VPAD32(e0) VPAD4(e1) VPAD1(e2)
    virtual ~IEditMenu3() = 0; // +0x128 (slot 37)
    virtual void SetVisible(bool b) = 0; // +0x130 (slot 38)
};

struct UtlVecWchar3 {
    u8 m_mem[0x18];
    int m_Size;
    u8 m_pad[4];
};

struct UtlVecInt3 {
    u8 m_mem[0x18];
    int m_Size;
    u8 m_pad[4];
};

struct TextEntry3 {
    // slots 0..4 (5 slots)
    VPAD4(t0a) VPAD1(t0b)
    virtual int Repaint() = 0; // +0x28 (slot 5)
    // slots 6..69 (64 slots)
    VPAD32(t0) VPAD32(t1)
    virtual bool IsCursorNone() = 0; // +0x230 (slot 70)
    VPAD1(t3_0)
    virtual void InvalidateLayout(bool layoutNow, bool reloadScheme) = 0; // +0x240 (slot 72)
    // slots 73..109 (37 slots)
    VPAD32(t4) VPAD4(t5) VPAD1(t6_0)
    virtual void OnMousePressed(int code) = 0; // +0x370 (slot 110)
    // slots 111..138 (28 slots)
    VPAD16(t7a) VPAD8(t7b) VPAD4(t7c)
    virtual int PerformLayout() = 0; // +0x458 (slot 139)
    // slots 140..173 (34 slots)
    VPAD32(t8) VPAD1(t11_0) VPAD1(t11_1)
    virtual void* GetDragPanel570() = 0; // +0x570 (slot 174)
    // slots 175..238 (64 slots)
    VPAD32(t12) VPAD32(t13)
    virtual int SetTextA(const char* text) = 0; // +0x778 (slot 239)
    VPAD1(t14_0) VPAD1(t14_1)
    virtual void GetTextA(char* buf, s64 bufLen) = 0; // +0x790 (slot 242)
    virtual int GetTextLength() = 0; // +0x798 (slot 243)
    // slots 244..248 (5 slots)
    VPAD4(t15) VPAD1(t16)
    virtual void GotoWordRight() = 0; // +0x7c8 (slot 249)
    virtual void GotoWordLeft() = 0; // +0x7d0 (slot 250)
    // slots 251..260 (10 slots)
    VPAD8(t17a) VPAD1(t17b_0) VPAD1(t17b_1)
    virtual int RecalculateLineBreaks() = 0; // +0x828 (slot 261)
    // slots 262..285 (24 slots)
    VPAD16(t17c) VPAD8(t17d)
    virtual bool IsEditable() = 0; // +0x8f0 (slot 286)
    // slots 287..297 (11 slots)
    VPAD8(t18a) VPAD1(t18b_0) VPAD1(t18b_1) VPAD1(t18b_2)
    virtual int GetMaximumCharCountV() = 0; // +0x950 (slot 298)
    // slots 299..301 (3 slots)
    VPAD1(t19_0) VPAD1(t19_1) VPAD1(t19_2)
    virtual void ResetCursorBlink() = 0; // +0x970 (slot 302)
    // slots 303..304 (2 slots)
    VPAD1(t20a_0) VPAD1(t20a_1)
    virtual void LayoutVerticalScrollBarSlider() = 0; // +0x988 (slot 305)
    // slots 306..308 (3 slots)
    VPAD1(t20_0) VPAD1(t20_1) VPAD1(t20_2)
    virtual void MeasureLineRui(int startIdx, int endIdx, wchar_t ruiFont, int fontSize, int* outW, int* outH) = 0; // +0x9a8 (slot 309)
    VPAD1(t21_0) VPAD1(t21_1)
    virtual bool GetSelectedRange(int& cx0, int& cx1) = 0; // +0x9c0 (slot 312)
    VPAD1(t22)
    virtual int PixelToCursorSpace(int cx, int cy) = 0; // +0x9d0 (slot 314)
    virtual int GetLineStartForCursor(int cursorPos) = 0; // +0x9d8 (slot 315)
    VPAD4(t23)
    virtual bool SelectCheck(bool fromMouse) = 0; // +0xa00 (slot 320)

    u8 m_pad008[0x293];
    bool m_bAllowRightClickMenu;     // +0x29b
    bool m_bAllowSpecialChars;       // +0x29c
    u8 m_pad29d[0x83];
    char m_szCharWhiteList[128];     // +0x320
    char m_szCharBlackList[128];     // +0x3a0
    bool m_bAllowNonAscii;           // +0x420
    u8 m_pad421[7];
    UtlVecWchar3 m_TextStream;       // +0x428
    UtlVecWchar3 m_UndoTextStream;   // +0x448
    UtlVecInt3 m_LineBreaks;         // +0x468
    int m_iCursorPos;                // +0x488
    bool m_bCursorIsAtEnd;           // +0x48c
    bool m_bPutCursorAtEnd;          // +0x48d
    u8 m_pad48e[2];
    int m_iUndoCursorPos;            // +0x490
    bool m_bBlink;                   // +0x494
    bool m_bHideText;                // +0x495
    bool m_bEditable;                // +0x496
    bool m_bMouseSelection;          // +0x497
    bool m_bMouseDragSelection;      // +0x498
    u8 m_pad499[3];
    int m_iBlinkTime;                // +0x49c
    int m_iBlinkRate;                // +0x4a0
    int m_iSelect[2];                // +0x4a4
    int m_iStartX;                   // +0x4ac
    u8 m_pad4b0[4];
    int m_iMaxCharCount4b4;          // +0x4b4
    int m_hFont;                     // +0x4b8
    u8 m_pad4bc[4];
    wchar_t m_wRuiFont;              // +0x4c0
    wchar_t m_wRuiFont2;             // +0x4c2
    wchar_t m_wRuiFont3;             // +0x4c4
    u8 m_pad4c6[2];
    int m_iRuiFontSize;              // +0x4c8
    int m_iMinFontSize;              // +0x4cc
    bool m_bDataChanged;             // +0x4d0
    bool m_bMultiline;               // +0x4d1
    bool m_bVerticalScrollbar;       // +0x4d2
    u8 m_pad4d3[0x2d];
    int m_iCurrentStartIndex;        // +0x500
    bool m_bHorizScrollingAllowed;   // +0x504
    u8 m_pad505[4];
    bool m_bSendNewLines;            // +0x509
    bool m_bAllowNumericInputOnly;   // +0x50a
    bool m_bAllowFileDrop;           // +0x50b
    bool m_bUseFallbackFont50c;      // +0x50c
    u8 m_pad50d[3];
    int m_iRecalculateWidth;         // +0x510
    int m_iTabWidth;                 // +0x514
    double m_flLastDenySoundTime;    // +0x518
    IEditMenu3* m_pPopupMenu;        // +0x520
    int m_iCurrentStartLine;         // +0x528
    bool m_b52c_bit0 : 1;            // +0x52c
    bool m_bSelectOnFocus : 1;       // +0x52c bit 1
    bool m_bAllowUnicode52d;         // +0x52d
    bool m_bUseFallbackFont;         // +0x52e
    u8 m_pad52f;
    wchar_t m_szComposition[256];    // +0x530
    IEditMenu3* m_pEditMenu;         // +0x730
    u8 m_pad738[4];
    bool m_b73c;                     // +0x73c
    u8 m_pad73d[3];
    int m_iExtraWidth;               // +0x740
    u8 m_pad744[0x16];
    u8 m_b75a;                       // +0x75a
    u8 m_b75b;                       // +0x75b
    u8 m_bWrap : 1;                  // +0x75c
    u8 m_pad75d[3];
    int m_iMaxCharCount;             // +0x760
    bool m_bAllowLocalized;          // +0x764
    u8 m_pad765[3];
};

static_assert(sizeof(TextEntry3) == 0x768, "TextEntry3 size");

} // namespace vgui

extern "C" {
extern vgui::ILocalize3* g_pVGuiLocalize3;

vgui::PanelMapData3* Panel_LookupDataMap(const char* name);
vgui::IInput3* Vgui_Input3();
vgui::ISurface3* Vgui_Surface3();
int UtlVecWchar_Count3(vgui::UtlVecWchar3* v);
int UtlVecInt_Count3(vgui::UtlVecInt3* v);
wchar_t* UtlVecWchar_Element3(vgui::UtlVecWchar3* v, int i);
void UtlVecWchar_SetCount3(vgui::UtlVecWchar3* v, int count);
void UtlVecWchar_Destruct3(wchar_t* p);
int Vgui_MaxInt3(int a, int b);
void Panel_ScreenToLocal3(vgui::TextEntry3* self, int& x, int& y);
int Vgui_IsWspace3(wchar_t ch);
int Vgui_Atoi3(const char* s);
double Vgui_Atof3(const char* s);
const char* Panel_GetDescription3(vgui::TextEntry3* self);
int Vgui_Snprintf3(char* dst, int maxLen, const char* fmt, ...);
void Panel_GetSettings3(vgui::TextEntry3* self, void* outResourceData);
void KV_SetBool3(void* kv, const char* key, bool value);
void KV_SetInt3(void* kv, const char* key, int value);
int KV_SetString3(void* kv, const char* key, const char* value);
void Vgui_WcsncpyS3(wchar_t* dst, size_t dstElems, const wchar_t* src, size_t count);
wchar_t* UtlVecWchar_Base3(vgui::UtlVecWchar3* v);
int UtlVecWchar_CopyArray3(vgui::UtlVecWchar3* v, const wchar_t* src, int count);
void Panel_GetSize3(vgui::TextEntry3* self, int& wide, int& tall);
void Panel_SetSize3(vgui::TextEntry3* self, int wide, int tall);
int TextEntry_GetCurrentLineStart3(vgui::TextEntry3* self);
int TextEntry_GetCurrentLineEnd3(vgui::TextEntry3* self);
void TextEntry_ScrollRightForCursor3(vgui::TextEntry3* self);
}

extern "C" {

// @decomp va=0x1404ee1f0 symbol=TextEntry_GetDataMap status=cleaned name=vgui::TextEntry::vfunc_35 subsys=vgui_and_input
void* TextEntry_GetDataMap(vgui::TextEntry3* self) {
    return Panel_LookupDataMap("TextEntry");
}

// @decomp va=0x1404ee300 symbol=TextEntry_GetClassName status=cleaned name=TextEntry_GetClassName subsys=vgui_and_input
const char* TextEntry_GetClassName() {
    return "TextEntry";
}

// @decomp va=0x1404f2b00 symbol=TextEntry_InitRangeList status=cleaned name=TextEntry_InitRangeList subsys=vgui_and_input
void** TextEntry_InitRangeList(void** p) {
    *p = nullptr;
    return p;
}

// @decomp va=0x1404f4f80 symbol=TextEntry_SetMultiline status=cleaned name=TextEntry_SetMultiline subsys=vgui_and_input
void TextEntry_SetMultiline(vgui::TextEntry3* self, bool state) {
    self->m_bMultiline = state;
}

// @decomp va=0x1404f4fa0 symbol=TextEntry_IsMultiline status=cleaned name=TextEntry_IsMultiline subsys=vgui_and_input
bool TextEntry_IsMultiline(vgui::TextEntry3* self) {
    return self->m_bMultiline;
}

// @decomp va=0x1404f4fc0 symbol=TextEntry_SetSendNewLines status=cleaned name=TextEntry_SetSendNewLines subsys=vgui_and_input
void TextEntry_SetSendNewLines(vgui::TextEntry3* self, bool state) {
    self->m_bSendNewLines = state;
}

// @decomp va=0x1404f4fe0 symbol=TextEntry_SetTabWidth status=cleaned name=TextEntry_SetTabWidth subsys=vgui_and_input
void TextEntry_SetTabWidth(vgui::TextEntry3* self, int tabWidth) {
    self->m_iTabWidth = tabWidth;
}

// @decomp va=0x1404f5000 symbol=TextEntry_SetAllowNumericInputOnly status=cleaned name=TextEntry_SetAllowNumericInputOnly subsys=vgui_and_input
void TextEntry_SetAllowNumericInputOnly(vgui::TextEntry3* self, bool state) {
    self->m_bAllowNumericInputOnly = state;
}

// @decomp va=0x1404f51c0 symbol=TextEntry_FindLocalizedText status=cleaned name=TextEntry_FindLocalizedText subsys=vgui_and_input
const wchar_t* TextEntry_FindLocalizedText(const wchar_t* text) {
    if (!text) {
        return L"";
    }
    if (*text == '#') {
        char ansi[512];
        g_pVGuiLocalize3->ConvertUnicodeToANSI(text + 1, ansi, 512);
        return g_pVGuiLocalize3->Find(ansi);
    }
    return text;
}

// @decomp va=0x1404f5260 symbol=TextEntry_GetPopupMenu status=cleaned name=TextEntry_GetPopupMenu subsys=vgui_and_input
vgui::IEditMenu3* TextEntry_GetPopupMenu(vgui::TextEntry3* self) {
    return self->m_pPopupMenu;
}

// @decomp va=0x1404f5f70 symbol=TextEntry_OnCursorEntered status=cleaned name=TextEntry_OnCursorEntered subsys=vgui_and_input
void TextEntry_OnCursorEntered(vgui::TextEntry3* self) {
    self->m_bMouseDragSelection = false;
}

// @decomp va=0x1404f5f90 symbol=TextEntry_OnCursorExited status=cleaned name=TextEntry_OnCursorExited subsys=vgui_and_input
void TextEntry_OnCursorExited(vgui::TextEntry3* self) {
    if (self->m_bMouseSelection) {
        self->m_bMouseDragSelection = true;
    }
}

// @decomp va=0x1404f63f0 symbol=TextEntry_OnMouseDoublePressed status=cleaned name=TextEntry_OnMouseDoublePressed subsys=vgui_and_input
void TextEntry_OnMouseDoublePressed(vgui::TextEntry3* self, int code) {
    if (code == 0x6c) {
        self->OnMousePressed(code);
        self->GotoWordLeft();
        int sel[2];
        sel[0] = self->m_iCursorPos;
        self->GotoWordRight();
        sel[1] = self->m_iCursorPos;
        if (self->m_iCursorPos > 0) {
            if (Vgui_IsWspace3(*UtlVecWchar_Element3(&self->m_TextStream, self->m_iCursorPos - 1))) {
                --sel[1];
                --self->m_iCursorPos;
            }
            self->m_iSelect[0] = sel[0];
            self->m_iSelect[1] = sel[1];
            self->m_bMouseSelection = true;
        }
    }
}

// @decomp va=0x1404f6540 symbol=TextEntry_OnMouseCaptureLost status=cleaned name=TextEntry_OnMouseCaptureLost subsys=vgui_and_input
void TextEntry_OnMouseCaptureLost(vgui::TextEntry3* self) {
    self->m_bMouseSelection = false;
}

// @decomp va=0x1404f7a50 symbol=TextEntry_SelectCheck status=cleaned name=TextEntry_SelectCheck subsys=vgui_and_input
bool TextEntry_SelectCheck(vgui::TextEntry3* self, bool fromMouse) {
    bool ret = true;
    if (!self->IsCursorNone() ||
        (!Vgui_Input3()->IsKeyDown(0x4f) && !Vgui_Input3()->IsKeyDown(0x50))) {
        bool clearSel = true;
        if (fromMouse && self->GetDragPanel570()) {
            int x, y;
            Vgui_Input3()->GetCursorPos(x, y);
            Panel_ScreenToLocal3(self, x, y);
            int pos = self->PixelToCursorSpace(x, y);
            int r0, r1;
            bool hasSel = self->GetSelectedRange(r0, r1);
            if (hasSel && pos >= r0 && pos < r1) {
                clearSel = false;
                ret = false;
            }
        }
        if (clearSel) {
            self->m_iSelect[0] = -1;
        }
    } else if (self->m_iSelect[0] == -1) {
        if (self->m_iCursorPos > UtlVecWchar_Count3(&self->m_TextStream)) {
            self->m_iCursorPos = UtlVecWchar_Count3(&self->m_TextStream);
        }
        self->m_iSelect[0] = self->m_iCursorPos;
        self->m_iSelect[1] = self->m_iCursorPos;
    }
    return ret;
}

// @decomp va=0x1404f7c70 symbol=TextEntry_SetMaximumCharCount status=cleaned name=TextEntry_SetMaximumCharCount subsys=vgui_and_input
void TextEntry_SetMaximumCharCount(vgui::TextEntry3* self, int maxChars) {
    self->m_iMaxCharCount4b4 = maxChars;
}

// @decomp va=0x1404f7c90 symbol=TextEntry_GetMaximumCharCount status=cleaned name=TextEntry_GetMaximumCharCount subsys=vgui_and_input
int TextEntry_GetMaximumCharCount(vgui::TextEntry3* self) {
    return self->m_iMaxCharCount4b4;
}

// @decomp va=0x1404f7cb0 symbol=TextEntry_SetUseFallbackFont status=cleaned name=TextEntry_SetUseFallbackFont subsys=vgui_and_input
void TextEntry_SetUseFallbackFont(vgui::TextEntry3* self, bool state) {
    self->m_bUseFallbackFont = state;
}

// @decomp va=0x1404f7cd0 symbol=TextEntry_SetAllowFileDrop status=cleaned name=TextEntry_SetAllowFileDrop subsys=vgui_and_input
void TextEntry_SetAllowFileDrop(vgui::TextEntry3* self, bool state) {
    self->m_bAllowFileDrop = state;
}

// @decomp va=0x1404f7cf0 symbol=TextEntry_SetUseFallbackFont50c status=cleaned name=TextEntry_SetUseFallbackFont50c subsys=vgui_and_input
void TextEntry_SetUseFallbackFont50c(vgui::TextEntry3* self, bool state) {
    self->m_bUseFallbackFont50c = state;
}

// @decomp va=0x1404f8520 symbol=TextEntry_SetHorizontalScrolling status=cleaned name=TextEntry_SetHorizontalScrolling subsys=vgui_and_input
void TextEntry_SetHorizontalScrolling(vgui::TextEntry3* self, bool state) {
    self->m_bHorizScrollingAllowed = state;
}

// @decomp va=0x1404fb170 symbol=TextEntry_GetValueAsInt status=cleaned name=TextEntry_GetValueAsInt subsys=vgui_and_input
int TextEntry_GetValueAsInt(vgui::TextEntry3* self) {
    int bufSize = self->GetTextLength() + 1;
    char* buf = (char*)_alloca(((s64)bufSize + 15) & ~15);
    self->GetTextA(buf, bufSize);
    return Vgui_Atoi3(buf);
}

// @decomp va=0x1404fb210 symbol=TextEntry_GetValueAsFloat status=cleaned name=TextEntry_GetValueAsFloat subsys=vgui_and_input
double TextEntry_GetValueAsFloat(vgui::TextEntry3* self) {
    int bufSize = self->GetTextLength() + 1;
    char* buf = (char*)_alloca(((s64)bufSize + 15) & ~15);
    self->GetTextA(buf, bufSize);
    return Vgui_Atof3(buf);
}

// @decomp va=0x1404fb8d0 symbol=TextEntry_SetRuiFont status=cleaned name=TextEntry_SetRuiFont subsys=vgui_and_input
void TextEntry_SetRuiFont(vgui::TextEntry3* self, wchar_t font) {
    self->m_wRuiFont = font;
    self->m_wRuiFont2 = font;
}

// @decomp va=0x1404fb900 symbol=TextEntry_SetRuiFont3 status=cleaned name=TextEntry_SetRuiFont3 subsys=vgui_and_input
void TextEntry_SetRuiFont3(vgui::TextEntry3* self, wchar_t font) {
    self->m_wRuiFont3 = font;
}

// @decomp va=0x1404fb920 symbol=TextEntry_SetRuiFontSize status=cleaned name=TextEntry_SetRuiFontSize subsys=vgui_and_input
void TextEntry_SetRuiFontSize(vgui::TextEntry3* self, int fontSize) {
    self->m_iRuiFontSize = fontSize;
}

// @decomp va=0x1404fb940 symbol=TextEntry_SetMinFontSize status=cleaned name=TextEntry_SetMinFontSize subsys=vgui_and_input
void TextEntry_SetMinFontSize(vgui::TextEntry3* self, int fontSize) {
    self->m_iMinFontSize = fontSize;
}

// @decomp va=0x1404fc560 symbol=TextEntry_GetDescription status=cleaned name=vgui::TextEntry::GetDescription subsys=vgui_and_input
const char* TextEntry_GetDescription(vgui::TextEntry3* self) {
    static char buf[1024];
    Vgui_Snprintf3(
        buf,
        sizeof(buf),
        "%s, bool textHidden, bool editable, bool unicode, bool NumericInputOnly, int maxchars",
        Panel_GetDescription3(self));
    return buf;
}

// @decomp va=0x1404fc5a0 symbol=TextEntry_GetNumLines status=cleaned name=TextEntry_GetNumLines subsys=vgui_and_input
int TextEntry_GetNumLines(vgui::TextEntry3* self) {
    return UtlVecInt_Count3(&self->m_LineBreaks);
}

// @decomp va=0x1404fc730 symbol=TextEntry_SelectNone status=cleaned name=TextEntry_SelectNone subsys=vgui_and_input
void TextEntry_SelectNone(vgui::TextEntry3* self) {
    self->m_iSelect[0] = -1;
    self->m_iSelect[1] = 0;
}

// @decomp va=0x1404fcaa0 symbol=TextEntry_SetRecalculateWidth status=cleaned name=TextEntry_SetRecalculateWidth subsys=vgui_and_input
void TextEntry_SetRecalculateWidth(vgui::TextEntry3* self, int width) {
    self->m_iRecalculateWidth = width;
}

// @decomp va=0x1404fcac0 symbol=TextEntry_SetAllowNonAscii status=cleaned name=TextEntry_SetAllowNonAscii subsys=vgui_and_input
void TextEntry_SetAllowNonAscii(vgui::TextEntry3* self, bool state) {
    self->m_bAllowNonAscii = state;
}

// @decomp va=0x1404fcae0 symbol=TextEntry_SetAllowUnicode52d status=cleaned name=TextEntry_SetAllowUnicode52d subsys=vgui_and_input
void TextEntry_SetAllowUnicode52d(vgui::TextEntry3* self, bool state) {
    self->m_bAllowUnicode52d = state;
}

// @decomp va=0x1404fd7c0 symbol=TextEntry_SetFlag73c status=cleaned name=TextEntry_SetFlag73c subsys=vgui_and_input
void TextEntry_SetFlag73c(vgui::TextEntry3* self, bool state) {
    self->m_b73c = state;
}

// @decomp va=0x1404fdd40 symbol=TextEntry_GetTextLength status=cleaned name=TextEntry_GetTextLength subsys=vgui_and_input
int TextEntry_GetTextLength(vgui::TextEntry3* self) {
    return UtlVecWchar_Count3(&self->m_TextStream);
}

// @decomp va=0x1404fde30 symbol=TextEntry_GetTextMargins status=cleaned name=TextEntry_GetTextMargins subsys=vgui_and_input
void TextEntry_GetTextMargins(vgui::TextEntry3* self, int* x, int* y) {
    *y = 5;
    *x = 5;
}

// @decomp va=0x1404fe280 symbol=TextEntry_ResetSelectionBytes status=cleaned name=TextEntry_ResetSelectionBytes subsys=vgui_and_input
void TextEntry_ResetSelectionBytes(vgui::TextEntry3* self) {
    self->m_b75a = 0xff;
    self->m_b75b = 0xff;
}

// @decomp va=0x1404f0a00 symbol=TextEntry_SetTextHidden status=cleaned name=TextEntry_SetTextHidden subsys=vgui_and_input
int TextEntry_SetTextHidden(vgui::TextEntry3* self, bool bHideText) {
    self->m_bHideText = bHideText;
    return self->Repaint();
}

// @decomp va=0x1404f2100 symbol=TextEntry_MeasureLineRui status=cleaned name=TextEntry_MeasureLineRui subsys=vgui_and_input
int TextEntry_MeasureLineRui(vgui::TextEntry3* self, int startIdx, int endIdx, wchar_t ruiFont, int fontSize, int* outW, int* outH) {
    int len = endIdx - startIdx;
    wchar_t wbuf[2048];
    wchar_t ubuf[2048];
    Vgui_WcsncpyS3(wbuf, 2048, UtlVecWchar_Element3(&self->m_TextStream, startIdx), len);
    Vgui_Surface3()->FormatRuiText(wbuf, ubuf, 2048);
    return Vgui_Surface3()->MeasureRuiText(ruiFont, ubuf, fontSize, false, outW, outH);
}

// @decomp va=0x1404f8a40 symbol=TextEntry_GotoTextStart status=cleaned name=TextEntry_GotoTextStart subsys=vgui_and_input
int TextEntry_GotoTextStart(vgui::TextEntry3* self) {
    self->SelectCheck(false);
    self->m_iCursorPos = 0;
    self->m_bPutCursorAtEnd = false;
    self->m_iCurrentStartIndex = 0;
    self->ResetCursorBlink();
    self->LayoutVerticalScrollBarSlider();
    return self->Repaint();
}

// @decomp va=0x1404f8ad0 symbol=TextEntry_GotoTextEnd status=cleaned name=TextEntry_GotoTextEnd subsys=vgui_and_input
int TextEntry_GotoTextEnd(vgui::TextEntry3* self) {
    self->SelectCheck(false);
    self->m_iCursorPos = UtlVecWchar_Count3(&self->m_TextStream);
    self->m_bPutCursorAtEnd = true;
    TextEntry_ScrollRightForCursor3(self);
    self->ResetCursorBlink();
    self->LayoutVerticalScrollBarSlider();
    return self->Repaint();
}

// @decomp va=0x1404f8b60 symbol=TextEntry_GotoSOL status=cleaned name=TextEntry_GotoSOL subsys=vgui_and_input
int TextEntry_GotoSOL(vgui::TextEntry3* self) {
    self->SelectCheck(false);
    self->m_iCursorPos = TextEntry_GetCurrentLineStart3(self);
    self->m_bPutCursorAtEnd = false;
    self->m_iCurrentStartIndex = self->m_iCursorPos;
    self->ResetCursorBlink();
    self->LayoutVerticalScrollBarSlider();
    return self->Repaint();
}

// @decomp va=0x1404f8cb0 symbol=TextEntry_GotoEOL status=cleaned name=TextEntry_GotoEOL subsys=vgui_and_input
int TextEntry_GotoEOL(vgui::TextEntry3* self) {
    self->SelectCheck(false);
    self->m_iCursorPos = TextEntry_GetCurrentLineEnd3(self);
    self->m_bPutCursorAtEnd = true;
    TextEntry_ScrollRightForCursor3(self);
    self->ResetCursorBlink();
    self->LayoutVerticalScrollBarSlider();
    return self->Repaint();
}

// @decomp va=0x1404f9f60 symbol=TextEntry_SelectNoneAndRepaint status=cleaned name=TextEntry_SelectNoneAndRepaint subsys=vgui_and_input
int TextEntry_SelectNoneAndRepaint(vgui::TextEntry3* self) {
    self->m_iSelect[0] = -1;
    self->m_iSelect[1] = 0;
    return self->Repaint();
}

// @decomp va=0x1404faac0 symbol=TextEntry_Undo status=cleaned name=TextEntry_Undo subsys=vgui_and_input
int TextEntry_Undo(vgui::TextEntry3* self) {
    self->m_iCursorPos = self->m_iUndoCursorPos;
    UtlVecWchar_CopyArray3(&self->m_TextStream, UtlVecWchar_Base3(&self->m_UndoTextStream), UtlVecWchar_Count3(&self->m_UndoTextStream));
    self->InvalidateLayout(false, false);
    self->Repaint();
    return self->RecalculateLineBreaks();
}

// @decomp va=0x1404fab70 symbol=TextEntry_SaveUndoState status=cleaned name=TextEntry_SaveUndoState subsys=vgui_and_input
int TextEntry_SaveUndoState(vgui::TextEntry3* self) {
    self->m_iUndoCursorPos = self->m_iCursorPos;
    return UtlVecWchar_CopyArray3(&self->m_UndoTextStream, UtlVecWchar_Base3(&self->m_TextStream), UtlVecWchar_Count3(&self->m_TextStream));
}

// @decomp va=0x1404fb880 symbol=TextEntry_SetFont status=cleaned name=TextEntry_SetFont subsys=vgui_and_input
int TextEntry_SetFont(vgui::TextEntry3* self, int font) {
    self->m_hFont = font;
    self->InvalidateLayout(false, false);
    return self->Repaint();
}

// @decomp va=0x1404fbab0 symbol=TextEntry_SetTextInt status=cleaned name=TextEntry_SetTextInt subsys=vgui_and_input
int TextEntry_SetTextInt(vgui::TextEntry3* self, int value) {
    char buf[64];
    Vgui_Snprintf3(buf, sizeof(buf), "%d", value);
    return self->SetTextA(buf);
}

// @decomp va=0x1404fc3f0 symbol=TextEntry_GetSettings status=cleaned name=TextEntry_GetSettings subsys=vgui_and_input
int TextEntry_GetSettings(vgui::TextEntry3* self, void* outResourceData) {
    Panel_GetSettings3(self, outResourceData);
    KV_SetBool3(outResourceData, "textHidden", self->m_bHideText);
    KV_SetBool3(outResourceData, "editable", self->IsEditable());
    KV_SetInt3(outResourceData, "maxchars", self->GetMaximumCharCountV());
    KV_SetBool3(outResourceData, "allowRightClickMenu", self->m_bAllowRightClickMenu);
    KV_SetBool3(outResourceData, "allowSpecialCharacters", self->m_bAllowSpecialChars);
    KV_SetBool3(outResourceData, "NumericInputOnly", self->m_bAllowUnicode52d);
    KV_SetBool3(outResourceData, "unicode", self->m_bAllowNonAscii);
    KV_SetBool3(outResourceData, "selectOnFocus", self->m_bSelectOnFocus);
    KV_SetString3(outResourceData, "charWhiteList", self->m_szCharWhiteList);
    return KV_SetString3(outResourceData, "charBlackList", self->m_szCharBlackList);
}

// @decomp va=0x1404fc5d0 symbol=TextEntry_SetToFullHeight status=cleaned name=TextEntry_SetToFullHeight subsys=vgui_and_input
int TextEntry_SetToFullHeight(vgui::TextEntry3* self) {
    self->PerformLayout();
    int tall, fontHeight, wide;
    Panel_GetSize3(self, wide, tall);
    fontHeight = Vgui_Surface3()->GetFontTall(self->m_hFont) + 1;
    tall = TextEntry_GetNumLines(self) * *(volatile int*)&fontHeight + 3;
    Panel_SetSize3(self, wide, tall);
    return self->PerformLayout();
}

// @decomp va=0x1404fcb50 symbol=TextEntry_OnImeSetMode status=cleaned name=TextEntry_OnImeSetMode subsys=vgui_and_input
int TextEntry_OnImeSetMode(vgui::TextEntry3* self, int mode) {
    return Vgui_Input3()->SetIMEMode(mode);
}

// @decomp va=0x1404fcb90 symbol=TextEntry_OnImeSetCompositionString status=cleaned name=TextEntry_OnImeSetCompositionString subsys=vgui_and_input
int TextEntry_OnImeSetCompositionString(vgui::TextEntry3* self, const wchar_t* text) {
    return Vgui_Input3()->SetIMECompositionString(text);
}

// @decomp va=0x1404fcbd0 symbol=TextEntry_OnImeSetCompositionWindow status=cleaned name=TextEntry_OnImeSetCompositionWindow subsys=vgui_and_input
int TextEntry_OnImeSetCompositionWindow(vgui::TextEntry3* self, void* arg) {
    return Vgui_Input3()->SetIMECompositionWindow(arg);
}

} // extern "C"
