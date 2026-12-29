// Straight-line and single-branch VGUI control and surface methods.

#include <stdint.h>

struct ColorG
{
    uint8_t r, g, b, a;
};

struct ISurfaceG
{
    void** vtable;
    void DrawSetColor(int col)
    {
        typedef void (*Fn)(ISurfaceG*, int);
        (*(Fn*)((uint8_t*)vtable + 0x68))(this, col);
    }
    void DrawOutlinedRect(int x0, int y0, int x1, int y1)
    {
        typedef void (*Fn)(ISurfaceG*, int, int, int, int);
        (*(Fn*)((uint8_t*)vtable + 0x98))(this, x0, y0, x1, y1);
    }
    int GetFontTall(int font)
    {
        typedef int (*Fn)(ISurfaceG*, int);
        return (*(Fn*)((uint8_t*)vtable + 0x2c0))(this, font);
    }
};

struct IPanelG
{
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a();
    virtual void SetPos(void* vp, int x, int y);                  // 0x58 (slot 11)
    virtual void GetSize(void* vp, int* w, int* h);               // 0x60 (slot 12)
    virtual void v0d(); virtual void v0e(); virtual void v0f();
    virtual void v10(); virtual void v11(); virtual void v12();
    virtual void GetPos(void* vp, int* x, int* y);                // 0x98 (slot 19)
};

extern "C" ISurfaceG* g_pSurfaceG;
extern "C" IPanelG* g_pPanelG;

struct CheckButtonImgG
{
    void** vtable;
    void ApplySchemeSettings(void* pScheme, bool bSelected)
    {
        typedef void (*Fn)(CheckButtonImgG*, void*, bool);
        (*(Fn*)((uint8_t*)vtable + 0x110))(this, pScheme, bSelected);
    }
};

struct RadioButtonG
{
    void** vtable;
    uint8_t pad008[0xd8];
    int32_t m_FgColor;              // +0x0e0
    int32_t m_BgColor;              // +0x0e4
    uint8_t pad0e8[0x274];
    int32_t m_DepressedFgColor;     // +0x35c
    uint8_t pad360[0x10b];
    int32_t m_SelectedTextColor;    // +0x46b (unaligned 4B)
    uint8_t pad46f[0x09];
    CheckButtonImgG* m_pCheckImage; // +0x478
    uint8_t pad480[4];
    int32_t m_SelectedColor;        // +0x484

    bool IsSelected()
    {
        typedef bool (*Fn)(RadioButtonG*);
        return (*(Fn*)((uint8_t*)vtable + 0xd8))(this);
    }
    void SetFgColor(int col)
    {
        typedef void (*Fn)(RadioButtonG*, int);
        (*(Fn*)((uint8_t*)vtable + 0x218))(this, col);
    }
    ColorG GetSchemeColorDef(ColorG* out, const char* key, int def, void* pScheme)
    {
        typedef ColorG* (*Fn)(RadioButtonG*, ColorG*, const char*, int, void*);
        return *(*(Fn*)((uint8_t*)vtable + 0x2e0))(this, out, key, def, pScheme);
    }
    ColorG GetSchemeColor(ColorG* out, const char* key, void* pScheme)
    {
        typedef ColorG* (*Fn)(RadioButtonG*, ColorG*, const char*, void*);
        return *(*(Fn*)((uint8_t*)vtable + 0x2e8))(this, out, key, pScheme);
    }
    void SetContentAlignment(int a)
    {
        typedef void (*Fn)(RadioButtonG*, int);
        (*(Fn*)((uint8_t*)vtable + 0x790))(this, a);
    }
    void SetTextImageIndex(int a, void* img, int b)
    {
        typedef void (*Fn)(RadioButtonG*, int, void*, int);
        (*(Fn*)((uint8_t*)vtable + 0x828))(this, a, img, b);
    }
    void SetDefaultColor(int fg, int bg)
    {
        typedef void (*Fn)(RadioButtonG*, int, int);
        (*(Fn*)((uint8_t*)vtable + 0x988))(this, fg, bg);
    }
    void SetArmedColor(int fg, int bg)
    {
        typedef void (*Fn)(RadioButtonG*, int, int);
        (*(Fn*)((uint8_t*)vtable + 0x990))(this, fg, bg);
    }
    void SetSelected(int a)
    {
        typedef void (*Fn)(RadioButtonG*, int);
        (*(Fn*)((uint8_t*)vtable + 0x950))(this, a);
    }
};

extern "C" void Button_ApplySchemeSettings(RadioButtonG* self, void* pScheme);

struct UtlVecRefG
{
    uint8_t pad00[0x18];
    int32_t m_Size;
};

struct BorderRectG
{
    void** vtable;
    uint8_t pad08[0x34];
    int32_t m_BorderColor; // +0x3c

    void* GetVPanel()
    {
        typedef void* (*Fn)(BorderRectG*);
        return (*(Fn*)((uint8_t*)vtable + 0x00))(this);
    }
};

struct RichTextFontG
{
    void** vtable;
    uint8_t pad008[0x2e8];
    uint8_t m_bRecalc;  // +0x2f0
    uint8_t pad2f1[0x23];
    int32_t m_hFont;    // +0x314

    void Repaint()
    {
        typedef void (*Fn)(RichTextFontG*);
        (*(Fn*)((uint8_t*)vtable + 0x28))(this);
    }
    void InvalidateLayout(int a, int b)
    {
        typedef void (*Fn)(RichTextFontG*, int, int);
        (*(Fn*)((uint8_t*)vtable + 0x240))(this, a, b);
    }
    void SetLineHeight(int h)
    {
        typedef void (*Fn)(RichTextFontG*, int);
        (*(Fn*)((uint8_t*)vtable + 0x7b8))(this, h);
    }
};

// @decomp va=0x1404dede0 symbol=RichTextCommon_vfunc_243 status=matched name=vgui::RichTextCommon::vfunc_243 subsys=vgui_and_input
extern "C" void RichTextCommon_vfunc_243(RichTextFontG* self, int font)
{
    self->m_hFont = font;
    self->InvalidateLayout(0, 0);
    ISurfaceG* surf = g_pSurfaceG;
    void** vt = self->vtable;
    self->m_bRecalc = 1;
    int tall = surf->GetFontTall(font);
    typedef void (*Fn)(RichTextFontG*, int);
    (*(Fn*)((uint8_t*)vt + 0x7b8))(self, tall);
    self->Repaint();
}

struct ScrollBarSliderG
{
    void** vtable;
    void* GetVPanel()
    {
        typedef void* (*Fn)(ScrollBarSliderG*);
        return (*(Fn*)((uint8_t*)vtable + 0x00))(this);
    }
};

struct SectionListG
{
    void** vtable;
    uint8_t pad008[0x2b0];
    void*** m_pSections;     // +0x2b8 (stride 16)
    uint8_t pad2c0[0x68];
    void** m_pSorted;        // +0x328
    uint8_t pad330[0x10];
    int32_t m_nSortedCount;  // +0x340
    uint8_t pad344[0x2d];
    uint8_t m_bNeedsLayout;  // +0x371

    void AddItemInternal(int sectionId, int itemId, void* data)
    {
        typedef void (*Fn)(SectionListG*, int, int, void*);
        (*(Fn*)((uint8_t*)vtable + 0x7c8))(this, sectionId, itemId, data);
    }
};

extern "C" int SectionedList_FindSectionForItem(SectionListG* self, int itemId);
extern "C" void UtlVecPtr_Grow(void** vec);

