// @decomp-remove-flags /O2 /Ot /GL /fp:fast
// @decomp-flags /Od /fp:precise
// Source Engine VGUI: TextEntry::Paint implementation (6,515 B, unoptimized).

#include "tier0/platform.h"
#include <string.h>
#include <intrin.h>

struct Color_TE
{
    u8 r, g, b, a;
};

struct __declspec(align(4)) Vec2_TE
{
    float x, y;
};

struct __declspec(align(16)) Vec4_TE
{
    __m128 v;
};

struct __declspec(align(16)) DrawTextInfo_TE
{
    __m128 color;       // +0x00
    u8 pad10[0x30];
    __m128 rect;        // +0x40
    Vec2_TE pos;        // +0x50
    float fontSize;     // +0x58
    float maxWidth;     // +0x5c
    u8 pad60[0x04];
    u8 flag64;          // +0x64
    u8 pad65[0x01];
    u16 fontHandle;     // +0x66
    u8 pad68[0x18];
};

struct SelInfo_TE
{
    s32 start;
    s32 count;
    s32 flag;
};

struct TextEntry_TE;

struct TextEntryVtbl_TE
{
    u8 pad00[0x48];
    void (__fastcall *GetClipRect)(TextEntry_TE* self, s32* x0, s32* y0, s32* x1, s32* y1); // +0x48
    u8 pad50[0x1a8];
    bool (__fastcall *IsEnabled)(TextEntry_TE* self);        // +0x1f8
    u8 pad200[0x30];
    bool (__fastcall *HasFocus)(TextEntry_TE* self);         // +0x230
    u8 pad238[0x6b8];
    bool (__fastcall *IsEditable)(TextEntry_TE* self);       // +0x8f0
    u8 pad8f8[0x98];
    s32 (__fastcall *DrawChar)(TextEntry_TE* self, u16 ch, u32 font, s32 index, s32 x, s32 y); // +0x990
    void (__fastcall *DrawHighlight)(TextEntry_TE* self, s32 x, s32 y, s32 start, s32 end, s32 a5, s32 a6, const s32* a7, s32 a8, u16 a9, s32 a10, u32 a11, u32 a12); // +0x998
    u8 pad9a0[0x10];
    void (__fastcall *DrawCursor)(TextEntry_TE* self);       // +0x9b0
    u8 pad9b8[0x08];
    void (__fastcall *GetSelectionRange)(TextEntry_TE* self, s32* start, s32* end); // +0x9c0
    u8 pad9c8[0x20];
    void (__fastcall *GetCharBounds)(TextEntry_TE* self, s32 pos, s32* out1, s32* out2, s32* out3, s32* out4); // +0x9e8
    void (__fastcall *DrawIME)(TextEntry_TE* self, s32* x, s32* y); // +0x9f0
    s32 (__fastcall *GetStartDrawPos)(TextEntry_TE* self);   // +0x9f8
    u8 pada00[0x18];
    s32 (__fastcall *GetDrawStartIndex)(TextEntry_TE* self, s32* imeIdx); // +0xa18
};

struct TextEntry_TE
{
    TextEntryVtbl_TE* vtbl;
    u8 pad08[0x418];
    u8 m_bUseRuiFont;           // +0x420
    u8 pad421[0x07];
    u8 m_TextStream[0x40];      // +0x428
    u8 m_WordStarts[0x20];      // +0x468
    s32 m_iCursorPos;           // +0x488
    u8 pad48c[0x08];
    u8 m_bSelectAll;            // +0x494
    u8 m_bConcealText;          // +0x495
    u8 pad496[0x16];
    s32 m_iXStartOffset;        // +0x4ac
    u8 pad4b0[0x08];
    u32 m_hFont;                // +0x4b8
    u32 m_hImeFont;             // +0x4bc
    u16 m_hRuiFont;             // +0x4c0
    u16 m_hRuiFontDisabled;     // +0x4c2
    u16 m_hRuiFontEnabled;      // +0x4c4
    u8 pad4c6[0x02];
    s32 m_iRuiFontSize;         // +0x4c8
    s32 m_iMinRowHeight;        // +0x4cc
    u8 pad4d0[0x01];
    u8 m_bCompositionMode;      // +0x4d1
    u8 pad4d2[0x12];
    Color_TE m_SelectionTextColor; // +0x4e4
    Color_TE m_DisabledFgColor;    // +0x4e8
    Color_TE m_FocusBgColor;       // +0x4ec
    u8 pad4f0[0x14];
    u8 m_bMultiline;            // +0x504
    u8 pad505[0x237];
    u8 m_bImeOnLeft;            // +0x73c
    u8 pad73d[0x03];
    s32 m_iImeBoxWidth;         // +0x740
    u32 m_ImeBoxColor;          // +0x744
    s32 m_iImeFontSize;         // +0x748
    u8 pad74c[0x0d];
    u8 m_bHasFocusSelect;       // +0x759
    s8 m_cSelMin;               // +0x75a
    s8 m_cSelMax;               // +0x75b
    u8 m_bFlags75c : 1;         // +0x75c
    u8 pad75d[0x03];
    u32 m_hSmallFont;           // +0x760
};

struct SurfaceVtbl_TE
{
    u8 pad00[0x68];
    void (__fastcall *DrawSetColor1)(void* self, u32 color); // +0x68
    void (__fastcall *DrawSetColorRGBA)(void* self, s32 r, s32 g, s32 b, s32 a); // +0x70
    u8 pad78[0x08];
    void (__fastcall *DrawFilledRect)(void* self, s32 x0, s32 y0, s32 x1, s32 y1); // +0x80
    u8 pad88[0x28];
    void (__fastcall *DrawSetTextFont)(void* self, u32 font); // +0xb0
    u8 padb8[0x08];
    void (__fastcall *DrawSetTextColor)(void* self, u32 color); // +0xc0
    u8 padc8[0x40];
    void (__fastcall *DrawTextRui)(void* self, const char* name, const char* text, DrawTextInfo_TE* info); // +0x108
    u8 pad110[0xa0];
    void (__fastcall *GetScreenSize)(void* self, s32* w, s32* h); // +0x1b0
    u8 pad1b8[0x108];
    s32 (__fastcall *GetRuiFontSize)(void* self, u32 font); // +0x2c0
    u8 pad2c8[0x38];
    void (__fastcall *GetTextSize)(void* self, u16 font, const char* text, s32 fontSize, u8 bFlag, s32* outW, s32* outH); // +0x300
    u8 pad308[0x208];
    u16 (__fastcall *GetRuiFontHandle)(void* self, u32 font); // +0x510
    u8 pad518[0x18];
    Vec4_TE* (__fastcall *GetColorVec)(void* self, Vec4_TE* out, u32 color); // +0x530
};
struct Surface_TE { SurfaceVtbl_TE* vtbl; };

struct SystemVtbl_TE
{
    u8 pad00[0xf8];
    void (__fastcall *GetImeLanguage)(void* self, char* buf, s32 maxLen); // +0xf8
};
struct System_TE { SystemVtbl_TE* vtbl; };

struct LocalizeVtbl_TE
{
    u8 pad00[0x18];
    bool (__fastcall *IsAsianLanguage)(void* self); // +0x18
};
struct Localize_TE { LocalizeVtbl_TE* vtbl; };

struct CmdLineVtbl_TE
{
    u8 pad00[0x58];
    s32 (__fastcall *FindParm)(void* self, const char* name); // +0x58
};
struct CmdLine_TE { CmdLineVtbl_TE* vtbl; };

struct ConVarData_TE
{
    u8 pad00[0x6c];
    s32 m_nValue;
};
struct ConVarRef_TE
{
    u8 pad00[0x48];
    ConVarData_TE* m_pParent;
    bool GetBool() const
    {
        s32 v = m_pParent->m_nValue;
        return (v != 0);
    }
};

__forceinline float ScaleByScreenH_TE(float val, float screenH)
{
    return (val * screenH) / 1080.0f;
}

__forceinline s32 FastFtoI_TE(float f)
{
    return _mm_cvtss_si32(_mm_set_ss(f));
}

extern "C"
{
    extern ConVarRef_TE g_Root_1f0a8d0; // 0x141f0a8d0

    extern Color_TE* __fastcall Color_Ctor_TE(Color_TE* self); // 0x1401f8f90
    extern Color_TE* __fastcall Color_Assign_TE(Color_TE* dst, const Color_TE* src); // 0x1401e0850
    extern u8* __fastcall Color_Index_TE(Color_TE* self, s32 idx); // 0x14046d080
    extern Surface_TE* __fastcall Surface_TE_Get(); // 0x1401fd8e0
    extern System_TE* __fastcall System_TE_Get(); // 0x1401fd8c0
    extern Localize_TE* __fastcall Localize_TE_Get(); // 0x14039e230
    extern CmdLine_TE* __fastcall CmdLine_TE_Get(); // 0x14045d320
    extern void __fastcall Panel_GetSize_TE(TextEntry_TE* self, s32* w, s32* h); // 0x1404c38e0
    extern void __fastcall Panel_GetPos_TE(TextEntry_TE* self, s32* x, s32* y); // 0x1404c3830
    extern s32 __fastcall Panel_GetAlpha_TE(TextEntry_TE* self); // 0x1404c4c40
    extern Color_TE* __fastcall Panel_GetColor1_TE(TextEntry_TE* self, Color_TE* out); // 0x1404c91c0
    extern Color_TE* __fastcall Panel_GetColor2_TE(TextEntry_TE* self, Color_TE* out); // 0x1404c91d0
    extern s32 __fastcall UtlVec_Count_TE(void* vec); // 0x1401e9530
    extern s32* __fastcall UtlVec_AtI32_TE(void* vec, s32 i); // 0x1401e9520
    extern u16* __fastcall UtlVec_AtU16_TE(void* vec, s32 i); // 0x1403a6ae0
    extern void __fastcall UtlVec_RemoveMultiple_TE(void* vec, s32 idx, s32 count); // 0x1404e1a90
    extern s32 __fastcall Max_I32_TE(s32 a, s32 b); // 0x1401f8fa0
    extern s32 __fastcall Min_I32_TE(s32 a, s32 b); // 0x1402ee260
    extern DrawTextInfo_TE* __fastcall DrawTextInfo_Ctor_TE(DrawTextInfo_TE* self); // 0x140281a30
    extern Vec2_TE* __fastcall Vec2_Ctor_TE(Vec2_TE* self, float x, float y); // 0x1402292b0
    extern Vec4_TE* __fastcall Vec4_Ctor_TE(Vec4_TE* self, float x, float y, float z, float w); // 0x1401f8f60
    extern void* __fastcall Identity_TE(void* p); // 0x1401f8f80
    extern s32 __fastcall GetCharWidth_TE(u32 font, u16 ch, u16 ruiFont, s32 fontSize); // 0x1404f0a40
    extern bool __fastcall TextEntry_HasOverflow_TE(TextEntry_TE* self, u32 font, s32* outLast); // 0x1404f2c30
}

// @decomp va=0x1404f2d00 symbol=TextEntry_PaintBackground_TE status=cleaned name=shared_vfunc_4f2d00 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void TextEntry_PaintBackground_TE(TextEntry_TE* self)
{
    Color_TE bgColor;
    Color_Ctor_TE(&bgColor);

    if (self->vtbl->HasFocus(self))
    {
        Color_Assign_TE(&bgColor, &self->m_FocusBgColor);
    }
    else if (self->vtbl->IsEnabled(self))
    {
        Color_TE tmp;
        Color_Assign_TE(&bgColor, Panel_GetColor1_TE(self, &tmp));
    }
    else
    {
        Color_Assign_TE(&bgColor, &self->m_DisabledFgColor);
    }

    Color_TE savedBg;
    savedBg = bgColor;

    Surface_TE* surf0 = Surface_TE_Get();
    surf0->vtbl->DrawSetColor1(surf0, *(u32*)&bgColor);

    s32 w, h;
    Panel_GetSize_TE(self, &w, &h);
    Surface_TE* surf1 = Surface_TE_Get();
    surf1->vtbl->DrawFilledRect(surf1, 0, 0, w, h);

    if (self->m_hFont == 0)
        return;

    s32 x = self->m_iXStartOffset + 3;
    s32 y = self->vtbl->GetStartDrawPos(self);

    s32 screenW, screenH;
    Surface_TE* surf2 = Surface_TE_Get();
    surf2->vtbl->GetScreenSize(surf2, &screenW, &screenH);

    self->m_iImeBoxWidth = 0;
    s64 langLen = 0;
    char langBuf[10];
    langBuf[0] = 0;
    s32 langTextW = 0;

    Localize_TE* loc = Localize_TE_Get();
    if (loc)
    {
        u16 ruiFont;
        if (loc->vtbl->IsAsianLanguage(loc))
            ruiFont = self->m_hRuiFontEnabled;
        else
            ruiFont = self->m_hRuiFontDisabled;
        self->m_hRuiFont = ruiFont;
    }

    if (self->m_bUseRuiFont)
    {
        System_TE* sys = System_TE_Get();
        sys->vtbl->GetImeLanguage(sys, langBuf, 10);
        if (langBuf[0] != 0 && strcmp(langBuf, "EN") != 0)
        {
            langLen = (s64)strlen(langBuf);

            s32 langTextH;
            Surface_TE* surf3 = Surface_TE_Get();
            surf3->vtbl->GetTextSize(surf3, self->m_hRuiFont, langBuf, (s32)ScaleByScreenH_TE((float)self->m_iImeFontSize, (float)screenH), 0, &langTextW, &langTextH);

            self->m_iImeBoxWidth = langTextW + 8;
            if (self->m_bImeOnLeft)
                x += self->m_iImeBoxWidth;
            w -= self->m_iImeBoxWidth;
        }
    }

    u32 font = self->m_hFont;
    Surface_TE* surf4 = Surface_TE_Get();
    surf4->vtbl->DrawSetTextFont(surf4, font);

    if (self->vtbl->IsEnabled(self))
    {
        Color_TE tmp;
        Color_Assign_TE(&bgColor, Panel_GetColor2_TE(self, &tmp));
    }
    else
    {
        Color_Assign_TE(&bgColor, &self->m_SelectionTextColor);
    }

    Surface_TE* surf5 = Surface_TE_Get();
    surf5->vtbl->DrawSetTextColor(surf5, *(u32*)&bgColor);

    self->m_iXStartOffset = 0;
    s32 imeStart = 0;
    s32 drawStart = self->vtbl->GetDrawStartIndex(self, &imeStart);
    s32 savedY = y;
    s64 origCount = (s64)UtlVec_Count_TE(self->m_TextStream);
    s64 origCursor = (s64)self->m_iCursorPos;

    CmdLine_TE* cmd = CmdLine_TE_Get();
    if (cmd->vtbl->FindParm(cmd, "-tools") == 0 && g_Root_1f0a8d0.GetBool())
    {
        if (self->m_hRuiFont == 0)
        {
            Surface_TE* surf6 = Surface_TE_Get();
            self->m_hRuiFont = surf6->vtbl->GetRuiFontHandle(surf6, font);
            Surface_TE* surf7 = Surface_TE_Get();
            self->m_iRuiFontSize = surf7->vtbl->GetRuiFontSize(surf7, font);
        }

        __declspec(align(8)) float scaledSize = ScaleByScreenH_TE((float)self->m_iRuiFontSize, (float)screenH);
        s32 lineH = Max_I32_TE(FastFtoI_TE(scaledSize), self->m_iMinRowHeight);
        y = (h - lineH) / 2;

        s32 a = 0, b = 0, c = 0, d = 0;
        self->vtbl->GetCharBounds(self, self->m_iCursorPos, &a, &b, &c, &d);

        s32 selStart = -1;
        s32 selEnd = -1;
        self->vtbl->GetSelectionRange(self, &selStart, &selEnd);
        if (self->m_bHasFocusSelect && self->m_bSelectAll)
        {
            selStart = -1;
            selEnd = -1;
        }

        s32 lineStart = 0;
        s32 lineEnd = 0;
        SelInfo_TE selInfo;
        selInfo.start = (s32)self->m_cSelMin;
        selInfo.count = (s32)(self->m_cSelMax - self->m_cSelMin);
        selInfo.flag = 1;

        for (s32 i = 0; i < UtlVec_Count_TE(self->m_WordStarts); ++i)
        {
            lineEnd = Min_I32_TE(*UtlVec_AtI32_TE(self->m_WordStarts, i), UtlVec_Count_TE(self->m_TextStream));

            s32 s0 = selStart;
            s32 s1 = selEnd;
            if (s0 < lineStart && s1 > lineStart)
                s0 = lineStart;
            if (s0 < lineEnd && s1 > lineEnd)
                s1 = lineEnd;

            self->vtbl->DrawHighlight(self, x + a, y + b, lineStart, lineEnd, s0, s1, (const s32*)&selInfo, 1, self->m_hRuiFont, lineH, *(u32*)&bgColor, *(u32*)&savedBg);
            lineStart = lineEnd + 1;
            y += lineH;
        }

        if (self->vtbl->IsEnabled(self) && self->vtbl->IsEditable(self) && self->vtbl->HasFocus(self))
        {
            Surface_TE* surf8 = Surface_TE_Get();
            surf8->vtbl->DrawSetColorRGBA(surf8, 0, 0, 0, 255);
            if (!self->m_bHasFocusSelect)
                self->vtbl->DrawCursor(self);
        }

        if (self->m_bUseRuiFont && langLen > 0)
        {
            y = (h - lineH) / 2;
            w += self->m_iImeBoxWidth;
            if (self->m_bImeOnLeft)
                x = 0;
            else
                x = w - self->m_iImeBoxWidth;

            Surface_TE* surf9 = Surface_TE_Get();
            surf9->vtbl->DrawSetColor1(surf9, self->m_ImeBoxColor);

            Surface_TE* surf10 = Surface_TE_Get();
            surf10->vtbl->DrawFilledRect(surf10, x, 2, x + self->m_iImeBoxWidth - 2, h - 2);

            s32 px, py;
            Panel_GetPos_TE(self, &px, &py);

            s32 cx0, cy0, cx1, cy1;
            self->vtbl->GetClipRect(self, &cx0, &cy0, &cx1, &cy1);

            Color_TE textCol = bgColor;
            *Color_Index_TE(&textCol, 3) = (u8)Panel_GetAlpha_TE(self);

            float fSize = ((float)self->m_iImeFontSize * (float)screenH) / 1080.0f;
            s32 drawX = px + x + (self->m_iImeBoxWidth - langTextW - 2) / 2;
            s32 drawY = (s32)((float)py + ((float)h - fSize) / 2.0f);

            DrawTextInfo_TE info;
            DrawTextInfo_Ctor_TE(&info);
            info.fontHandle = self->m_hRuiFont;
            info.fontSize = fSize;

            Surface_TE* surf11 = Surface_TE_Get();
            Vec4_TE colVec;
            *(Vec4_TE*)&info.color = *surf11->vtbl->GetColorVec(surf11, &colVec, *(u32*)&textCol);

            Vec2_TE posTmp;
            info.pos = *(Vec2_TE*)Identity_TE(Vec2_Ctor_TE(&posTmp, (float)drawX, (float)drawY));

            Vec4_TE rectTmp;
            *(Vec4_TE*)&info.rect = *(Vec4_TE*)Identity_TE(Vec4_Ctor_TE(&rectTmp, (float)cx0, (float)cy0, (float)(cx1 - cx0), (float)(cy1 - cy0)));

            info.maxWidth = 3.402823466e+38f;
            info.flag64 = 0;

            Surface_TE* surf12 = Surface_TE_Get();
            surf12->vtbl->DrawTextRui(surf12, "drawtext_vgui", langBuf, &info);
        }
        return;
    }

    if (!self->m_bCompositionMode && !self->m_bMultiline)
    {
        s32 drawEnd = UtlVec_Count_TE(self->m_TextStream);
        if ((!self->vtbl->HasFocus(self) && self->vtbl->IsEditable(self)) || !self->vtbl->IsEditable(self))
        {
            s32 lastIdx = -1;
            bool overflow = TextEntry_HasOverflow_TE(self, font, &lastIdx);
            if (overflow && !self->vtbl->IsEditable(self) && self->m_bFlags75c && self->m_hSmallFont != 0)
            {
                font = self->m_hSmallFont;
                Surface_TE* surfS = Surface_TE_Get();
                surfS->vtbl->DrawSetTextFont(surfS, font);
                overflow = TextEntry_HasOverflow_TE(self, font, &lastIdx);
            }
            if (overflow)
            {
                s32 dotW = GetCharWidth_TE(font, L'.', self->m_hRuiFont, self->m_iRuiFontSize) * 3;
                while (dotW > 0 && lastIdx >= 0)
                {
                    dotW -= GetCharWidth_TE(font, *UtlVec_AtU16_TE(self->m_TextStream, lastIdx), self->m_hRuiFont, self->m_iRuiFontSize);
                    --lastIdx;
                }
                drawEnd = lastIdx + 1;
            }
            if (UtlVec_Count_TE(self->m_TextStream) - drawEnd < 3 && UtlVec_Count_TE(self->m_TextStream) - drawEnd > 0)
            {
                drawEnd = UtlVec_Count_TE(self->m_TextStream) - 3;
            }
        }

        s32 i;
        for (i = drawStart; i < drawEnd; ++i)
        {
            u16 ch = *UtlVec_AtU16_TE(self->m_TextStream, i);
            if (self->m_bConcealText)
                ch = L'*';
            x += self->vtbl->DrawChar(self, ch, font, i, x, y);
            Surface_TE* surfC = Surface_TE_Get();
            surfC->vtbl->DrawSetTextColor(surfC, *(u32*)&bgColor);
        }

        if (drawEnd < UtlVec_Count_TE(self->m_TextStream))
        {
            x += self->vtbl->DrawChar(self, L'.', font, i, x, y);
            ++i;
            x += self->vtbl->DrawChar(self, L'.', font, i, x, y);
            ++i;
            x += self->vtbl->DrawChar(self, L'.', font, i, x, y);
            ++i;
        }
    }
    else
    {
        for (s32 i = drawStart; i < UtlVec_Count_TE(self->m_TextStream); ++i)
        {
            u16 ch = *UtlVec_AtU16_TE(self->m_TextStream, i);
            if (self->m_bConcealText)
                ch = L'*';
            if (self->m_bCompositionMode && *UtlVec_AtI32_TE(self->m_WordStarts, imeStart) == i)
            {
                self->vtbl->DrawIME(self, &x, &y);
                ++imeStart;
            }
            x += self->vtbl->DrawChar(self, ch, font, i, x, y);
            Surface_TE* surfC = Surface_TE_Get();
            surfC->vtbl->DrawSetTextColor(surfC, *(u32*)&bgColor);
        }
    }

    Surface_TE* surf13 = Surface_TE_Get();
    surf13->vtbl->DrawSetColorRGBA(surf13, 50, 50, 50, 255);

    if (self->vtbl->IsEnabled(self) && self->vtbl->IsEditable(self) && self->vtbl->HasFocus(self))
    {
        Surface_TE* surf14 = Surface_TE_Get();
        surf14->vtbl->DrawSetColorRGBA(surf14, 0, 0, 0, 255);
        self->vtbl->DrawCursor(self);
    }

    s32 curCount = UtlVec_Count_TE(self->m_TextStream);
    s32 added = (s32)((s64)curCount - origCount);
    if (added > 0)
    {
        UtlVec_RemoveMultiple_TE(self->m_TextStream, (s32)origCursor, added);
    }
    self->m_iCursorPos = (s32)origCursor;

    if (self->vtbl->HasFocus(self) && self->m_bUseRuiFont && langLen > 0)
    {
        w += self->m_iImeBoxWidth;
        if (self->m_bImeOnLeft)
            x = 0;
        else
            x = w - self->m_iImeBoxWidth;

        Surface_TE* surf15 = Surface_TE_Get();
        surf15->vtbl->DrawSetColor1(surf15, *(u32*)&bgColor);

        Surface_TE* surf16 = Surface_TE_Get();
        surf16->vtbl->DrawFilledRect(surf16, x, 2, x + self->m_iImeBoxWidth - 2, h - 2);

        *Color_Index_TE(&savedBg, 3) = 255;
        Surface_TE* surf17 = Surface_TE_Get();
        surf17->vtbl->DrawSetTextColor(surf17, *(u32*)&savedBg);

        ++x;
        Surface_TE* surf18 = Surface_TE_Get();
        surf18->vtbl->DrawSetTextFont(surf18, self->m_hImeFont);

        for (s32 i = 0; i < langLen; ++i)
        {
            x += self->vtbl->DrawChar(self, (u16)(s16)langBuf[i], self->m_hImeFont, i, x, savedY);
        }
    }
}
