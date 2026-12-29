// RichText scrolling, formatting, and thread-safe critical-section wrappers.

#include <stdint.h>
#include <intrin.h>
#include <string.h>

// Thread-safe RichText wrappers guarding RichTextCommon methods with a critical section.


extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* lpCriticalSection);

struct ISurfaceRT
{
    void** vtable;
    uint16_t GetCharIndex(const char* name)
    {
        typedef uint16_t (*Fn)(ISurfaceRT*, const char*);
        return (*(Fn*)((uint8_t*)vtable + 0x500))(this, name);
    }
};

extern "C" ISurfaceRT* g_pSurfaceRT;

struct RichTextThreadSafe
{
    void** vtable;
    uint8_t pad008[0x278];
    void* m_pVertScrollBar;      // +0x280
    uint8_t pad288[0x70];
    uint8_t m_bRecalcLineBreaks; // +0x2f8
    uint8_t pad2f9[3];
    int32_t m_iFirstLineOffset;  // +0x2fc
    uint8_t pad300[0xc8];
    uint8_t m_cs[0x28];          // +0x3c8
};

struct PanelCriticalSectionLock
{
    RichTextThreadSafe* panel;
    void* cs;

    __forceinline explicit PanelCriticalSectionLock(RichTextThreadSafe* self)
    {
        constexpr size_t csOff = 0x3c8;
        uint64_t csAddr, ownerAddr;
        _addcarry_u64(0, reinterpret_cast<uint64_t>(self), csOff, &csAddr);
        _subborrow_u64(0, csAddr, csOff, &ownerAddr);
        panel = reinterpret_cast<RichTextThreadSafe*>(ownerAddr);
        cs = reinterpret_cast<void*>(csAddr);
        EnterCriticalSection(cs);
    }

    __forceinline ~PanelCriticalSectionLock()
    {
        LeaveCriticalSection(cs);
    }

    PanelCriticalSectionLock(const PanelCriticalSectionLock&) = delete;
    PanelCriticalSectionLock& operator=(const PanelCriticalSectionLock&) = delete;
};

extern "C" void* RichTextCommon_vfunc_283(void* self, void* a, void* b, void* c);
extern "C" void RichTextCommon_vfunc_271(RichTextThreadSafe* self, bool a, bool b, float c);
extern "C" void RichTextCommon_vfunc_288(RichTextThreadSafe* self, int a, void* b, void* c);
extern "C" void RichTextCommon_vfunc_241(RichTextThreadSafe* self, int a, void* b, int c);
extern "C" void RichTextCommon_vfunc_242(RichTextThreadSafe* self, int a, void* b, int c);
extern "C" int RichTextCommon_vfunc_289(void* self, int a, int b);
extern "C" bool RichTextCommon_vfunc_14(void* self, void* a);
extern "C" int RichTextCommon_vfunc_295(void* self, void* a);

// @decomp va=0x1404e0880 symbol=RichTextTS_vfunc_271 status=cleaned name=vgui::RichTextThreadSafe::vfunc_271 subsys=vgui_and_input
extern "C" void RichTextTS_vfunc_271(RichTextThreadSafe* self, bool a, bool b, float c)
{
    PanelCriticalSectionLock lock(self);
    RichTextCommon_vfunc_271(lock.panel, a, b, c);
}

// @decomp va=0x1404e1540 symbol=RichTextTS_vfunc_288 status=cleaned name=vgui::RichTextThreadSafe::vfunc_288 subsys=vgui_and_input
extern "C" void RichTextTS_vfunc_288(RichTextThreadSafe* self, int a, void* b, void* c)
{
    PanelCriticalSectionLock lock(self);
    RichTextCommon_vfunc_288(lock.panel, a, b, c);
}

// @decomp va=0x1404dff40 symbol=RichTextTS_vfunc_241 status=cleaned name=vgui::RichTextThreadSafe::vfunc_241 subsys=vgui_and_input
extern "C" void RichTextTS_vfunc_241(RichTextThreadSafe* self, int a, void* b, int c)
{
    PanelCriticalSectionLock lock(self);
    RichTextCommon_vfunc_241(lock.panel, a, b, c);
}

// @decomp va=0x1404dfed0 symbol=RichTextTS_vfunc_242 status=cleaned name=vgui::RichTextThreadSafe::vfunc_242 subsys=vgui_and_input
extern "C" void RichTextTS_vfunc_242(RichTextThreadSafe* self, int a, void* b, int c)
{
    PanelCriticalSectionLock lock(self);
    RichTextCommon_vfunc_242(lock.panel, a, b, c);
}

// ---------------------------------------------------------------------------

// Straight-line and single-branch VGUI control and surface methods.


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

// @decomp va=0x1404dede0 symbol=RichTextCommon_SetFont status=cleaned name=vgui::RichTextCommon::SetFont subsys=vgui_and_input
extern "C" void RichTextCommon_SetFont(RichTextFontG* self, int font)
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

// ---------------------------------------------------------------------------

// RichTextCommon, SectionedListPanel, UtlVector, and Panel helper methods.


struct ScrollBarRM
{
    void** vtable;
    bool IsVisible()
    {
        typedef bool (*Fn)(ScrollBarRM*);
        return (*(Fn*)((uint8_t*)vtable + 0x138))(this);
    }
    void SetValue(int v)
    {
        typedef void (*Fn)(ScrollBarRM*, int);
        (*(Fn*)((uint8_t*)vtable + 0x778))(this, v);
    }
    int GetValue()
    {
        typedef int (*Fn)(ScrollBarRM*);
        return (*(Fn*)((uint8_t*)vtable + 0x780))(this);
    }
    int GetRangeWindow()
    {
        typedef int (*Fn)(ScrollBarRM*);
        return (*(Fn*)((uint8_t*)vtable + 0x7a0))(this);
    }
};

struct UtlVecIntRM
{
    int32_t* m_pMemory;         // +0x00
    int64_t m_nAllocationCount; // +0x08
    uint64_t pad10;             // +0x10
    int32_t m_Size;             // +0x18
};

struct RichTextRM
{
    void** vtable;
    uint8_t pad008[0x278];
    ScrollBarRM* m_pVertScrollBar; // +0x280
    uint8_t pad288[0x28];
    UtlVecIntRM m_LineBreaks;      // +0x2b0 (size 0x20: 0x2b0..0x2d0)
    uint8_t pad2d0[0x20];
    uint8_t m_bRecalc;             // +0x2f0
    uint8_t pad2f1[3];
    int32_t m_i2f4;                // +0x2f4
    uint8_t pad2f8[8];
    uint8_t m_b300;                // +0x300
    uint8_t pad301[3];
    int32_t m_iSelectStart;        // +0x304

    bool GetSelectedRange(int* a, int* b)
    {
        typedef bool (*Fn)(RichTextRM*, int*, int*);
        return (*(Fn*)((uint8_t*)vtable + 0x8f8))(this, a, b);
    }
};

// @decomp va=0x1404de440 symbol=RichTextCommon_PageUp status=cleaned name=vgui::RichTextCommon::PageUp subsys=vgui_and_input
extern "C" void RichTextCommon_PageUp(RichTextRM* self)
{
    if (self->m_pVertScrollBar->IsVisible())
    {
        int page = self->m_pVertScrollBar->GetRangeWindow();
        int cur = self->m_pVertScrollBar->GetValue();
        self->m_pVertScrollBar->SetValue(cur - page);
    }
}

// @decomp va=0x1404de4b0 symbol=RichTextCommon_PageDown status=cleaned name=vgui::RichTextCommon::PageDown subsys=vgui_and_input
extern "C" void RichTextCommon_PageDown(RichTextRM* self)
{
    if (self->m_pVertScrollBar->IsVisible())
    {
        int page = self->m_pVertScrollBar->GetRangeWindow();
        int cur = self->m_pVertScrollBar->GetValue();
        self->m_pVertScrollBar->SetValue(cur + page);
    }
}

// @decomp va=0x1404dec50 symbol=RichTextCommon_GetLineStartChar status=cleaned name=vgui::RichTextCommon::GetLineStartChar subsys=vgui_and_input
extern "C" int RichTextCommon_GetLineStartChar(RichTextRM* self, int* pLine)
{
    int line = self->m_pVertScrollBar->GetValue();
    if (line >= self->m_LineBreaks.m_Size)
        line = self->m_LineBreaks.m_Size - 1;
    *pLine = line;
    if (line == 0 || line >= self->m_LineBreaks.m_Size)
        return 0;
    return self->m_LineBreaks.m_pMemory[line - 1];
}

extern "C" void UtlVecInt_GrowRM(UtlVecIntRM* vec);

struct IInputRM
{
    void** vtable;
    void SetKeyFocus(void* p)
    {
        typedef void (*Fn)(IInputRM*, void*);
        (*(Fn*)((uint8_t*)vtable + 0x10))(this, p);
    }
};

extern "C" IInputRM* g_pInputRM;

struct ICommandLineRM
{
    void** vtable;
    int CheckParm(const char* s)
    {
        typedef int (*Fn)(ICommandLineRM*, const char*);
        return (*(Fn*)((uint8_t*)vtable + 0x58))(this, s);
    }
};

extern "C" uint8_t g_bCmdLineReadyRM;
extern "C" ICommandLineRM g_CommandLineRM;

struct ToolsFlagRM
{
    uint8_t pad000[0x32c];
    uint16_t m_w32c;
};

struct UtlVecWCharRM
{
    uint16_t* m_pMemory; // +0x00
    uint8_t pad08[0x10];
    int32_t m_Size;      // +0x18
};

struct IVGuiMgrRM
{
    void** vtable;
    void* GetPanel(int64_t handle)
    {
        typedef void* (*Fn)(IVGuiMgrRM*, int64_t);
        return (*(Fn*)((uint8_t*)vtable + 0x98))(this, handle);
    }
};

struct IPanelRM
{
    void** vtable;
    void* Lookup(void* vp, void* ctx)
    {
        typedef void* (*Fn)(IPanelRM*, void*, void*);
        return (*(Fn*)((uint8_t*)vtable + 0x270))(this, vp, ctx);
    }
};

extern "C" IVGuiMgrRM* g_pVGuiMgrRM;
extern "C" IPanelRM* g_pPanelRM;
extern "C" uint8_t g_SectionListCtxRM;

struct SectionedListRM
{
    uint8_t pad000[0x348];
    int64_t m_hEditPanel; // +0x348
};

struct PanelStateRM
{
    uint8_t m_b00;       // +0x00
    uint8_t pad01[0x77];
    uint8_t m_b78;       // +0x78
};

struct SharedParentRM
{
    void** vtable;
    uint8_t pad008[0x28];
    PanelStateRM* m_pState; // +0x30

    SharedParentRM* GetParent()
    {
        typedef SharedParentRM* (*Fn)(SharedParentRM*);
        return (*(Fn*)((uint8_t*)vtable + 0x170))(this);
    }
    SharedParentRM* GetFocusAncestor()
    {
        typedef SharedParentRM* (*Fn)(SharedParentRM*);
        return (*(Fn*)((uint8_t*)vtable + 0x570))(this);
    }
};

// @decomp va=0x1404d0400 symbol=Panel_GetFocusAncestor status=cleaned name=vgui::Panel::GetFocusAncestor subsys=vgui_and_input
extern "C" SharedParentRM* Panel_GetFocusAncestor(SharedParentRM* self)
{
    PanelStateRM* st = self->m_pState;
    if (st->m_b78)
        return nullptr;
    if (st->m_b00)
        return self;
    if (self->GetParent())
        return self->GetParent()->GetFocusAncestor();
    return nullptr;
}

// ---------------------------------------------------------------------------

// Thread-safe RichText wrappers guarding RichTextCommon and panel operations with a critical section.



struct ScrollBarRT2
{
    void** vtable;
    bool IsVisible()
    {
        typedef bool (*Fn)(ScrollBarRT2*);
        return (*(Fn*)((uint8_t*)vtable + 0x138))(this);
    }
    void SetValue(int v)
    {
        typedef void (*Fn)(ScrollBarRT2*, int);
        (*(Fn*)((uint8_t*)vtable + 0x778))(this, v);
    }
    int GetValue()
    {
        typedef int (*Fn)(ScrollBarRT2*);
        return (*(Fn*)((uint8_t*)vtable + 0x780))(this);
    }
};

struct RichTextLineRT2
{
    uint8_t pad00[0x27c];
    int32_t m_iStartIdx; // +0x27c
};

struct RichTextTS2
{
    void** vtable;
    uint8_t pad008[0x278];
    ScrollBarRT2* m_pVertScrollBar; // +0x280
    uint8_t m_bAllTextAlphaIsValid; // +0x288
    uint8_t pad289[3];
    uint8_t m_b28c;                 // +0x28c
    uint8_t pad28d[0x1b];
    int32_t m_i2a8;                 // +0x2a8
    uint8_t pad2ac[4];
    int32_t* m_pLineBreaks;         // +0x2b0
    uint8_t pad2b8[0x10];
    int32_t m_nNumLines;            // +0x2c8
    uint8_t pad2cc[0x2c];
    uint8_t m_bRecalcLineBreaks;    // +0x2f8
    uint8_t pad2f9[3];
    int32_t m_iFirstLineOffset;     // +0x2fc
    uint8_t pad300[4];
    int32_t m_iSelectStart;         // +0x304
    int32_t m_iSelectEnd;           // +0x308
    uint8_t pad30c[0x1c];
    char m_sz328[0x30];             // +0x328
    RichTextLineRT2** m_pLines;     // +0x358
    uint8_t pad360[0x10];
    int32_t m_nLineCount;           // +0x370
    uint8_t pad374[0x2c];
    uint8_t m_bScrollAtBottom;      // +0x3a0
    uint8_t pad3a1[0x27];
    uint8_t m_cs[0x28];             // +0x3c8

    void Repaint()
    {
        typedef void (*Fn)(RichTextTS2*);
        (*(Fn*)((uint8_t*)vtable + 0x28))(this);
    }
    void SetBgColor(int a)
    {
        typedef void (*Fn)(RichTextTS2*, int);
        (*(Fn*)((uint8_t*)vtable + 0x78))(this, a);
    }
    void InvalidateText()
    {
        typedef void (*Fn)(RichTextTS2*);
        (*(Fn*)((uint8_t*)vtable + 0x808))(this);
    }
    void ResetAll(int a)
    {
        typedef void (*Fn)(RichTextTS2*, int);
        (*(Fn*)((uint8_t*)vtable + 0x268))(this, a);
    }
    void SelectRange(int a, int b)
    {
        typedef void (*Fn)(RichTextTS2*, int, int);
        (*(Fn*)((uint8_t*)vtable + 0x890))(this, a, b);
    }
};

struct RTSLock
{
    void* cs;
    __forceinline RTSLock(void* p) : cs(p) { EnterCriticalSection(cs); }
    __forceinline ~RTSLock() { LeaveCriticalSection(cs); }
};

struct RTSLockT
{
    RichTextTS2* p;
    __forceinline RTSLockT(RichTextTS2* self) : p(self) { EnterCriticalSection(p->m_cs); }
    __forceinline ~RTSLockT() { LeaveCriticalSection(p->m_cs); }
};

// @decomp va=0x1404e0930 symbol=RichTextTS_GetNumLines status=cleaned name=vgui::RichTextThreadSafe::GetNumLines subsys=vgui_and_input
extern "C" int RichTextTS_GetNumLines(RichTextTS2* self)
{
    RTSLock lock(self->m_cs);
    return self->m_nNumLines;
}

// @decomp va=0x1404e0aa0 symbol=RichTextTS_IsScrollBarVisible status=cleaned name=vgui::RichTextThreadSafe::IsScrollBarVisible subsys=vgui_and_input
extern "C" bool RichTextTS_IsScrollBarVisible(RichTextTS2* self)
{
    RTSLock lock(self->m_cs);
    return self->m_pVertScrollBar->IsVisible();
}

// @decomp va=0x1404e0b40 symbol=RichTextTS_GetFlag28C status=cleaned name=vgui::RichTextThreadSafe::vfunc_277 subsys=vgui_and_input
extern "C" uint8_t RichTextTS_GetFlag28C(RichTextTS2* self)
{
    RTSLock lock(self->m_cs);
    return self->m_b28c;
}

// @decomp va=0x1404e0b80 symbol=RichTextTS_HasText status=cleaned name=vgui::RichTextThreadSafe::HasText subsys=vgui_and_input
extern "C" bool RichTextTS_HasText(RichTextTS2* self)
{
    RTSLock lock(self->m_cs);
    return self->m_i2a8 != 0;
}

// @decomp va=0x1404e17f0 symbol=RichTextTS_GetLastLineBreak status=cleaned name=vgui::RichTextThreadSafe::GetLastLineBreak subsys=vgui_and_input
extern "C" int RichTextTS_GetLastLineBreak(RichTextTS2* self)
{
    RTSLock lock(self->m_cs);
    return self->m_pLineBreaks[self->m_nNumLines - 1];
}

// @decomp va=0x1404e14c0 symbol=RichTextTS_GetSelectedRange status=cleaned name=vgui::RichTextThreadSafe::GetSelectedRange subsys=vgui_and_input
extern "C" bool RichTextTS_GetSelectedRange(RichTextTS2* self, int* pStart, int* pEnd)
{
    RTSLock lock(self->m_cs);
    if (self->m_iSelectStart == -1)
        return false;
    *pStart = self->m_iSelectStart;
    *pEnd = self->m_iSelectEnd;
    if (*pEnd < *pStart)
    {
        int tmp = *pStart;
        *pStart = *pEnd;
        *pEnd = tmp;
    }
    return true;
}

// @decomp va=0x1404e1840 symbol=RichTextTS_FindLineForIndex status=cleaned name=vgui::RichTextThreadSafe::FindLineForIndex subsys=vgui_and_input
extern "C" int RichTextTS_FindLineForIndex(RichTextTS2* self, int idx)
{
    RTSLock lock(self->m_cs);
    for (int i = 0; i < self->m_nLineCount; ++i)
    {
        if (self->m_pLines[i]->m_iStartIdx > idx)
            return i - 1;
    }
    return -1;
}

// @decomp va=0x1404e03c0 symbol=RichTextTS_InvalidateText status=cleaned name=vgui::RichTextThreadSafe::InvalidateText subsys=vgui_and_input
extern "C" void RichTextTS_InvalidateText(RichTextTS2* self)
{
    RTSLock lock(self->m_cs);
    self->InvalidateText();
    self->SetBgColor(0);
}

// @decomp va=0x1404e0540 symbol=RichTextTS_GotoTextStart status=cleaned name=vgui::RichTextThreadSafe::GotoTextStart subsys=vgui_and_input
extern "C" void RichTextTS_GotoTextStart(RichTextTS2* self)
{
    RTSLock lock(self->m_cs);
    self->m_iFirstLineOffset = 0;
    self->m_bRecalcLineBreaks = 1;
    self->m_pVertScrollBar->SetValue(0);
    self->Repaint();
}

// @decomp va=0x1404e0660 symbol=RichTextTS_OnMouseWheeled status=cleaned name=vgui::RichTextThreadSafe::OnMouseWheeled subsys=vgui_and_input
extern "C" void RichTextTS_OnMouseWheeled(RichTextTS2* self, int delta)
{
    RTSLock lock(self->m_cs);
    if (self->m_pVertScrollBar->IsVisible())
    {
        int cur = self->m_pVertScrollBar->GetValue();
        int next = cur - delta;
        self->m_pVertScrollBar->SetValue(next);
        self->m_bScrollAtBottom = 1;
    }
}


// @decomp va=0x1404e0970 symbol=RichTextTS_vfunc_14 status=cleaned name=vgui::RichTextThreadSafe::vfunc_14 subsys=vgui_and_input
extern "C" bool RichTextTS_vfunc_14(RichTextTS2* self, void* a)
{
    RTSLock lock(self->m_cs);
    return RichTextCommon_vfunc_14(self, a);
}

// @decomp va=0x1404e1380 symbol=RichTextTS_vfunc_283 status=cleaned name=vgui::RichTextThreadSafe::vfunc_283 subsys=vgui_and_input
extern "C" void* RichTextTS_vfunc_283(RichTextTS2* self, void* a, void* b, void* c)
{
    RTSLock lock(self->m_cs);
    return RichTextCommon_vfunc_283(self, a, b, c);
}

// @decomp va=0x1404e15b0 symbol=RichTextTS_vfunc_289 status=cleaned name=vgui::RichTextThreadSafe::vfunc_289 subsys=vgui_and_input
extern "C" int RichTextTS_vfunc_289(RichTextTS2* self, int a, int b)
{
    RTSLock lock(self->m_cs);
    return RichTextCommon_vfunc_289(self, a, b);
}

// @decomp va=0x1404e17a0 symbol=RichTextTS_vfunc_295 status=cleaned name=vgui::RichTextThreadSafe::vfunc_295 subsys=vgui_and_input
extern "C" int RichTextTS_vfunc_295(RichTextTS2* self, void* a)
{
    RTSLock lock(self->m_cs);
    return RichTextCommon_vfunc_295(self, a);
}

// @decomp va=0x1404e0bc0 symbol=RichTextTS_ResetText status=cleaned name=vgui::RichTextThreadSafe::ResetText subsys=vgui_and_input
extern "C" void RichTextTS_ResetText(RichTextTS2* self)
{
    RTSLock lock(self->m_cs);
    self->SelectRange(0, 0);
    self->ResetAll(0);
    typedef void (*Fn1)(RichTextTS2*, int);
    (*(Fn1*)((uint8_t*)self->vtable + 0x278))(self, 0);
    (*(Fn1*)((uint8_t*)self->vtable + 0x850))(self, 0);
}

struct ILocalizeRT2
{
    void** vtable;
    uint16_t Find(const char* name)
    {
        typedef uint16_t (*Fn)(ILocalizeRT2*, const char*);
        return (*(Fn*)((uint8_t*)vtable + 0x500))(this, name);
    }
};

extern "C" ILocalizeRT2* g_pLocalizeRT2;

extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(void* lpCriticalSection);
extern "C" void RichTextCommon_Dtor(RichTextTS2* self);
extern "C" void operator_delete_sized(void* p, size_t sz);
extern "C" void* g_RichTextTSVtbl[];

// @decomp va=0x1404dfdb0 symbol=RichTextTS_ScalarDtor status=cleaned name=vgui::RichTextThreadSafe::ScalarDeletingDtor subsys=vgui_and_input
extern "C" RichTextTS2* RichTextTS_ScalarDtor(RichTextTS2* self, uint32_t flags)
{
    self->vtable = g_RichTextTSVtbl;
    EnterCriticalSection(self->m_cs);
    LeaveCriticalSection(self->m_cs);
    DeleteCriticalSection(self->m_cs);
    RichTextCommon_Dtor(self);
    if (flags & 1)
        operator_delete_sized(self, 0x3f0);
    return self;
}

struct IInputRT2
{
    void** vtable;
    void SetKeyFocus(void* p)
    {
        typedef void (*Fn)(IInputRT2*, void*);
        (*(Fn*)((uint8_t*)vtable + 0x10))(this, p);
    }
};

extern "C" IInputRT2* g_pInputRT2;