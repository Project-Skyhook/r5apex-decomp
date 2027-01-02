#include "tier0/pointer_bits.h"
#include "tier0/platform.h"
#include <wchar.h>

namespace HudOptionDraw
{
struct Color { u8 r, g, b, a; };

struct Choice
{
    u8 data[0x48];
};

struct Localize
{
    struct Methods
    {
        void* pad[11];
        const wchar_t* (*Find)(Localize*, const char*);
        void* slot;
        int (*ToUnicode)(Localize*, const char*, wchar_t*, int);
    }* methods;
};

struct IPanel
{
    struct Methods
    {
        u8 pad00[0x60];
        void (*GetSize)(IPanel*, void*, int&, int&);
        u8 pad68[0x30];
        void (*GetAbsPos)(IPanel*, void*, int&, int&);
    }* methods;
};

struct Input
{
    struct Methods
    {
        u8 pad00[0x40];
        void (*GetCursorPos)(Input*, int&, int&);
    }* methods;
};

struct Surface
{
    struct Methods
    {
        u8 pad00[0xb0];
        void (*DrawSetTextFont)(Surface*, int);
        void* padB8;
        void (*DrawSetTextColor)(Surface*, Color);
        void* padC8;
        void (*DrawSetTextPos)(Surface*, int, int);
        u8 padD8[0x18];
        void (*DrawPrintText)(Surface*, const wchar_t*, int);
        u8 padF8[0x20];
        void (*DrawUnicodeChar)(Surface*, wchar_t);
        u8 pad120[0x1c0];
        int (*GetCharacterWidth)(Surface*, int, wchar_t);
        void (*GetTextSize)(Surface*, int, const wchar_t*, int&, int&);
        u8 pad2F0[0x1e8];
        void (*DrawUnicodeString)(Surface*, const wchar_t*);
    }* methods;
};

extern "C" IPanel* Manager_14D40B358;

struct Panel
{
    struct Methods
    {
        void* (*GetHandle)(Panel*);
    }* methods;
    u8 pad08[0x474 - 8];
    int inset;            // +0x474
    int textY;            // +0x478
    u8 pad47c[0x18];
    int hoverMode;        // +0x494
    int font;             // +0x498
    int arrowFont;        // +0x49c
    u8 pad4a0[0x08];
    int selected;         // +0x4a8
    u8 pad4ac[0x34];
    Color hoverColor;       // +0x4e0
    Color normalColor;      // +0x4e4
    u8 pad4e8[0x60];
    Choice* choices;      // +0x548
    u8 pad550[0x10];
    int count;            // +0x560
    FORCEINLINE void GetSize(int& w, int& h)
    {
        auto* m = Manager_14D40B358;
        m->methods->GetSize(m, methods->GetHandle(this), w, h);
    }
    FORCEINLINE void GetAbsPos(int& x, int& y)
    {
        auto* m = Manager_14D40B358;
        m->methods->GetAbsPos(m, methods->GetHandle(this), x, y);
    }
};

extern "C"
{
    extern Localize* Localize_14D40B388;
    extern Surface* Surface_14D40B3B0;
    extern Input* Input_14D40B3B8;

    const char* Text_14047FB40(Choice*);
    wchar_t* CopyText_1411BC214(wchar_t*, const wchar_t*, size_t);
    int State_140944F10(Panel*);
    bool GetSelectionPos_1409454E0(Panel*, int&, int&);
    int VGuiPanel_GetTall_1404C8D40(Panel*);
}

// @decomp va=0x140945b70 symbol=Func_140945B70 status=cleaned name=BaseModHybridButton::DrawOptionText subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void Func_140945B70(Panel* self, Color textColor)
{
    if (self->selected < 0 || self->selected >= self->count)
        return;

    wchar_t text[512];
    Choice* item = &PointerOps::ThroughCarry(self)->choices[self->selected];
    auto* table = Localize_14D40B388->methods;
    const wchar_t* localized = table->Find(Localize_14D40B388, Text_14047FB40(item));
    if (!localized)
    {
        Choice* item2 = &self->choices[self->selected];
        table = Localize_14D40B388->methods;
        table->ToUnicode(Localize_14D40B388, Text_14047FB40(item2), text, sizeof(text));
    }
    else
    {
        CopyText_1411BC214(text, localized, 512);
        text[511] = 0;
    }

    int textLen = static_cast<int>(wcslen(text));
    int tw, th;
    Surface_14D40B3B0->methods->GetTextSize(Surface_14D40B3B0, self->font, text, tw, th);

    int x;
    {
        int panelW, panelH;
        self->GetSize(panelW, panelH);
        x = panelW - self->inset - tw;
    }
    Color leftColor = self->normalColor;
    Color rightColor = leftColor;

    if (State_140944F10(self) == 2 && self->count != 0)
    {
        if (self->hoverMode == 3)
        {
            int cx, cy;
            Input_14D40B3B8->methods->GetCursorPos(Input_14D40B3B8, cx, cy);
            int ax, ay;
            self->GetAbsPos(ax, ay);
            cx -= ax;
            cy -= ay;
            if (cy >= 0)
            {
                int w2, h2;
                self->GetSize(w2, h2);
                if (cy <= h2 && self->hoverMode == 3)
                {
                    int sx, sy;
                    if (GetSelectionPos_1409454E0(self, sx, sy))
                    {
                        if (cx < sx)
                            leftColor = self->hoverColor;
                        else
                            rightColor = self->hoverColor;
                    }
                }
            }
        }
        else
        {
            rightColor = self->hoverColor;
        }

        if (self->arrowFont)
        {
            int aw, ah;
            Surface_14D40B3B0->methods->GetTextSize(Surface_14D40B3B0, self->arrowFont, L"3", aw, ah);
            x -= aw;
            int arrowY = (VGuiPanel_GetTall_1404C8D40(self) - ah) / 2;
            Surface_14D40B3B0->methods->DrawSetTextFont(Surface_14D40B3B0, self->arrowFont);
            if (self->hoverMode == 3)
            {
                Surface_14D40B3B0->methods->DrawSetTextColor(Surface_14D40B3B0, leftColor);
                Surface_14D40B3B0->methods->DrawSetTextPos(Surface_14D40B3B0, x - aw, arrowY);
                Surface_14D40B3B0->methods->DrawUnicodeString(Surface_14D40B3B0, L"3");
            }
            Surface_14D40B3B0->methods->DrawSetTextColor(Surface_14D40B3B0, rightColor);
            Surface_14D40B3B0->methods->DrawSetTextPos(Surface_14D40B3B0, x + tw, arrowY);
            Surface_14D40B3B0->methods->DrawUnicodeString(Surface_14D40B3B0, L"4");
        }
        else
        {
            int cw = Surface_14D40B3B0->methods->GetCharacterWidth(Surface_14D40B3B0, self->font, L'<');
            x -= 2 * cw;
            Surface_14D40B3B0->methods->DrawSetTextFont(Surface_14D40B3B0, self->font);
            if (self->hoverMode == 3)
            {
                Surface_14D40B3B0->methods->DrawSetTextColor(Surface_14D40B3B0, leftColor);
                Surface_14D40B3B0->methods->DrawSetTextPos(Surface_14D40B3B0, x - 2 * cw, self->textY);
                Surface_14D40B3B0->methods->DrawUnicodeString(Surface_14D40B3B0, L"<");
            }
            Surface_14D40B3B0->methods->DrawSetTextColor(Surface_14D40B3B0, rightColor);
            Surface_14D40B3B0->methods->DrawSetTextPos(Surface_14D40B3B0, x + cw + tw, self->textY);
            Surface_14D40B3B0->methods->DrawUnicodeString(Surface_14D40B3B0, L">");
        }
    }

    Surface_14D40B3B0->methods->DrawSetTextFont(Surface_14D40B3B0, self->font);
    Surface_14D40B3B0->methods->DrawSetTextPos(Surface_14D40B3B0, x, self->textY);
    Surface_14D40B3B0->methods->DrawSetTextColor(Surface_14D40B3B0, textColor);

    int avail = self->inset + tw;
    if (tw > avail)
    {
        int dotW = Surface_14D40B3B0->methods->GetCharacterWidth(Surface_14D40B3B0, self->font, L'.');
        avail -= dotW * 3;
        for (int i = 0; i < textLen; ++i)
        {
            Surface_14D40B3B0->methods->DrawUnicodeChar(Surface_14D40B3B0, text[i]);
            avail -= Surface_14D40B3B0->methods->GetCharacterWidth(Surface_14D40B3B0, self->font, text[i]);
            if (avail <= 0)
                break;
        }
        Surface_14D40B3B0->methods->DrawPrintText(Surface_14D40B3B0, L"...", 3);
    }
    else
    {
        Surface_14D40B3B0->methods->DrawUnicodeString(Surface_14D40B3B0, text);
    }
}

} // namespace HudOptionDraw
