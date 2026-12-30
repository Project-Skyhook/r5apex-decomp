// VGUI borders, RadioImage, ScrollBar, Bitmap, and texture dictionary helpers.

#include <stdint.h>
#include <stdarg.h>
#include <string.h>

// VPanel, CVGui, Border, RichTextCommon, ScrollBarSlider, and RadioButton straight-line helpers.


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

// ---------------------------------------------------------------------------

// Ultra-clean low-call VGUI, Menu, TextImage, VPanel, and TextureDictionary helpers.


extern "C" int MultiByteToWideChar_Import(uint32_t cp, uint32_t flags, const char* src, int cchSrc, wchar_t* dst, int cchDst);

struct ILocalizeUC
{
    void** vtable;
    int FindIndex(const char* name)
    {
        typedef int (*Fn)(ILocalizeUC*, const char*);
        return (*(Fn*)((uint8_t*)vtable + 0x78))(this, name);
    }
    const char* GetNameByIndex(int idx)
    {
        typedef const char* (*Fn)(ILocalizeUC*, int);
        return (*(Fn*)((uint8_t*)vtable + 0xa0))(this, idx);
    }
    const wchar_t* GetValueByIndex(int idx)
    {
        typedef const wchar_t* (*Fn)(ILocalizeUC*, int);
        return (*(Fn*)((uint8_t*)vtable + 0xa8))(this, idx);
    }
};

extern "C" ILocalizeUC* g_pLocalizeUC;

struct TreeNodeCountUC
{
    uint8_t pad000[0x290];
    TreeNodeCountUC** m_pChildren; // +0x290
    uint8_t pad298[0x10];
    int32_t m_nChildCount;         // +0x2a8
    uint8_t pad2ac[4];
    uint8_t m_bExpanded;           // +0x2b0
};

struct MenuItemColorUC
{
    void** vtable;
    void SetBgColor(int col)
    {
        typedef void (*Fn)(MenuItemColorUC*, int);
        (*(Fn*)((uint8_t*)vtable + 0x210))(this, col);
    }
    void SetFgColor(int col)
    {
        typedef void (*Fn)(MenuItemColorUC*, int);
        (*(Fn*)((uint8_t*)vtable + 0x218))(this, col);
    }
};

struct MenuItemObjUC
{
    uint8_t pad000[0x470];
    MenuItemColorUC* m_pSubPanel; // +0x470
};

struct MenuItemVisUC
{
    void** vtable;
    bool IsVisible()
    {
        typedef bool (*Fn)(MenuItemVisUC*);
        return (*(Fn*)((uint8_t*)vtable + 0x138))(this);
    }
};

struct MenuSlotUC
{
    MenuItemObjUC* m_pItem;
    uint32_t pad08;
    int32_t m_iNext;
};

struct MenuUC
{
    uint8_t pad000[0xe0];
    int32_t m_FgColor;     // +0x0e0
    int32_t m_BgColor;     // +0x0e4
    uint8_t pad0e8[0x1b0];
    MenuSlotUC* m_pSlots;  // +0x298
    uint8_t pad2a0[0x10];
    int32_t m_iHead;       // +0x2b0
    uint8_t pad2b4[0x3c];
    int32_t* m_pSorted;    // +0x2f0
    uint8_t pad2f8[0x10];
    int32_t m_nSorted;     // +0x308
};

struct PanelListNodeUC
{
    uint8_t pad00[0x28];
    struct ParentUC* m_pParent; // +0x28
    uint8_t pad30[0x78];
    PanelListNodeUC* m_pPrev;   // +0xa8
    PanelListNodeUC* m_pNext;   // +0xb0
    uint8_t padb8[0x14];
    uint8_t m_bLinkedA;         // +0xcc
    uint8_t m_bLinkedB;         // +0xcd
};

struct ParentUC
{
    uint8_t pad00[0xb8];
    PanelListNodeUC* m_pHeadA;  // +0xb8
    PanelListNodeUC* m_pHeadB;  // +0xc0
    int32_t m_nCountA;          // +0xc8
};

struct TexEntryUC
{
    uint8_t pad00[0x20];
    uint32_t m_iCRC;      // +0x20
    uint8_t pad24[0x26];
    uint16_t m_iNext;     // +0x4a
    uint8_t pad4c[0x04];
};

struct CTextureDictUC
{
    void** vtable;
    TexEntryUC* m_pEntries; // +0x08
    uint8_t pad10[0x10];
    uint16_t m_iHead;       // +0x20
};

extern "C" uint64_t HashStr_AlignedUC(const char* s);
extern "C" uint64_t HashStr_UnalignedUC(const char* s);

// @decomp va=0x14053a490 symbol=CTextureDictionary_FindTextureId status=cleaned name=CTextureDictionary::FindTextureId subsys=vgui_and_input
extern "C" int CTextureDictionary_FindTextureId(CTextureDictUC* self, const char* name)
{
    uint64_t (*hashFn)(const char*) = (((uintptr_t)name & 3) != 0) ? HashStr_UnalignedUC : HashStr_AlignedUC;
    uint32_t crc = (uint32_t)hashFn(name);
    for (int i = self->m_iHead; i != 0xffff; i = self->m_pEntries[i].m_iNext)
    {
        if (self->m_pEntries[i].m_iCRC == crc)
            return i;
    }
    return -1;
}

struct IMemAllocUC
{
    void** vtable;
    void Free(void* p)
    {
        typedef void (*Fn)(IMemAllocUC*, void*);
        (*(Fn*)((uint8_t*)vtable + 0x28))(this, p);
    }
};

extern "C" IMemAllocUC* g_pMemAllocUC;
extern "C" IMemAllocUC* CreateGlobalMemAllocUC();

struct FontRegenUC
{
    void* vtable;
    void* m_pBuffer; // +0x08
};

// @decomp va=0x140539550 symbol=CFontTextureRegen_Release status=cleaned name=CFontTextureRegen::Release subsys=vgui_and_input
extern "C" void CFontTextureRegen_Release(FontRegenUC* self)
{
    void* buf = self->m_pBuffer;
    if (buf)
    {
        IMemAllocUC* alloc = g_pMemAllocUC;
        if (!alloc)
        {
            alloc = CreateGlobalMemAllocUC();
            g_pMemAllocUC = alloc;
        }
        alloc->Free(buf);
        self->m_pBuffer = nullptr;
    }
}

// ---------------------------------------------------------------------------

// VGUI2 clean single-return helpers: ScrollBar, CSystem, and ImageBorder.


struct ScrollBarBtnCP
{
    void** vtable;
    uint8_t pad008[0x36f];
    uint8_t m_b377; // +0x377

    void SetEnabled(bool state)
    {
        typedef void (*Fn)(ScrollBarBtnCP*, bool);
        (*(Fn*)((uint8_t*)vtable + 0x1f0))(this, state);
    }
};

struct ScrollBarCP
{
    uint8_t pad000[0x280];
    ScrollBarBtnCP* m_pButtons[2]; // +0x280
};

// @decomp va=0x1404e4ca0 symbol=ScrollBar_SetButtonsEnabled status=cleaned name=vgui::ScrollBar::SetButtonsEnabled subsys=vgui_and_input
extern "C" void ScrollBar_SetButtonsEnabled(ScrollBarCP* self, bool bState)
{
    for (int i = 0; i < 2; ++i)
    {
        if (self->m_pButtons[i])
        {
            self->m_pButtons[i]->m_b377 = bState;
            self->m_pButtons[i]->SetEnabled(bState);
        }
    }
}

extern "C" __declspec(dllimport) void* __stdcall GetClipboardData(uint32_t format);
extern "C" __declspec(dllimport) int __stdcall OpenClipboard(void* hwnd);
extern "C" __declspec(dllimport) int __stdcall CloseClipboard();
extern "C" __declspec(dllimport) void* __stdcall GetDesktopWindow();
extern "C" __declspec(dllimport) size_t __stdcall GlobalSize(void* hMem);

// @decomp va=0x140511e90 symbol=CSystem_GetClipboardTextCount status=cleaned name=CSystem::GetClipboardTextCount subsys=vgui_and_input
extern "C" size_t CSystem_GetClipboardTextCount(void* self)
{
    (void)self;
    size_t count = 0;
    if (OpenClipboard(GetDesktopWindow()))
    {
        void* hMem = GetClipboardData(1);
        if (hMem)
        {
            count = GlobalSize(hMem);
        }
        CloseClipboard();
    }
    return count;
}

struct ImageBorderCP
{
    uint8_t pad00[0x18];
    const char* m_pszName; // +0x18
};

// @decomp va=0x14051aac0 symbol=ImageBorder_GetName status=cleaned name=ImageBorder::GetName subsys=vgui_and_input
extern "C" const char* ImageBorder_GetName(ImageBorderCP* self)
{
    if (self->m_pszName)
        return self->m_pszName;
    return "";
}

// ---------------------------------------------------------------------------

// RadioImage::Paint rendering concentric Marlett glyphs for the radio button indicator.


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