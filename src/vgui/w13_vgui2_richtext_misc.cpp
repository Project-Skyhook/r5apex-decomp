// RichTextCommon, SectionedListPanel, UtlVector, and Panel helper methods.

#include <stdint.h>
#include <string.h>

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
