// VPanel, CVGui, Border, RichTextCommon, ScrollBarSlider, and RadioButton straight-line helpers.

#include <stdint.h>
#include <stdarg.h>

struct IVPanelUtil
{
    void** vtable;
    void SetPos(uintptr_t vp, int x, int y)
    {
        typedef void (*Fn)(IVPanelUtil*, uintptr_t, int, int);
        (*(Fn*)((uint8_t*)vtable + 0x10))(this, vp, x, y);
    }
    void SetSize(uintptr_t vp, int w, int h)
    {
        typedef void (*Fn)(IVPanelUtil*, uintptr_t, int, int);
        (*(Fn*)((uint8_t*)vtable + 0x58))(this, vp, w, h);
    }
    void GetSize(uintptr_t vp, int& w, int& h)
    {
        typedef void (*Fn)(IVPanelUtil*, uintptr_t, int&, int&);
        (*(Fn*)((uint8_t*)vtable + 0x60))(this, vp, w, h);
    }
};

struct ISurfaceUtil
{
    void** vtable;
    void DrawSetColor(uint32_t col)
    {
        typedef void (*Fn)(ISurfaceUtil*, uint32_t);
        (*(Fn*)((uint8_t*)vtable + 0x68))(this, col);
    }
    void DrawFilledRect(int x0, int y0, int x1, int y1)
    {
        typedef void (*Fn)(ISurfaceUtil*, int, int, int, int);
        (*(Fn*)((uint8_t*)vtable + 0x80))(this, x0, y0, x1, y1);
    }
    int GetFontTall(int font)
    {
        typedef int (*Fn)(ISurfaceUtil*, int);
        return (*(Fn*)((uint8_t*)vtable + 0x2c0))(this, font);
    }
};

struct IScaleHelper
{
    void** vtable;
    void Scale(int& x, int& y)
    {
        typedef void (*Fn)(IScaleHelper*, int&, int&);
        (*(Fn*)((uint8_t*)vtable + 0x548))(this, x, y);
    }
};

extern "C" IVPanelUtil* g_pIVPanelUtil;
extern "C" ISurfaceUtil* g_pISurfaceUtil;
extern "C" IScaleHelper* g_pScaleHelper;

extern "C" void* __cdecl __acrt_iob_func(unsigned index);
extern "C" int __cdecl __stdio_common_vsprintf(uint64_t options, char* buf, size_t count, const char* fmt, void* locale, va_list ap);
extern "C" uint64_t* __cdecl __local_stdio_printf_options();

struct VPanelObj
{
    void** vtable;
    uint8_t pad008[0x5c];
    int16_t m_s64;
    int16_t m_s66;
    int16_t m_s68;
    int16_t m_s6a;
    uint8_t pad06c[0x10];
    int16_t m_s7c;
    int16_t m_s7e;
    int16_t m_s80;
    int16_t m_s82;
};

struct BorderObj
{
    void** vtable;
    void Paint(int x0, int y0, int x1, int y1, int breakSide, int breakStart, int breakStop)
    {
        typedef void (*Fn)(BorderObj*, int, int, int, int, int, int, int);
        (*(Fn*)((uint8_t*)vtable + 0x08))(this, x0, y0, x1, y1, breakSide, breakStart, breakStop);
    }
};

struct PanelArg
{
    void** vtable;
    void GetSize(int& w, int& h)
    {
        typedef void (*Fn)(PanelArg*, int&, int&);
        (*(Fn*)((uint8_t*)vtable + 0x90))(this, w, h);
    }
};

struct RichTextCommonObj
{
    void** vtable;
    uint8_t pad008[0x2e8];
    uint8_t m_bRecalcLineBreaks; // +0x2f0
    uint8_t pad2f1[0x23];
    int32_t m_hFont;             // +0x314
    uint8_t pad318[0x6c];
    int32_t m_iLineSpacing;      // +0x384

    uintptr_t GetVPanel()
    {
        typedef uintptr_t (*Fn)(RichTextCommonObj*);
        return (*(Fn*)((uint8_t*)vtable + 0x00))(this);
    }
    void Invalidate()
    {
        typedef void (*Fn)(RichTextCommonObj*);
        (*(Fn*)((uint8_t*)vtable + 0x28))(this);
    }
    void Repaint(int a, int b)
    {
        typedef void (*Fn)(RichTextCommonObj*, int, int);
        (*(Fn*)((uint8_t*)vtable + 0x240))(this, a, b);
    }
    void PerformLayout()
    {
        typedef void (*Fn)(RichTextCommonObj*);
        (*(Fn*)((uint8_t*)vtable + 0x458))(this);
    }
    void SetDrawOffset(int off)
    {
        typedef void (*Fn)(RichTextCommonObj*, int);
        (*(Fn*)((uint8_t*)vtable + 0x7b8))(this, off);
    }
    int GetNumLines()
    {
        typedef int (*Fn)(RichTextCommonObj*);
        return (*(Fn*)((uint8_t*)vtable + 0x888))(this);
    }
};

struct ScrollBarSliderObj
{
    void** vtable;
    uint8_t pad008[0xdc];
    uint32_t m_bgColor; // +0xe4

    uintptr_t GetVPanel()
    {
        typedef uintptr_t (*Fn)(ScrollBarSliderObj*);
        return (*(Fn*)((uint8_t*)vtable + 0x00))(this);
    }
    void GetSize(int& w, int& h)
    {
        typedef void (*Fn)(ScrollBarSliderObj*, int&, int&);
        (*(Fn*)((uint8_t*)vtable + 0x288))(this, w, h);
    }
    void RecomputeButton()
    {
        typedef void (*Fn)(ScrollBarSliderObj*);
        (*(Fn*)((uint8_t*)vtable + 0x7e0))(this);
    }
};

struct RadioButtonObj
{
    void** vtable;
    uint8_t pad008[0xd8];
    uint32_t m_fgColor;          // +0xe0
    uint32_t m_bgColor;          // +0xe4
    uint8_t pad0e8[0x274];
    uint32_t m_armedColor;       // +0x35c
    uint8_t pad360[0x10b];
    uint32_t m_selectedFg;       // +0x46b
    uint8_t pad46f[0x09];
    void* m_pRadioImage;         // +0x478
    uint32_t pad480;
    uint32_t m_selectedBg;       // +0x484
};

extern "C" void Button_ApplySchemeSettings(RadioButtonObj* self, void* pScheme);

// @decomp va=0x14051a6e0 symbol=Border_PaintPanel status=cleaned name=vgui::Border::Paint subsys=vgui_and_input
extern "C" void Border_PaintPanel(BorderObj* self, PanelArg* panel)
{
    int w, h;
    panel->GetSize(w, h);
    self->Paint(0, 0, w, h, -1, 0, 0);
}

// @decomp va=0x14051aea0 symbol=ImageBorder_PaintPanel status=cleaned name=ImageBorder::Paint subsys=vgui_and_input
extern "C" void ImageBorder_PaintPanel(BorderObj* self, uintptr_t vpanel)
{
    int w, h;
    g_pIVPanelUtil->GetSize(vpanel, w, h);
    self->Paint(0, 0, w, h, -1, 0, 0);
}

// @decomp va=0x1404e5bc0 symbol=ScrollBarSlider_PaintBackground status=cleaned name=vgui::ScrollBarSlider::PaintBackground subsys=vgui_and_input
extern "C" void ScrollBarSlider_PaintBackground(ScrollBarSliderObj* self)
{
    int w, h;
    self->GetSize(w, h);
    g_pISurfaceUtil->DrawSetColor(self->m_bgColor);
    g_pISurfaceUtil->DrawFilledRect(0, 0, w, h);
}
