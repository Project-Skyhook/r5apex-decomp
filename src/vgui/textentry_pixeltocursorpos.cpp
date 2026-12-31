// @decomp-remove-flags /O2 /Ob2 /Oi /Ot /GL /fp:fast
// @decomp-flags /Od /Ob1
// Source Engine: vgui::TextEntry::PixelToCursorPos hit-testing for text caret placement.

#include <intrin.h>
#include "tier0/platform.h"

struct ConVar
{
    u8 pad0[0x48];
    ConVar* parent;
    u8 pad50[0x1c];
    int value;
};

struct ICommandLine
{
    virtual void S00(); virtual void S01(); virtual void S02(); virtual void S03();
    virtual void S04(); virtual void S05(); virtual void S06(); virtual void S07();
    virtual void S08(); virtual void S09(); virtual void S10();
    virtual int FindParm(const char* name); // 0x58 (11)
};

struct ISurface
{
    virtual void S00(); virtual void S01(); virtual void S02(); virtual void S03();
    virtual void S04(); virtual void S05(); virtual void S06(); virtual void S07();
    virtual void S08(); virtual void S09(); virtual void S10(); virtual void S11();
    virtual void S12(); virtual void S13(); virtual void S14(); virtual void S15();
    virtual void S16(); virtual void S17(); virtual void S18(); virtual void S19();
    virtual void S20(); virtual void S21(); virtual void S22(); virtual void S23();
    virtual void S24(); virtual void S25(); virtual void S26(); virtual void S27();
    virtual void S28(); virtual void S29(); virtual void S30(); virtual void S31();
    virtual void S32(); virtual void S33(); virtual void S34(); virtual void S35();
    virtual void S36(); virtual void S37(); virtual void S38(); virtual void S39();
    virtual void S40(); virtual void S41(); virtual void S42(); virtual void S43();
    virtual void S44(); virtual void S45(); virtual void S46(); virtual void S47();
    virtual void S48(); virtual void S49(); virtual void S50(); virtual void S51();
    virtual void S52(); virtual void S53();
    virtual void GetScreenSize(int& wide, int& tall);                                           // 0x1b0 (54)
    virtual void S55(); virtual void S56(); virtual void S57(); virtual void S58();
    virtual void S59(); virtual void S60(); virtual void S61(); virtual void S62();
    virtual void S63(); virtual void S64(); virtual void S65(); virtual void S66();
    virtual void S67(); virtual void S68(); virtual void S69(); virtual void S70();
    virtual void S71(); virtual void S72(); virtual void S73(); virtual void S74();
    virtual void S75(); virtual void S76(); virtual void S77(); virtual void S78();
    virtual void S79(); virtual void S80(); virtual void S81(); virtual void S82();
    virtual void S83(); virtual void S84(); virtual void S85(); virtual void S86();
    virtual void S87();
    virtual int GetFontTall(u32 font);                                                          // 0x2c0 (88)
    virtual void S89(); virtual void S90(); virtual void S91(); virtual void S92();
    virtual void S93(); virtual void S94();
    virtual void GetTextSize(u16 font, const char* text, int fontSize, bool b, int& wide, int& tall); // 0x2f8 (95)
    virtual void S96(); virtual void S97(); virtual void S98(); virtual void S99();
    virtual void S100(); virtual void S101(); virtual void S102(); virtual void S103();
    virtual void S104(); virtual void S105(); virtual void S106(); virtual void S107();
    virtual void S108(); virtual void S109(); virtual void S110(); virtual void S111();
    virtual void S112(); virtual void S113(); virtual void S114(); virtual void S115();
    virtual void S116(); virtual void S117(); virtual void S118(); virtual void S119();
    virtual void S120(); virtual void S121(); virtual void S122(); virtual void S123();
    virtual void S124(); virtual void S125(); virtual void S126(); virtual void S127();
    virtual void S128(); virtual void S129(); virtual void S130(); virtual void S131();
    virtual void S132(); virtual void S133(); virtual void S134(); virtual void S135();
    virtual void S136(); virtual void S137(); virtual void S138(); virtual void S139();
    virtual void S140(); virtual void S141(); virtual void S142(); virtual void S143();
    virtual void S144(); virtual void S145(); virtual void S146(); virtual void S147();
    virtual void S148(); virtual void S149(); virtual void S150(); virtual void S151();
    virtual void S152(); virtual void S153(); virtual void S154(); virtual void S155();
    virtual void S156(); virtual void S157();
    virtual void ConvertUnicodeToANSI(const u16* unicode, char* ansi, int bufSize);             // 0x4f0 (158)
    virtual void S159(); virtual void S160(); virtual void S161();
    virtual u16 GetRuiFont(u32 font);                                                           // 0x510 (162)
};

struct UtlVecWchar
{
    u8 pad0[0x28];
};

struct UtlVecInt
{
    u8 pad0[0x20];
};

struct TextEntryVTable
{
    u8 pad000[0x9e8];
    void (*CursorToPixelSpace)(void*, int, int&, int&, int&, int&); // 0x9e8
    void (*MoveToNextLine)(void*, int&, int&);                      // 0x9f0
    int (*GetTextStartY)(void*);                                    // 0x9f8
    u8 pada00[0x18];
    int (*GetStartDrawIndex)(void*, int&);                          // 0xa18
};

struct TextEntry
{
    TextEntryVTable* vtable;        // 0x000
    u8 pad008[0x420];
    UtlVecWchar m_TextStream;       // 0x428
    u8 pad450[0x18];
    UtlVecInt m_LineBreaks;         // 0x468
    int m_iCursorPos;               // 0x488
    u8 pad48c[0x1];
    bool m_bSelectMode;             // 0x48d
    u8 pad48e[0x7];
    bool m_bHideText;               // 0x495
    u8 pad496[0x16];
    int m_iPixelStartX;             // 0x4ac
    u8 pad4b0[0x8];
    u32 m_hFont;                    // 0x4b8
    u8 pad4bc[0x4];
    u16 m_hRuiFont;                 // 0x4c0
    u8 pad4c2[0x6];
    int m_iRuiFontTall;             // 0x4c8
    int m_iRuiTracking;             // 0x4cc
};

extern "C" ConVar g_RuiTextEntry_141F0A8D0;
static FORCEINLINE bool ConVar_GetBool(const ConVar* cv)
{
    int value = cv->parent->value;
    return value != 0;
}
static FORCEINLINE float ScaleFontHeightForScreen(int fontTall, int screenHeight)
{
    return static_cast<float>(fontTall) * static_cast<float>(screenHeight) / 1080.0f;
}
extern "C" ISurface* GetSurface_1401FD8E0();
extern "C" ICommandLine* GetCommandLine_14045D320();
extern "C" void Panel_GetSize_1404C38E0(TextEntry* self, int& wide, int& tall);
extern "C" int Panel_GetWide_1404C8C90(TextEntry* self);
extern "C" int Clamp_1401BF650(int* val, const int* lo, const int* hi);
extern "C" int UtlVecInt_Count_1401E9530(void* vec);
extern "C" int* UtlVecInt_Elem_1401E9520(void* vec, int idx);
extern "C" u16* UtlVecWchar_Elem_1403A6AE0(void* vec, int idx);
extern "C" int GetCharWidth_1404F0A40(u32 font, u16 ch, u16 ruiFont, int ruiFontTall);
extern "C" int Max_1401F8FA0(int a, int b);

// @decomp va=0x1404f1570 symbol=TextEntry_PixelToCursorPos_1404F1570 status=cleaned name=CVmtTextEntry::PixelToCursorPos subsys=vgui_and_input
extern "C" DECOMP_NOINLINE int TextEntry_PixelToCursorPos_1404F1570(TextEntry* self, int x, int y)
{
    int wide, tall;
    Panel_GetSize_1404C38E0(self, wide, tall);

    int maxX = wide + 100;
    int zeroX = 0;
    x = Clamp_1401BF650(&x, &zeroX, &maxX);

    int zeroY = 0;
    y = Clamp_1401BF650(&y, &zeroY, &tall);

    self->m_bSelectMode = false;

    int fontTall = GetSurface_1401FD8E0()->GetFontTall(self->m_hFont);
    int startY = self->vtable->GetTextStartY(self);
    int drawX = 3;
    int drawY = startY;
    self->m_iPixelStartX = 0;

    int lineBreakIndex = 0;
    int startIndex = self->vtable->GetStartDrawIndex(self, lineBreakIndex);
    bool bPastCursor = false;

    if (!GetCommandLine_14045D320()->FindParm("-tools") && ConVar_GetBool(&g_RuiTextEntry_141F0A8D0))
    {
        if (self->m_hRuiFont == 0)
        {
            self->m_hRuiFont = GetSurface_1401FD8E0()->GetRuiFont(self->m_hFont);
            self->m_iRuiFontTall = fontTall;
        }

        int scrW, scrH;
        GetSurface_1401FD8E0()->GetScreenSize(scrW, scrH);
        alignas(8) float scale = ScaleFontHeightForScreen(self->m_iRuiFontTall, scrH);
        int rounded = _mm_cvtss_si32(_mm_set_ss(scale));
        int fontSize = Max_1401F8FA0(rounded, self->m_iRuiTracking);

        int cx = 0, cy = 0, dummyX = 0, dummyY = 0;
        self->vtable->CursorToPixelSpace(self, self->m_iCursorPos, cx, cy, dummyX, dummyY);
        int line = (y + cy - startY) / fontTall;
        if (line < 0)
            return 0;

        if (line > UtlVecInt_Count_1401E9530(&self->m_LineBreaks))
            return UtlVecInt_Count_1401E9530(&self->m_TextStream);

        int lineStart;
        if (line == 0 || UtlVecInt_Count_1401E9530(&self->m_LineBreaks) == 0)
            lineStart = 0;
        else
            lineStart = *UtlVecInt_Elem_1401E9520(&self->m_LineBreaks, line - 1);

        int lineEnd;
        if (line < UtlVecInt_Count_1401E9530(&self->m_LineBreaks) - 1)
            lineEnd = *UtlVecInt_Elem_1401E9520(&self->m_LineBreaks, line);
        else
            lineEnd = UtlVecInt_Count_1401E9530(&self->m_TextStream);

        if (lineStart > lineEnd)
            return lineEnd;

        u16 wbuf[0x800];
        char buf[0x800];
        int i;
        for (i = lineStart; i < lineEnd; ++i)
        {
            u16 ch = *UtlVecWchar_Elem_1403A6AE0(&self->m_TextStream, i);
            if (self->m_bHideText)
                ch = '*';
            wbuf[i - lineStart] = ch;
            wbuf[i - lineStart + 1] = 0;
            GetSurface_1401FD8E0()->ConvertUnicodeToANSI(wbuf, buf, 0x400);
            int tw, th;
            GetSurface_1401FD8E0()->GetTextSize(self->m_hRuiFont, buf, fontSize, false, tw, th);
            if (tw + cx > x)
                break;
        }
        return i;
    }

    int i;
    for (i = startIndex; i < UtlVecInt_Count_1401E9530(&self->m_TextStream); ++i)
    {
        u16 ch = *UtlVecWchar_Elem_1403A6AE0(&self->m_TextStream, i);
        if (self->m_bHideText)
            ch = '*';

        if (*UtlVecInt_Elem_1401E9520(&self->m_LineBreaks, lineBreakIndex) == i)
        {
            self->vtable->MoveToNextLine(self, drawX, drawY);
            ++lineBreakIndex;
            if (bPastCursor)
            {
                self->m_bSelectMode = true;
                return i;
            }
        }

        if (y < startY)
        {
            bPastCursor = true;
            self->m_bSelectMode = true;
        }
        else if (y >= drawY && y < drawY + fontTall + 1)
        {
            bPastCursor = true;
        }

        int charWidth = GetCharWidth_1404F0A40(self->m_hFont, ch, self->m_hRuiFont, self->m_iRuiFontTall);
        if (bPastCursor)
        {
            if (x > Panel_GetWide_1404C8C90(self))
            {
            }
            else if (x < self->m_iPixelStartX + 3 || y < startY)
            {
                return i;
            }

            if (x >= drawX && x < drawX + charWidth)
            {
                if (static_cast<double>(x) < static_cast<double>(drawX) + static_cast<double>(charWidth) * 0.5)
                    return i;
                else
                    return i + 1;
            }
        }

        drawX += charWidth;
    }

    return i;
}
