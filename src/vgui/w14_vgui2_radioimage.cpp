// RadioImage::Paint rendering concentric Marlett glyphs for the radio button indicator.

#include <stdint.h>

struct ColorRI { uint8_t r, g, b, a; };

struct RadioBtnOwnerRI
{
    void** vtable;
    uint8_t pad008[0xdc];
    ColorRI m_BgColor; // +0x0e4

    bool IsEnabled()
    {
        typedef bool (*Fn)(RadioBtnOwnerRI*);
        return (*(Fn*)((uint8_t*)vtable + 0x1f8))(this);
    }
    bool IsSelected()
    {
        typedef bool (*Fn)(RadioBtnOwnerRI*);
        return (*(Fn*)((uint8_t*)vtable + 0x8f8))(this);
    }
};

struct RadioImageRI
{
    void** vtable;
    uint8_t pad008[0x18];
    RadioBtnOwnerRI* m_pOwner;  // +0x20
    ColorRI m_BorderColor1;     // +0x28
    ColorRI m_BorderColor2;     // +0x2c
    ColorRI m_CheckColor;       // +0x30
    ColorRI m_BgColor;          // +0x34
    int32_t m_hFont;            // +0x38

    void SetFont(int font)
    {
        typedef void (*Fn)(RadioImageRI*, int);
        (*(Fn*)((uint8_t*)vtable + 0xb8))(this, font);
    }
    void SetColor(ColorRI col)
    {
        typedef void (*Fn)(RadioImageRI*, ColorRI);
        (*(Fn*)((uint8_t*)vtable + 0xd0))(this, col);
    }
    void DrawPrintText(int a, int b, wchar_t ch)
    {
        typedef void (*Fn)(RadioImageRI*, int, int, wchar_t);
        (*(Fn*)((uint8_t*)vtable + 0xf0))(this, a, b, ch);
    }
};

// @decomp va=0x1404d8ce0 symbol=RadioImage_Paint status=cleaned name=RadioImage::Paint subsys=vgui_and_input
extern "C" void RadioImage_Paint(RadioImageRI* self)
{
    self->SetFont(self->m_hFont);
    if (self->m_pOwner->IsEnabled())
    {
        self->SetColor(self->m_BgColor);
    }
    else
    {
        self->SetColor(self->m_pOwner->m_BgColor);
    }
    self->DrawPrintText(0, 1, L'n');

    self->SetColor(self->m_BorderColor1);
    self->DrawPrintText(0, 1, L'j');

    self->SetColor(self->m_BorderColor2);
    self->DrawPrintText(0, 1, L'k');

    if (self->m_pOwner->IsSelected())
    {
        self->SetColor(self->m_CheckColor);
        self->DrawPrintText(0, 1, L'h');
    }
}
