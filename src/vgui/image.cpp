#include "tier0/platform.h"

namespace vgui
{

struct Color
{
    u8 r;
    u8 g;
    u8 b;
    u8 a;
};

typedef u32 HFont;

class ISurface
{
public:
    virtual void pad_00() = 0;
    virtual void pad_01() = 0;
    virtual void pad_02() = 0;
    virtual void pad_03() = 0;
    virtual void pad_04() = 0;
    virtual void pad_05() = 0;
    virtual void pad_06() = 0;
    virtual void pad_07() = 0;
    virtual void pad_08() = 0;
    virtual void pad_09() = 0;
    virtual void pad_10() = 0;
    virtual void pad_11() = 0;
    virtual void pad_12() = 0;
    virtual void pad_13() = 0;
    virtual void pad_14() = 0;
    virtual void pad_15() = 0;
    virtual void pad_16() = 0;
    virtual void pad_17() = 0;
    virtual void pad_18() = 0;
    virtual void pad_19() = 0;
    virtual void pad_20() = 0;
    virtual void pad_21() = 0;
    virtual void DrawSetTextFont(HFont font) = 0;                              // 0xB0
    virtual HFont DrawGetTextFont() = 0;                                       // 0xB8
    virtual void pad_24() = 0;
    virtual void pad_25() = 0;
    virtual void pad_26() = 0;
    virtual void pad_27() = 0;
    virtual void pad_28() = 0;
    virtual void pad_29() = 0;
    virtual void DrawPrintText(const wchar_t* text, intp textLen) = 0;         // 0xF0
    virtual void pad_31() = 0;
    virtual void pad_32() = 0;
    virtual void pad_33() = 0;
    virtual void pad_34() = 0;
    virtual void DrawPrintChar(wchar_t ch) = 0;                                // 0x118
    virtual void pad_36() = 0;
    virtual void pad_37() = 0;
    virtual void pad_38() = 0;
    virtual void pad_39() = 0;
    virtual void pad_40() = 0;
    virtual void pad_41() = 0;
    virtual void pad_42() = 0;
    virtual void DrawSetTexture(int id) = 0;                                   // 0x158
    virtual void pad_44() = 0;
    virtual void pad_45() = 0;
    virtual void pad_46() = 0;
    virtual void pad_47() = 0;
    virtual void pad_48() = 0;
    virtual void pad_49() = 0;
    virtual void pad_50() = 0;
    virtual void pad_51() = 0;
    virtual void pad_52() = 0;
    virtual void pad_53() = 0;
    virtual void pad_54() = 0;
    virtual void pad_55() = 0;
    virtual void pad_56() = 0;
    virtual void pad_57() = 0;
    virtual void pad_58() = 0;
    virtual void pad_59() = 0;
    virtual void pad_60() = 0;
    virtual void pad_61() = 0;
    virtual void pad_62() = 0;
    virtual void pad_63() = 0;
    virtual void pad_64() = 0;
    virtual void pad_65() = 0;
    virtual void pad_66() = 0;
    virtual void pad_67() = 0;
    virtual void pad_68() = 0;
    virtual void pad_69() = 0;
    virtual void pad_70() = 0;
    virtual void pad_71() = 0;
    virtual void pad_72() = 0;
    virtual void pad_73() = 0;
    virtual void pad_74() = 0;
    virtual void pad_75() = 0;
    virtual void pad_76() = 0;
    virtual void pad_77() = 0;
    virtual void pad_78() = 0;
    virtual void pad_79() = 0;
    virtual void pad_80() = 0;
    virtual void pad_81() = 0;
    virtual void pad_82() = 0;
    virtual void pad_83() = 0;
    virtual void pad_84() = 0;
    virtual void pad_85() = 0;
    virtual void pad_86() = 0;
    virtual void pad_87() = 0;
    virtual void pad_88() = 0;
    virtual void pad_89() = 0;
    virtual void pad_90() = 0;
    virtual void pad_91() = 0;
    virtual void pad_92() = 0;
    virtual void pad_93() = 0;
    virtual void pad_94() = 0;
    virtual void pad_95() = 0;
    virtual void pad_96() = 0;
    virtual void pad_97() = 0;
    virtual void pad_98() = 0;
    virtual void pad_99() = 0;
    virtual bool IsFontValid(HFont font) = 0;                                  // 0x320
};

class ILocalize
{
public:
    virtual void pad_00() = 0;
    virtual void pad_01() = 0;
    virtual void pad_02() = 0;
    virtual void pad_03() = 0;
    virtual void pad_04() = 0;
    virtual void pad_05() = 0;
    virtual void pad_06() = 0;
    virtual void pad_07() = 0;
    virtual void pad_08() = 0;
    virtual void pad_09() = 0;
    virtual void pad_10() = 0;
    virtual void pad_11() = 0;
    virtual void pad_12() = 0;
    virtual void pad_13() = 0;
    virtual int ConvertUnicodeToANSI(const wchar_t* unicode, char* ansi, intp ansiBufferSize) = 0; // 0x70
};

class Image
{
public:
    virtual void pad_00() = 0;
    virtual void pad_01() = 0;
    virtual void GetContentSize(int& wide, int& tall) = 0;                     // 0x10
    virtual void GetSize(int& wide, int& tall) = 0;                            // 0x18
    virtual void pad_04() = 0;
    virtual void pad_05() = 0;
    virtual void pad_06() = 0;
    virtual void pad_07() = 0;
    virtual void pad_08() = 0;
    virtual void pad_09() = 0;
    virtual void pad_10() = 0;
    virtual void pad_11() = 0;
    virtual void pad_12() = 0;
    virtual void pad_13() = 0;
    virtual void pad_14() = 0;
    virtual void pad_15() = 0;
    virtual void pad_16() = 0;
    virtual void pad_17() = 0;
    virtual void SetBkColorImpl(Color col) = 0;                                // 0x90
    virtual void pad_19() = 0;
    virtual void pad_20() = 0;
    virtual void pad_21() = 0;
    virtual void pad_22() = 0;
    virtual void pad_23() = 0;
    virtual void pad_24() = 0;
    virtual void pad_25() = 0;
    virtual void pad_26() = 0;
    virtual void pad_27() = 0;
    virtual void pad_28() = 0;
    virtual void pad_29() = 0;
    virtual void pad_30() = 0;
    virtual void pad_31() = 0;
    virtual void pad_32() = 0;
    virtual void pad_33() = 0;
    virtual void pad_34() = 0;
    virtual void pad_35() = 0;
    virtual void pad_36() = 0;
    virtual void pad_37() = 0;
    virtual void pad_38() = 0;
    virtual void pad_39() = 0;
    virtual void ResizeImageToContent(int& wide, int& tall) = 0;               // 0x140

    int m_nX;
    int m_nY;
    int m_wide;
    int m_tall;
    Color m_Color;
};

class TextImage : public Image
{
public:
    wchar_t* m_utext;                 // 0x20
    s32 m_textBufferLen;              // 0x28
    HFont m_font;                     // 0x2C
    HFont m_fallbackFont;             // 0x30
    int m_nDrawWidth;                 // 0x34
    u8 m_pad38[0x18];
    u8 m_flags;                       // 0x50
};

class IconImage
{
public:
    virtual void pad_00() = 0;
    virtual void pad_01() = 0;
    virtual void GetContentSize(int& wide, int& tall) = 0;                     // 0x10

    void* m_hIcon;                    // 0x08
    int m_nX;                         // 0x10
    int m_nY;                         // 0x14
    int m_wide;                       // 0x18
    int m_tall;                       // 0x1C
};

struct BitmapImage
{
    void* vftable;
    u8 m_pad[0x20];
    int m_nX;
    int m_nY;
};

struct ImageBorder
{
    void* vftable;
    int m_insetLeft;
    int m_insetTop;
    int m_insetRight;
    int m_insetBottom;
    const char* m_pszName;
};

} // namespace vgui

extern "C"
{
extern vgui::ISurface* g_pVGuiSurface;
extern vgui::ILocalize* g_pVGuiLocalize;

extern wchar_t* __cdecl wcsncpy(wchar_t* dst, const wchar_t* src, size_t count);
extern int __cdecl toupper(int c);
extern u16 __cdecl towupper(u16 c);
}

// @decomp va=0x1404a8b40 symbol=Image_SetPos status=cleaned name=vgui::Image::SetPos subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Image_SetPos(vgui::Image* self, int x, int y)
{
    self->m_nX = x;
    self->m_nY = y;
}

// @decomp va=0x1404a8b50 symbol=Image_GetPos status=cleaned name=vgui::Image::GetPos subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Image_GetPos(vgui::Image* self, int& x, int& y)
{
    x = self->m_nX;
    y = self->m_nY;
}

// @decomp va=0x1404a8b60 symbol=Image_GetSize status=cleaned name=vgui::Image::GetSize subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Image_GetSize(vgui::Image* self, int& wide, int& tall)
{
    wide = self->m_wide;
    tall = self->m_tall;
}

// @decomp va=0x1404a8b70 symbol=Image_GetContentSize status=cleaned name=vgui::Image::GetContentSize subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Image_GetContentSize(vgui::Image* self, int& wide, int& tall)
{
    self->GetSize(wide, tall);
}

// @decomp va=0x1404a8b80 symbol=Image_SetSize status=cleaned name=vgui::Image::SetSize subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Image_SetSize(vgui::Image* self, int wide, int tall)
{
    self->m_wide = wide;
    self->m_tall = tall;
}

// @decomp va=0x1404a8f10 symbol=Image_GetColor status=cleaned name=vgui::Image::GetColor subsys=vgui_and_input
extern "C" DECOMP_NOINLINE vgui::Color* Image_GetColor(vgui::Image* self, vgui::Color* out)
{
    *out = self->m_Color;
    return out;
}

// @decomp va=0x14048c110 symbol=Image_SetBkColor status=cleaned name=vgui::Image::SetBkColor subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Image_SetBkColor(vgui::Image* self, vgui::Color col)
{
    self->SetBkColorImpl(col);
}

// @decomp va=0x1404a8d30 symbol=Image_DrawSetTextFont status=cleaned name=vgui::Image::DrawSetTextFont subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Image_DrawSetTextFont(vgui::Image* self, vgui::HFont font)
{
    (void)self;
    g_pVGuiSurface->DrawSetTextFont(font);
}

// @decomp va=0x1404a8d50 symbol=Image_DrawGetTextFont status=cleaned name=vgui::Image::DrawGetTextFont subsys=vgui_and_input
extern "C" DECOMP_NOINLINE vgui::HFont Image_DrawGetTextFont(vgui::Image* self)
{
    (void)self;
    return g_pVGuiSurface->DrawGetTextFont();
}

// @decomp va=0x1404a8df0 symbol=Image_DrawPrintText status=cleaned name=vgui::Image::DrawPrintText subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Image_DrawPrintText(vgui::Image* self, const wchar_t* str, intp strlen)
{
    (void)self;
    g_pVGuiSurface->DrawPrintText(str, strlen);
}

// @decomp va=0x1404a8e60 symbol=Image_DrawPrintChar status=cleaned name=vgui::Image::DrawPrintChar subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Image_DrawPrintChar(vgui::Image* self, wchar_t ch)
{
    (void)self;
    g_pVGuiSurface->DrawPrintChar(ch);
}

// @decomp va=0x1404a8ec0 symbol=Image_DrawSetTexture status=cleaned name=vgui::Image::DrawSetTexture subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Image_DrawSetTexture(vgui::Image* self, int id)
{
    (void)self;
    g_pVGuiSurface->DrawSetTexture(id);
}

// @decomp va=0x1405009d0 symbol=TextImage_GetContentSize status=cleaned name=vgui::TextImage::GetContentSize subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void TextImage_GetContentSize(vgui::TextImage* self, int& wide, int& tall)
{
    self->ResizeImageToContent(wide, tall);
}

// @decomp va=0x1404ff2e0 symbol=TextImage_GetFont status=cleaned name=vgui::TextImage::GetFont subsys=vgui_and_input
extern "C" DECOMP_NOINLINE vgui::HFont TextImage_GetFont(vgui::TextImage* self)
{
    if (self->m_flags & 0x10)
        return self->m_fallbackFont;
    return self->m_font;
}

// @decomp va=0x1404ff360 symbol=TextImage_SetSize status=cleaned name=vgui::TextImage::SetSize subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void TextImage_SetSize(vgui::TextImage* self, int wide, int tall)
{
    self->m_flags |= 1;
    self->m_wide = wide;
    self->m_tall = tall;
    self->m_nDrawWidth = wide;
}

// @decomp va=0x1404ff2a0 symbol=TextImage_SetFont status=cleaned name=vgui::TextImage::SetFont subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void TextImage_SetFont(vgui::TextImage* self, vgui::HFont font)
{
    self->m_font = font;
    if (font != 0)
    {
        bool valid = g_pVGuiSurface->IsFontValid(font);
        self->m_flags |= 1;
        if (!valid)
            self->m_font = 0;
    }
    else
    {
        self->m_flags |= 1;
    }
}

// @decomp va=0x1404ff1c0 symbol=TextImage_GetTextW status=cleaned name=vgui::TextImage::GetText subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void TextImage_GetTextW(vgui::TextImage* self, wchar_t* buffer, int bufferLen)
{
    wcsncpy(buffer, self->m_utext, (size_t)bufferLen >> 1);
    if (self->m_flags & 0x20)
    {
        size_t len = (size_t)-1;
        do
        {
            len++;
        } while (buffer[len] != 0);
        for (int i = (int)len - 1; i >= 0; i--)
        {
            buffer[i] = towupper(buffer[i]);
        }
    }
}

// @decomp va=0x1404ff150 symbol=TextImage_GetTextA status=cleaned name=vgui::TextImage::GetText subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void TextImage_GetTextA(vgui::TextImage* self, char* buffer, int bufferLen)
{
    g_pVGuiLocalize->ConvertUnicodeToANSI(self->m_utext, buffer, bufferLen);
    if (self->m_flags & 0x20)
    {
        size_t len = (size_t)-1;
        do
        {
            len++;
        } while (buffer[len] != 0);
        for (int i = (int)len; i >= 0; i--)
        {
            buffer[i] = (char)toupper(buffer[i]);
        }
    }
}

// @decomp va=0x140518dc0 symbol=CIconImage_GetSize status=cleaned name=CIconImage::GetSize subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void CIconImage_GetSize(vgui::IconImage* self, int& wide, int& tall)
{
    self->GetContentSize(wide, tall);
}

// @decomp va=0x140518db0 symbol=CIconImage_GetContentSize status=cleaned name=CIconImage::GetContentSize subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void CIconImage_GetContentSize(vgui::IconImage* self, int& wide, int& tall)
{
    wide = self->m_wide;
    tall = self->m_tall;
}

// @decomp va=0x140529e00 symbol=BitmapImage_SetPos status=cleaned name=BitmapImage::SetPos subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void BitmapImage_SetPos(vgui::BitmapImage* self, int x, int y)
{
    self->m_nX = x;
    self->m_nY = y;
}

// @decomp va=0x14051a360 symbol=ImageBorder_SetInset status=cleaned name=ImageBorder::SetInset subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void ImageBorder_SetInset(vgui::ImageBorder* self, int left, int top, int right, int bottom)
{
    self->m_insetBottom = bottom;
    self->m_insetLeft = left;
    self->m_insetTop = top;
    self->m_insetRight = right;
}

// @decomp va=0x14051a380 symbol=ImageBorder_GetInset status=cleaned name=ImageBorder::GetInset subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void ImageBorder_GetInset(vgui::ImageBorder* self, int& left, int& top, int& right, int& bottom)
{
    left = self->m_insetLeft;
    top = self->m_insetTop;
    right = self->m_insetRight;
    bottom = self->m_insetBottom;
}
