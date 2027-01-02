// VGUI2 / Engine: CEngineVGui::Paint.

#include "tier0/platform.h"

namespace EngineVGuiPaint
{
struct IMemAlloc
{
    virtual void* v0();
    virtual void* Alloc(size_t nSize);
    virtual void* v2();
    virtual void* v3();
    virtual void* v4();
    virtual void Free(void* pMem); // +0x28
};
extern "C" IMemAlloc* g_pMemAlloc_14D40B538;
extern "C" IMemAlloc* CreateGlobalMemAlloc_140462930();

static FORCEINLINE void MemFree(void* ptr)
{
    if (!g_pMemAlloc_14D40B538)
        g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
    g_pMemAlloc_14D40B538->Free(ptr);
}

struct UtlMemPtr
{
    void** m_pMemory;       // +0x00
    s64 m_nAllocCount;      // +0x08
    s64 m_nGrowSize;        // +0x10

    FORCEINLINE UtlMemPtr()
        : m_pMemory(nullptr)
        , m_nAllocCount(0)
        , m_nGrowSize(0)
    {}

    FORCEINLINE void Purge()
    {
        if (m_nGrowSize >= 0)
        {
            if (m_pMemory)
            {
                if (!g_pMemAlloc_14D40B538)
                    g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
                g_pMemAlloc_14D40B538->Free(m_pMemory);
                m_pMemory = nullptr;
            }
            m_nAllocCount = 0;
        }
    }

    FORCEINLINE ~UtlMemPtr()
    {
        Purge();
    }
};

struct PanelVec
{
    UtlMemPtr m_Memory;     // +0x00..+0x17
    int m_Size;             // +0x18

    FORCEINLINE PanelVec()
        : m_Memory()
        , m_Size(0)
    {}

    FORCEINLINE ~PanelVec()
    {
        m_Size = 0;
        m_Memory.Purge();
    }
};

#define VPAD(n) virtual void _pad_##n() {}
#define VPAD8(n) VPAD(n##_0) VPAD(n##_1) VPAD(n##_2) VPAD(n##_3) VPAD(n##_4) VPAD(n##_5) VPAD(n##_6) VPAD(n##_7)
#define VPAD16(n) VPAD8(n##_a) VPAD8(n##_b)
#define VPAD64(n) VPAD16(n##_0) VPAD16(n##_1) VPAD16(n##_2) VPAD16(n##_3)

struct IVGui
{
    VPAD8(a)            // 0..7 (0x00..0x38)
    VPAD(a8)            // 8 (0x40)
    virtual void* GetEmbeddedPanel() = 0; // slot 9 = +0x48
    VPAD(a10) VPAD(a11) VPAD(a12) VPAD(a13) VPAD(a14) VPAD(a15) // 10..15
    VPAD16(b)           // 16..31
    VPAD16(c)           // 32..47
    VPAD16(d)           // 48..63
    VPAD64(e)           // 64..127 (0x200..0x3f8)
    VPAD8(f)            // 128..135 (0x400..0x438)
    VPAD(f0) VPAD(f1) VPAD(f2) VPAD(f3) VPAD(f4) // 136..140 (0x440..0x460)
    virtual void PaintTraverse(void* vpanel, bool forceRepaint) = 0; // slot 141 = +0x468
};

struct IPanel
{
    VPAD16(a)           // 0..15 (0x00..0x78)
    VPAD8(b)            // 16..23 (0x80..0xb8)
    VPAD(b0) VPAD(b1) VPAD(b2) VPAD(b3) VPAD(b4) VPAD(b5) // 24..29 (0xc0..0xe8)
    virtual void SetVisible(void* vpanel, bool state) = 0; // slot 30 = +0xf0
    VPAD(c0)            // 31 (0xf8)
    virtual void SetParent(void* vpanel, void* newParent) = 0; // slot 32 = +0x100
    virtual int GetChildCount(void* vpanel) = 0; // slot 33 = +0x108
    virtual void* GetChild(void* vpanel, int index) = 0; // slot 34 = +0x110
    VPAD(d0) VPAD(d1) VPAD(d2) VPAD(d3) // 35..38 (0x118..0x130)
    virtual void* GetParent(void* vpanel) = 0; // slot 39 = +0x138
    VPAD8(e)            // 40..47 (0x140..0x178)
    VPAD16(f)           // 48..63 (0x180..0x1f8)
    VPAD16(g)           // 64..79 (0x200..0x278)
    VPAD(g0) VPAD(g1) VPAD(g2) VPAD(g3) // 80..83 (0x280..0x298)
    virtual int GetScreenSlot(void* vpanel) = 0; // slot 84 = +0x2a0
};

struct IRenderContext
{
    VPAD(v0)
    virtual void Release() = 0; // slot 1 = +0x08
};

struct ScopedRenderContext
{
    IRenderContext* m_pCtx;
    FORCEINLINE ScopedRenderContext(IRenderContext* ctx) : m_pCtx(ctx) {}
    FORCEINLINE ~ScopedRenderContext()
    {
        if (m_pCtx)
            m_pCtx->Release();
    }
};

struct IMaterialSystem
{
    VPAD16(a)           // 0..15 (0x00..0x78)
    VPAD16(b)           // 16..31 (0x80..0xf8)
    VPAD16(c)           // 32..47 (0x100..0x178)
    VPAD8(d)            // 48..55 (0x180..0x1b8)
    VPAD(d0)            // 56 (0x1c0)
    virtual void GetBackBufferDimensions(int* w, int* h) = 0; // slot 57 = +0x1c8
    VPAD(d2) VPAD(d3) VPAD(d4) VPAD(d5) VPAD(d6) VPAD(d7) // 58..63
    VPAD64(e)           // 64..127 (0x200..0x3f8 -> wait: 0x3f0 is slot 126!)
};

struct IMaterialSystemV
{
    VPAD16(a)           // 0..15 (0x00..0x78)
    VPAD16(b)           // 16..31 (0x80..0xf8)
    VPAD16(c)           // 32..47 (0x100..0x178)
    VPAD8(d)            // 48..55 (0x180..0x1b8)
    VPAD(d0)            // 56 (0x1c0)
    virtual void GetBackBufferDimensions(int* w, int* h) = 0; // slot 57 = +0x1c8
    VPAD(d2) VPAD(d3) VPAD(d4) VPAD(d5) VPAD(d6) VPAD(d7) // 58..63
    VPAD16(e0)          // 64..79 (0x200..0x278)
    VPAD16(e1)          // 80..95 (0x280..0x2f8)
    VPAD16(e2)          // 96..111 (0x300..0x378)
    VPAD8(e3)           // 112..119 (0x380..0x3b8)
    VPAD(e4) VPAD(e5) VPAD(e6) VPAD(e7) VPAD(e8) VPAD(e9) // 120..125 (0x3c0..0x3e8)
    virtual IRenderContext* GetRenderContext() = 0; // slot 126 = +0x3f0
};

struct IGameUI
{
    VPAD64(a)           // 0..63 (0x000..0x1f8)
    VPAD16(b)           // 64..79 (0x200..0x278)
    virtual void* GetRootPanel() = 0; // slot 80 = +0x280
};

struct PanelObj
{
    virtual void* GetVPanel() = 0; // slot 0 = +0x00
    VPAD(p1) VPAD(p2) VPAD(p3) VPAD(p4) // 1..4 (0x08..0x20)
    virtual void Repaint() = 0; // slot 5 = +0x28
};

struct SplitScreenVtbl
{
    void* pad[5];
    int (*GetActiveSlot)(void* self); // +0x28
};

struct SplitScreenMgr
{
    SplitScreenVtbl* vtbl;
};

struct ConVar
{
    u8 pad00[0x6c];
    int m_nValue;       // +0x6c
};

struct CEngineVGui
{
    u8 pad00[0x48];
    PanelObj* m_pStaticRootPanel;   // +0x48
    PanelObj* m_pClientRootPanel;   // +0x50
    PanelObj* m_pFocusPanel;        // +0x58
    u8 pad60[0x20];
    PanelObj* m_pPanel80;           // +0x80
    u8 pad88[0x08];
    PanelObj* m_pPanel90;           // +0x90
    u8 pad98[0x50];
    u8 m_nFlags;                    // +0xe8
};

extern "C" int g_nProfile_141716E1C;
extern "C" IVGui* g_pVGui_14D40B3B0;
extern "C" IPanel* g_pPanel_14D40B358;
extern "C" IMaterialSystemV* g_pMatSystem_14D40B378;
extern "C" ConVar* g_pDrawVGuiConVar_141742668;
extern "C" IGameUI* g_pGameUI_14B37C3C0;
extern "C" SplitScreenMgr g_SplitScreenMgr_14180A080;

extern "C" void ProfileMark_14045BF20(int val, int a2, s64 a3);
extern "C" void Panel_SetBounds_1404C3930(PanelObj* panel, int x, int y, int w, int h);
extern "C" void AddPaintPanel_140283C00(PanelVec* vec, void* vpanel);
extern "C" void PaintPanels_140283E10(PanelVec* vec, void* embeddedPanel, int mode);

static FORCEINLINE IPanel* ipanel() { return g_pPanel_14D40B358; }
static FORCEINLINE IVGui* ivgui() { return g_pVGui_14D40B3B0; }

} // namespace EngineVGuiPaint

using namespace EngineVGuiPaint;

// @decomp va=0x140283fd0 symbol=EnginePaint_140283FD0 status=cleaned name=CEngineVGui::Paint subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void EnginePaint_140283FD0(CEngineVGui* __restrict self, int mode)
{
    ProfileMark_14045BF20(g_nProfile_141716E1C, 0, -1);
    g_nProfile_141716E1C = 0x3000;

    if (!self->m_pStaticRootPanel)
        return;

    void* embeddedPanel = ivgui()->GetEmbeddedPanel();
    if (!embeddedPanel)
        return;

    if (g_pDrawVGuiConVar_141742668->m_nValue == 0)
        return;

    if (self->m_nFlags & 4)
        return;

    ScopedRenderContext renderCtx(g_pMatSystem_14D40B378->GetRenderContext());

    int w, h;
    g_pMatSystem_14D40B378->GetBackBufferDimensions(&w, &h);

    PanelObj* root = self->m_pStaticRootPanel;
    Panel_SetBounds_1404C3930(root, 0, 0, w, h);
    root->Repaint();

    PanelVec panels;
    void* gameUIPanel = g_pGameUI_14B37C3C0 ? g_pGameUI_14B37C3C0->GetRootPanel() : nullptr;

    switch (mode)
    {
    case 1:
    {
        int count = ipanel()->GetChildCount(self->m_pClientRootPanel->GetVPanel());
        for (int i = 0; i < count; ++i)
        {
            void* child = ipanel()->GetChild(self->m_pClientRootPanel->GetVPanel(), i);
            if (child && child != gameUIPanel)
                AddPaintPanel_140283C00(&panels, child);
        }
        break;
    }
    case 2:
    {
        int count = ipanel()->GetChildCount(self->m_pClientRootPanel->GetVPanel());
        for (int i = 0; i < count; ++i)
        {
            void* child = ipanel()->GetChild(self->m_pClientRootPanel->GetVPanel(), i);
            if (child && child != gameUIPanel)
            {
                if (ipanel()->GetScreenSlot(child) == g_SplitScreenMgr_14180A080.vtbl->GetActiveSlot(&g_SplitScreenMgr_14180A080))
                    AddPaintPanel_140283C00(&panels, child);
            }
        }
        break;
    }
    }

    if (self->m_nFlags & 1)
        AddPaintPanel_140283C00(&panels, self->m_pFocusPanel->GetVPanel());

    if (self->m_pPanel80)
        ipanel()->SetVisible(self->m_pPanel80->GetVPanel(), false);
    if (self->m_pPanel90)
        ipanel()->SetVisible(self->m_pPanel90->GetVPanel(), false);

    PaintPanels_140283E10(&panels, embeddedPanel, mode);

    if (self->m_pPanel80 && (mode & 1))
    {
        ipanel()->SetVisible(self->m_pPanel80->GetVPanel(), true);
        void* oldParent = ipanel()->GetParent(self->m_pPanel80->GetVPanel());
        ipanel()->SetParent(self->m_pPanel80->GetVPanel(), nullptr);
        ivgui()->PaintTraverse(self->m_pPanel80->GetVPanel(), false);
        ipanel()->SetParent(self->m_pPanel80->GetVPanel(), oldParent);
    }
}
