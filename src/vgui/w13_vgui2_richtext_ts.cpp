// Thread-safe RichText wrappers guarding RichTextCommon and panel operations with a critical section.

#include <stdint.h>

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* lpCriticalSection);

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

extern "C" bool RichTextCommon_vfunc_14(RichTextTS2* self, void* a);
extern "C" void* RichTextCommon_vfunc_283(RichTextTS2* self, void* a, void* b, void* c);
extern "C" int RichTextCommon_vfunc_289(RichTextTS2* self, int a, int b);
extern "C" int RichTextCommon_vfunc_295(RichTextTS2* self, void* a);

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

