// vgui::TextEntry control methods

#include "tier0/platform.h"

#include <intrin.h>
#include <stdarg.h>
#include <wchar.h>

#pragma optimize("", off)

#define VPAD1(n) virtual void _vp_##n() = 0;
#define VPAD4(n) VPAD1(n##_0) VPAD1(n##_1) VPAD1(n##_2) VPAD1(n##_3)
#define VPAD8(n) VPAD4(n##_a) VPAD4(n##_b)
#define VPAD16(n) VPAD8(n##_a) VPAD8(n##_b)
#define VPAD32(n) VPAD16(n##_a) VPAD16(n##_b)

namespace vgui {

struct ISurfaceOd {
    VPAD8(s0) VPAD4(s0b) VPAD1(s0c)
    virtual void DrawSetColor(int col) = 0; // +0x068 (slot 13)
    VPAD1(s1_0) VPAD1(s1_1)
    virtual void DrawFilledRect(int x0, int y0, int x1, int y1) = 0; // +0x080 (slot 16)
    VPAD32(s2) VPAD32(s3) VPAD4(s4) VPAD1(s4b) VPAD1(s4c)
    virtual void GetScreenSize(int& wide, int& tall) = 0; // +0x1b0 (slot 86) -> wait: 17+64+6=87? Check slot math below
};

// Exact vtable slot helpers for ISurfaceOd:
// 0x068 = slot 13
// 0x080 = slot 16
// 0x1b0 = slot 54
// 0x2c0 = slot 88
// 0x300 = slot 96
// 0x4f8 = slot 159
// 0x510 = slot 162
struct ISurfaceVtbl {
    VPAD8(a) VPAD4(b) VPAD1(c)
    virtual void DrawSetColor(int col) = 0; // slot 13 (+0x068)
    VPAD1(d0) VPAD1(d1)
    virtual void DrawFilledRect(int x0, int y0, int x1, int y1) = 0; // slot 16 (+0x080)
    // slots 17..53 (37 slots)
    VPAD32(e) VPAD4(f) VPAD1(g)
    virtual void GetScreenSize(int& wide, int& tall) = 0; // slot 54 (+0x1b0)
    // slots 55..87 (33 slots)
    VPAD32(h) VPAD1(i)
    virtual int GetFontTall(int font) = 0; // slot 88 (+0x2c0)
    // slots 89..95 (7 slots)
    VPAD4(j) VPAD1(k0) VPAD1(k1) VPAD1(k2)
    virtual void GetTextSizeRui(wchar_t ruiFont, void* glyphBuf, int fontSize, bool b, int* w, int* h) = 0; // slot 96 (+0x300)
    // slots 97..158 (62 slots)
    VPAD32(l) VPAD16(m) VPAD8(n) VPAD4(o) VPAD1(p0) VPAD1(p1)
    virtual void DecodeGlyph(const char* utf8, void* glyphBuf, int maxLen) = 0; // slot 159 (+0x4f8)
    VPAD1(q0) VPAD1(q1)
    virtual wchar_t GetFontRuiHandle(int font) = 0; // slot 162 (+0x510)
};

struct ISystemOd {
    VPAD4(y0)
    virtual double GetFrameTime() = 0; // +0x20 (slot 4)
    VPAD1(y1)
    virtual long GetTimeMillis() = 0; // +0x30 (slot 6)
};

struct IInputOd {
    VPAD1(i0) VPAD1(i1)
    virtual void SetMouseCapture(void* panel) = 0; // +0x10 (slot 2)
    VPAD4(i2) VPAD1(i3)
    virtual void GetCursorPos(int& x, int& y) = 0; // +0x40 (slot 8)
    VPAD4(i4)
    virtual bool IsMouseDown(int code) = 0; // +0x68 (slot 13)
};

struct ILocalizeOd {
    VPAD8(l0) VPAD4(l1) VPAD1(l2) VPAD1(l3)
    virtual int ConvertUnicodeToANSI(const wchar_t* unicode, char* ansi, s64 ansiBufferSize) = 0; // +0x70 (slot 14)
};

struct IEditMenuOd {
    VPAD32(m0)
    VPAD4(m1)
    VPAD1(m2)
    virtual ~IEditMenuOd() = 0;           // +0x128 (slot 37)
    virtual void SetVisible(bool b) = 0;  // +0x130 (slot 38)
};

struct IMenuOd {
    VPAD32(m0) VPAD32(m1) VPAD32(m2) VPAD32(m3)
    VPAD32(m4) VPAD32(m5) VPAD32(m6) VPAD16(m7)
    VPAD4(m8) VPAD1(m9_0) VPAD1(m9_1) VPAD1(m9_2)
    virtual int AddMenuItem(const char* itemName, const char* itemText, const char* command, void* target, void* userData) = 0; // +0x7b8 (slot 247)
};

struct UtlVecWchar {
    u8 m_mem[0x18];
    int m_Size;
    u8 m_pad[4];
    wchar_t* Base();
};

struct UtlVecInt {
    u8 m_mem[0x18];
    int m_Size;
    u8 m_pad[4];
};

struct UtlVecPtr {
    u8 m_mem[0x18];
    int m_Size;
    u8 m_pad[4];
};

struct PanelMessageMapOd {
    u8 m_pad0[0x20];
    PanelMessageMapOd* m_pBase20;
    PanelMessageMapOd* m_pBase28;
    void* m_pFn30;
    u8 m_pad38[0x38];
    void* m_pFn70;
};

struct TextEntry;

struct ConVarValOd {
    u8 m_pad[0x6c];
    int m_nValue;
};

struct ConVarRefOd {
    u8 m_pad[0x48];
    ConVarValOd* m_pParent;
    inline int GetInt() const { return m_pParent->m_nValue; }
};

struct TextRangeNodeOd {
    TextRangeNodeOd* m_pNext;
    int m_iPos;
    int m_iTag;
};

struct TextEntry {
    // 0x000..0x020 (slots 0..4)
    VPAD4(t0) VPAD1(t0_4)
    virtual void Repaint() = 0; // +0x028 (slot 5)
    // slots 6..62 (57 slots)
    VPAD32(t1) VPAD16(t1b) VPAD8(t1c) VPAD1(t1d)
    virtual bool IsEditable() = 0; // +0x1f8 (slot 63)
    // slots 64..69 (6 slots)
    VPAD4(t3) VPAD1(t3_4) VPAD1(t3_5)
    virtual bool IsCursorNone() = 0; // +0x230 (slot 70)
    // slots 71..238 (168 slots)
    VPAD32(t4a) VPAD32(t4b) VPAD32(t4c) VPAD32(t4d) VPAD32(t4e) VPAD8(t4f)
    virtual void SetText(const char* text) = 0; // +0x778 (slot 239)
    VPAD1(t7_240)
    virtual void GetTextW(wchar_t* buf, int bufLen) = 0; // +0x788 (slot 241)
    virtual void GetTextA(char* buf, int bufLen) = 0; // +0x790 (slot 242)
    virtual int GetTextLength() = 0; // +0x798 (slot 243)
    // slots 244..308 (65 slots)
    VPAD32(t8a) VPAD32(t8b) VPAD1(t8c)
    virtual void MeasureLineRui(int startIdx, int endIdx, wchar_t ruiFont, int fontSize, int* outW, int* outH) = 0; // +0x9a8 (slot 309)
    VPAD1(t9_310) VPAD1(t9_311)
    virtual bool GetSelectedRange(int& cx0, int& cx1) = 0; // +0x9c0 (slot 312)
    virtual void CursorToPixelSpace(int cursorPos, int& cx, int& cy) = 0; // +0x9c8 (slot 313)
    virtual int PixelToCursorSpace(int cx, int cy) = 0; // +0x9d0 (slot 314)
    virtual int GetLineStartForCursor(int cursorPos) = 0; // +0x9d8 (slot 315)

    u8 m_pad008[0x318];
    char m_szAllowChars[0x80];       // +0x320
    char m_szDenyChars[0x80];        // +0x3a0
    bool m_bAllowNonAscii;           // +0x420
    u8 m_pad421[7];
    UtlVecWchar m_TextStream;        // +0x428
    UtlVecWchar m_UndoTextStream;    // +0x448
    UtlVecInt m_LineBreaks;          // +0x468
    int m_iCursorPos;                // +0x488
    bool m_bCursorIsAtEnd;           // +0x48c
    bool m_bPutCursorAtEnd;          // +0x48d
    u8 m_pad48e[2];
    int m_iUndoCursorPos;            // +0x490
    bool m_bBlink;                   // +0x494
    u8 m_pad495;
    bool m_bEditable;                // +0x496
    bool m_bMouseSelection;          // +0x497
    u8 m_pad498[4];
    int m_iBlinkTime;                // +0x49c
    int m_iBlinkRate;                // +0x4a0
    int m_iSelect[2];                // +0x4a4
    int m_iStartX;                   // +0x4ac
    u8 m_pad4b0[8];
    int m_hFont;                     // +0x4b8
    u8 m_pad4bc[4];
    wchar_t m_wRuiFont;              // +0x4c0
    u8 m_pad4c2[6];
    int m_iRuiFontSize;              // +0x4c8
    int m_iMinFontSize;              // +0x4cc
    bool m_bSendNewLines;            // +0x4d0
    bool m_bMultiline;               // +0x4d1
    bool m_bVerticalScrollbar;       // +0x4d2
    u8 m_pad4d3[5];
    void* m_pVertScrollBar;          // +0x4d8
    int m_CursorColor;               // +0x4e0
    u8 m_pad4e4[0x1c];
    int m_iCurrentStartIndex;        // +0x500
    bool m_bHorizScrollingAllowed;   // +0x504
    u8 m_pad505[0x0b];
    int m_iRecalculateWidth;         // +0x510
    u8 m_pad514[4];
    double m_flLastDenySoundTime;    // +0x518
    u8 m_pad520[8];
    int m_iCurrentStartLine;         // +0x528
    u8 m_pad52c[4];
    wchar_t m_szComposition[256];    // +0x530
    IEditMenuOd* m_pEditMenu;        // +0x730
    u8 m_pad738[8];
    int m_iExtraWidth;               // +0x740
    u8 m_pad744[0x18];
    u8 m_bWrap : 1;                  // +0x75c
    u8 m_pad75d[3];
    int m_iMaxCharCount;             // +0x760
    u8 m_pad764[4];
};

static_assert(sizeof(TextEntry) == 0x768, "TextEntry size");

} // namespace vgui

extern "C" {
extern vgui::ILocalizeOd* g_pVGuiLocalizeOd;
extern vgui::ConVarRefOd g_cvCursorWidthOd;

void* Vgui_Alloc(s64 size);
vgui::TextEntry* TextEntry_CtorExt(void* mem, void* parent, const char* name);
vgui::IInputOd* Vgui_Input();
vgui::ISurfaceVtbl* Vgui_Surface();
vgui::ISystemOd* Vgui_System();
void Vgui_NoopExt();
void* Vgui_VFormatExt(void* a, int b, void* c, va_list args);
int Panel_GetWideExt(vgui::TextEntry* self);
int Panel_GetTallExt(vgui::TextEntry* self);
void Panel_ScreenToLocalExt(vgui::TextEntry* self, int& x, int& y);
int Panel_CanStartDraggingExt(vgui::TextEntry* self);
bool Panel_RequestInfoExt(vgui::TextEntry* self, void* outputData);
int UtlVecInt_CountExt(vgui::UtlVecInt* v);
int* UtlVecInt_ElementExt(vgui::UtlVecInt* v, int i);
int UtlVecPtr_CountExt(vgui::UtlVecPtr* v);
void** UtlVecPtr_ElementExt(vgui::UtlVecPtr* v, int i);
int UtlVecWchar_CountExt(vgui::UtlVecWchar* v);
wchar_t* UtlVecWchar_BaseExt(vgui::UtlVecWchar* v);
wchar_t* UtlVecWchar_ElementExt(vgui::UtlVecWchar* v, int i);
void UtlVecWchar_ShiftLeftExt(vgui::UtlVecWchar* v, int elem, int num);
void UtlVecWchar_DestructExt(wchar_t* p);
vgui::PanelMessageMapOd* Panel_FindMessageMapExt(const char* name);
vgui::PanelMessageMapOd* Panel_FindDataMapExt(const char* name);
vgui::PanelMessageMapOd* Panel_FindKeyBindMapExt(const char* name);
void TextEntry_StaticInitGuardExt();
const wchar_t* KeyValues_GetWStringExt(void* kv, const char* key, const wchar_t* def);
const char* KeyValues_GetNameExt(void* kv);
void KeyValues_SetWStringExt(void* kv, const char* key, const wchar_t* val);
void KeyValues_SetIntExt(void* kv, const char* key, int val);
int Vgui_StricmpExt(const char* a, const char* b);
int Vgui_AtoiExt(const char* s);
int Vgui_UnicodeToUTF8Ext(int ch, char* dst);
int TextEntry_GetCharWidthExt(int font, wchar_t ch, wchar_t ruiFont, int fontSize);
int Vgui_MaxIntExt(int a, int b);
}

#define TE_MIN(a, b) ((a) < (b) ? (a) : (b))
#define TE_MAX(a, b) ((a) > (b) ? (a) : (b))
#define TE_CLAMP_ZERO(val, hi) (TE_MIN((val), (hi)) < 0 ? 0 : TE_MIN((val), (hi)))

extern "C" {

// @decomp va=0x1404ef270 symbol=TextEntry_CreateFactory status=matched name=TextEntry_CreateFactory subsys=vgui_and_input
vgui::TextEntry* TextEntry_CreateFactory() {
    void* mem = Vgui_Alloc(0x768);
    return mem ? TextEntry_CtorExt(mem, nullptr, nullptr) : nullptr;
}

// @decomp va=0x1404fca50 symbol=TextEntry_IsCursorVisible status=matched name=TextEntry_IsCursorVisible subsys=vgui_and_input
bool TextEntry_IsCursorVisible(vgui::TextEntry* self, void* unused) {
    return !self->IsCursorNone();
}

// @decomp va=0x1404fdde0 symbol=TextEntry_SetWrapAndMaxChars status=matched name=TextEntry_SetWrapAndMaxChars subsys=vgui_and_input
void TextEntry_SetWrapAndMaxChars(vgui::TextEntry* self, bool bWrap, int maxChars) {
    self->m_bWrap = bWrap;
    self->m_iMaxCharCount = maxChars;
}

// @decomp va=0x1404f09b0 symbol=TextEntry_ResetCursorBlink status=matched name=TextEntry_ResetCursorBlink subsys=vgui_and_input
void TextEntry_ResetCursorBlink(vgui::TextEntry* self) {
    self->m_bBlink = false;
    self->m_iBlinkTime = Vgui_System()->GetTimeMillis() + self->m_iBlinkRate;
}

// @decomp va=0x1404fcc10 symbol=TextEntry_SetCompositionString status=matched name=TextEntry_SetCompositionString subsys=vgui_and_input
void TextEntry_SetCompositionString(vgui::TextEntry* self, const wchar_t* src) {
    wcsncpy(self->m_szComposition, src, 255);
    self->m_szComposition[255] = 0;
}

// @decomp va=0x1404fe3a0 symbol=UtlVecWchar_Remove status=matched name=UtlVecWchar_Remove subsys=vgui_and_input
void UtlVecWchar_Remove(vgui::UtlVecWchar* self, int elem) {
    UtlVecWchar_DestructExt(UtlVecWchar_ElementExt(self, elem));
    UtlVecWchar_ShiftLeftExt(self, elem, 1);
    --self->m_Size;
}

// @decomp va=0x1404f5ee0 symbol=TextEntry_CanEdit status=matched name=TextEntry_CanEdit subsys=vgui_and_input
bool TextEntry_CanEdit(vgui::TextEntry* self) {
    return self->m_bEditable && self->IsEditable();
}

// @decomp va=0x1404f46e0 symbol=TextEntry_GetTextPos status=matched name=TextEntry_GetTextPos subsys=vgui_and_input
void TextEntry_GetTextPos(vgui::TextEntry* self, int* x, int* y) {
    *x = self->m_iStartX + 3;
    *y += Vgui_Surface()->GetFontTall(self->m_hFont);
}

// @decomp va=0x1404f7d10 symbol=TextEntry_IsLineBreak status=matched name=TextEntry_IsLineBreak subsys=vgui_and_input
bool TextEntry_IsLineBreak(vgui::TextEntry* self, int index) {
    for (int i = 0; i < UtlVecInt_CountExt(&self->m_LineBreaks); ++i) {
        if (index == *UtlVecInt_ElementExt(&self->m_LineBreaks, i)) {
            return true;
        }
    }
    return false;
}

// @decomp va=0x1404fdd70 symbol=TextEntry_IsAllSelected status=matched name=TextEntry_IsAllSelected subsys=vgui_and_input
bool TextEntry_IsAllSelected(vgui::TextEntry* self) {
    if (self->m_iSelect[0] != 0) {
        return false;
    }
    if (self->m_iSelect[1] != self->GetTextLength()) {
        return false;
    }
    return true;
}

// @decomp va=0x1404f8720 symbol=TextEntry_IsCursorOffRight status=matched name=TextEntry_IsCursorOffRight subsys=vgui_and_input
bool TextEntry_IsCursorOffRight(vgui::TextEntry* self, int cursorPos) {
    int cx, cy;
    self->CursorToPixelSpace(cursorPos, cx, cy);
    int w = Panel_GetWideExt(self) - 1;
    if (w <= 0) {
        return false;
    }
    return cx >= w;
}

// @decomp va=0x1404f8250 symbol=TextEntry_GetStartDrawY status=matched name=TextEntry_GetStartDrawY subsys=vgui_and_input
int TextEntry_GetStartDrawY(vgui::TextEntry* self) {
    if (self->m_bMultiline) {
        return 1;
    }
    int fontTall = Vgui_Surface()->GetFontTall(self->m_hFont);
    int halfTall = Panel_GetTallExt(self) / 2;
    return halfTall - fontTall / 2;
}

// @decomp va=0x1404f0b00 symbol=TextEntry_GetLineStartIndex status=matched name=TextEntry_GetLineStartIndex subsys=vgui_and_input
int TextEntry_GetLineStartIndex(vgui::TextEntry* self, int cursorPos) {
    if (!self->m_bMultiline) {
        return 0;
    }
    int lastBreak = 0;
    for (int i = 0; i < cursorPos; ++i) {
        if (*UtlVecWchar_ElementExt(&self->m_TextStream, i) == '\n') {
            lastBreak = i;
        }
    }
    return lastBreak;
}

// @decomp va=0x1404ee080 symbol=TextEntry_InitMessageMap status=matched name=TextEntry_InitMessageMap subsys=vgui_and_input
void TextEntry_InitMessageMap() {
    static bool s_bInit = false;
    if (s_bInit) {
        return;
    }
    s_bInit = true;
    vgui::PanelMessageMapOd* map = Panel_FindMessageMapExt("TextEntry");
    map->m_pFn30 = (void*)&TextEntry_StaticInitGuardExt;
    if (map && "Panel" && "Panel"[0]) {
        map->m_pBase28 = Panel_FindMessageMapExt("Panel");
    }
}

// @decomp va=0x1404ee170 symbol=TextEntry_InitDataMap status=matched name=TextEntry_InitDataMap subsys=vgui_and_input
void TextEntry_InitDataMap() {
    static bool s_bInit = false;
    if (s_bInit) {
        return;
    }
    s_bInit = true;
    vgui::PanelMessageMapOd* map = Panel_FindDataMapExt("TextEntry");
    map->m_pBase28 = (vgui::PanelMessageMapOd*)&TextEntry_StaticInitGuardExt;
    if (map && "Panel" && "Panel"[0]) {
        map->m_pBase20 = Panel_FindDataMapExt("Panel");
    }
}

// @decomp va=0x1404ee210 symbol=TextEntry_InitKeyBindMap status=matched name=TextEntry_InitKeyBindMap subsys=vgui_and_input
void TextEntry_InitKeyBindMap() {
    static bool s_bInit = false;
    if (s_bInit) {
        return;
    }
    s_bInit = true;
    vgui::PanelMessageMapOd* map = Panel_FindKeyBindMapExt("TextEntry");
    map->m_pFn70 = (void*)&TextEntry_StaticInitGuardExt;
    if (map && "Panel" && "Panel"[0]) {
        map->m_pBase28 = Panel_FindKeyBindMapExt("Panel");
    }
}

// @decomp va=0x1404f8d40 symbol=TextEntry_GetCurrentLineEnd status=matched name=TextEntry_GetCurrentLineEnd subsys=vgui_and_input
int TextEntry_GetCurrentLineEnd(vgui::TextEntry* self) {
    for (int i = 0; i < UtlVecInt_CountExt(&self->m_LineBreaks) - 1; ++i) {
        if (self->m_iCursorPos <= *UtlVecInt_ElementExt(&self->m_LineBreaks, i)) {
            return *UtlVecInt_ElementExt(&self->m_LineBreaks, i);
        }
    }
    return UtlVecWchar_CountExt(&self->m_TextStream);
}

// @decomp va=0x1404fd8b0 symbol=TextEntry_IsDroppable status=matched name=TextEntry_IsDroppable subsys=vgui_and_input
bool TextEntry_IsDroppable(vgui::TextEntry* self, vgui::UtlVecPtr* msglist) {
    if (UtlVecPtr_CountExt(msglist) != 1) {
        return false;
    }
    if (!self->IsEditable()) {
        return false;
    }
    void* data = *UtlVecPtr_ElementExt(msglist, 0);
    const wchar_t* text = KeyValues_GetWStringExt(data, "text", L"");
    if (!text || !text[0]) {
        return false;
    }
    return true;
}

// @decomp va=0x1404f9fb0 symbol=TextEntry_GetSelectedRange status=matched name=TextEntry_GetSelectedRange subsys=vgui_and_input
bool TextEntry_GetSelectedRange(vgui::TextEntry* self, int* cx0, int* cx1) {
    if (self->m_iSelect[0] == -1) {
        return false;
    }
    *cx0 = self->m_iSelect[0];
    *cx1 = self->m_iSelect[1];
    if (*cx1 < *cx0) {
        int temp = *cx0;
        *cx0 = *cx1;
        *cx1 = temp;
    }
    return true;
}

// @decomp va=0x1404f7f80 symbol=TextEntry_GetCursorLine status=matched name=TextEntry_GetCursorLine subsys=vgui_and_input
int TextEntry_GetCursorLine(vgui::TextEntry* self) {
    int line;
    for (line = 0; line < UtlVecInt_CountExt(&self->m_LineBreaks); ++line) {
        if (self->m_iCursorPos < *UtlVecInt_ElementExt(&self->m_LineBreaks, line)) {
            break;
        }
    }
    if (self->m_bPutCursorAtEnd && self->m_iCursorPos != UtlVecWchar_CountExt(&self->m_TextStream)) {
        --line;
    }
    return line;
}

// @decomp va=0x1404fc680 symbol=TextEntry_SelectAllText status=matched name=TextEntry_SelectAllText subsys=vgui_and_input
void TextEntry_SelectAllText(vgui::TextEntry* self, bool bResetCursor) {
    if (UtlVecWchar_CountExt(&self->m_TextStream) == 0) {
        self->m_iSelect[0] = -1;
    } else {
        self->m_iSelect[0] = 0;
    }
    self->m_iSelect[1] = UtlVecWchar_CountExt(&self->m_TextStream);
    if (bResetCursor) {
        self->m_iCursorPos = self->m_iSelect[1];
    }
}

// @decomp va=0x1404f8bf0 symbol=TextEntry_GetCurrentLineStart status=matched name=TextEntry_GetCurrentLineStart subsys=vgui_and_input
int TextEntry_GetCurrentLineStart(vgui::TextEntry* self) {
    if (!self->m_bMultiline) {
        return self->m_iCurrentStartIndex;
    }
    for (int i = 0; i < UtlVecInt_CountExt(&self->m_LineBreaks); ++i) {
        if (self->m_iCursorPos <= *UtlVecInt_ElementExt(&self->m_LineBreaks, i)) {
            if (i == 0) {
                return 0;
            } else {
                return *UtlVecInt_ElementExt(&self->m_LineBreaks, i - 1) + 1;
            }
        }
    }
    return 0;
}

// @decomp va=0x1404f0a40 symbol=TextEntry_GetCharWidth status=matched name=TextEntry_GetCharWidth subsys=vgui_and_input
int TextEntry_GetCharWidth(int font, wchar_t ch, wchar_t ruiFont, int fontSize) {
    int w, h;
    char utf8[8];
    u8 glyphBuf[8];
    int len = Vgui_UnicodeToUTF8Ext(ch, utf8);
    utf8[len] = 0;
    Vgui_Surface()->DecodeGlyph(utf8, glyphBuf, 8);
    Vgui_Surface()->GetTextSizeRui(ruiFont, glyphBuf, fontSize, false, &w, &h);
    return w;
}

// @decomp va=0x1404f9800 symbol=TextEntry_RecalculateStartLine status=matched name=TextEntry_RecalculateStartLine subsys=vgui_and_input
void TextEntry_RecalculateStartLine(vgui::TextEntry* self) {
    if (self->m_iCursorPos == UtlVecWchar_CountExt(&self->m_TextStream)) {
        self->m_iCurrentStartLine = UtlVecInt_CountExt(&self->m_LineBreaks) - 2;
    } else {
        self->m_iCurrentStartLine = 0;
        while (self->m_iCursorPos > *UtlVecInt_ElementExt(&self->m_LineBreaks, self->m_iCurrentStartLine)) {
            ++self->m_iCurrentStartLine;
        }
        --self->m_iCurrentStartLine;
    }
}

// @decomp va=0x1404f8de0 symbol=TextEntry_IsCharAllowed status=matched name=TextEntry_IsCharAllowed subsys=vgui_and_input
bool TextEntry_IsCharAllowed(vgui::TextEntry* self, wchar_t ch) {
    int i = 0;
    while (self->m_szDenyChars[i]) {
        if (ch == (wchar_t)self->m_szDenyChars[i]) {
            return false;
        }
        ++i;
    }
    if (!self->m_szAllowChars[0]) {
        return true;
    }
    i = 0;
    while (self->m_szAllowChars[i]) {
        if (ch == (wchar_t)self->m_szAllowChars[i]) {
            return true;
        }
        ++i;
    }
    return false;
}

// @decomp va=0x1404f2c30 symbol=TextEntry_CheckLineWidth status=matched name=TextEntry_CheckLineWidth subsys=vgui_and_input
bool TextEntry_CheckLineWidth(vgui::TextEntry* self, int font, int* outIdx) {
    *outIdx = -1;
    int width = 3;
    for (int i = 0; i < UtlVecWchar_CountExt(&self->m_TextStream); ++i) {
        width += TextEntry_GetCharWidthExt(
            font,
            *UtlVecWchar_ElementExt(&self->m_TextStream, i),
            self->m_wRuiFont,
            self->m_iRuiFontSize);
        if (width > self->m_iRecalculateWidth) {
            *outIdx = i;
            return true;
        }
    }
    return false;
}

// @decomp va=0x1404fd7e0 symbol=TextEntry_GetDropContextMenu status=matched name=vgui::TextEntry::GetDropContextMenu subsys=vgui_and_input
bool TextEntry_GetDropContextMenu(vgui::TextEntry* self, vgui::IMenuOd* menu, void* msglist) {
    menu->AddMenuItem("replace", "#TextEntry_ReplaceText", "replace", self, nullptr);
    menu->AddMenuItem("append", "#TextEntry_AppendText", "append", self, nullptr);
    menu->AddMenuItem("prepend", "#TextEntry_PrependText", "prepend", self, nullptr);
    return true;
}

// @decomp va=0x1404fb370 symbol=TextEntry_GetTextW status=matched name=TextEntry_GetTextW subsys=vgui_and_input
void TextEntry_GetTextW(vgui::TextEntry* self, wchar_t* buf, s64 bufLenInBytes) {
    s64 count = UtlVecWchar_CountExt(&self->m_TextStream);
    if (UtlVecWchar_CountExt(&self->m_TextStream)) {
        s64 copyLen = TE_MIN(count, (bufLenInBytes / 2) - 1);
        wcsncpy(buf, UtlVecWchar_BaseExt(&self->m_TextStream), copyLen);
        buf[copyLen] = 0;
    } else {
        buf[0] = 0;
    }
}

// @decomp va=0x1404f7860 symbol=TextEntry_CanStartDragging status=matched name=TextEntry_CanStartDragging subsys=vgui_and_input
int TextEntry_CanStartDragging(vgui::TextEntry* self) {
    if (Vgui_Input()->IsMouseDown(0x6c)) {
        int x, y;
        Vgui_Input()->GetCursorPos(x, y);
        Panel_ScreenToLocalExt(self, x, y);
        int cursorPos = self->PixelToCursorSpace(x, y);
        int cx0, cx1;
        bool hasSelection = self->GetSelectedRange(cx0, cx1);
        if (hasSelection && cursorPos >= cx0 && cursorPos < cx1) {
            return Panel_CanStartDraggingExt(self);
        }
        return 0;
    }
    return Panel_CanStartDraggingExt(self);
}

// @decomp va=0x1404fb980 symbol=TextEntry_RequestInfo status=matched name=TextEntry_RequestInfo subsys=vgui_and_input
bool TextEntry_RequestInfo(vgui::TextEntry* self, void* outputData) {
    if (!Vgui_StricmpExt(KeyValues_GetNameExt(outputData), "GetText")) {
        wchar_t wbuf[256];
        self->GetTextW(wbuf, 255);
        KeyValues_SetWStringExt(outputData, "text", wbuf);
        return true;
    } else if (!Vgui_StricmpExt(KeyValues_GetNameExt(outputData), "GetState")) {
        char buf[64];
        self->GetTextA(buf, 64);
        KeyValues_SetIntExt(outputData, "state", Vgui_AtoiExt(buf));
        return true;
    }
    return Panel_RequestInfoExt(self, outputData);
}

// @decomp va=0x1404f2b20 symbol=TextEntry_DrawCursor status=matched name=TextEntry_DrawCursor subsys=vgui_and_input
bool TextEntry_DrawCursor(vgui::TextEntry* self) {
    if (!self->m_bBlink) {
        int cx, cy;
        self->CursorToPixelSpace(self->m_iCursorPos, cx, cy);
        Vgui_Surface()->DrawSetColor(self->m_CursorColor);
        int fontTall = Vgui_Surface()->GetFontTall(self->m_hFont);
        Vgui_Surface()->DrawFilledRect(cx, cy, cx + g_cvCursorWidthOd.GetInt(), cy + fontTall);
        return true;
    }
    return false;
}

// @decomp va=0x1404f25e0 symbol=TextEntry_InsertRangeNode status=matched name=TextEntry_InsertRangeNode subsys=vgui_and_input
void TextEntry_InsertRangeNode(
    int minPos, int maxPos, int pos, int tag,
    int idx, vgui::TextRangeNodeOd* nodes, vgui::TextRangeNodeOd** pHead) {
    if (pos < 0) {
        return;
    }
    if (pos < minPos) {
        pos = minPos;
    }
    if (pos > maxPos) {
        pos = maxPos;
    }
    nodes[idx].m_iPos = pos;
    nodes[idx].m_iTag = tag;
    vgui::TextRangeNodeOd* cur = *pHead;
    vgui::TextRangeNodeOd* prev = nullptr;
    while (cur && cur->m_iPos <= pos) {
        prev = cur;
        cur = cur->m_pNext;
    }
    nodes[idx].m_pNext = cur;
    if (prev) {
        prev->m_pNext = &nodes[idx];
    } else {
        *pHead = &nodes[idx];
    }
}

// @decomp va=0x1404fb450 symbol=TextEntry_GetTextRangeW status=matched name=TextEntry_GetTextRangeW subsys=vgui_and_input
void TextEntry_GetTextRangeW(vgui::TextEntry* self, wchar_t* buf, int start, int count) {
    int len = UtlVecWchar_CountExt(&self->m_TextStream);
    int copyCount = TE_CLAMP_ZERO(count, len - start);
    wcsncpy(buf, self->m_TextStream.Base() + TE_CLAMP_ZERO(len, start), copyCount);
    buf[copyCount] = 0;
}

// @decomp va=0x1404fb5a0 symbol=TextEntry_GetTextRangeA status=matched name=TextEntry_GetTextRangeA subsys=vgui_and_input
void TextEntry_GetTextRangeA(vgui::TextEntry* self, char* buf, int start, int count) {
    int len = UtlVecWchar_CountExt(&self->m_TextStream);
    int copyCount = TE_CLAMP_ZERO(count, len - start);
    g_pVGuiLocalizeOd->ConvertUnicodeToANSI(
        self->m_TextStream.Base() + TE_CLAMP_ZERO(len, start),
        buf,
        copyCount + 1);
    buf[copyCount] = 0;
}

} // extern "C"
