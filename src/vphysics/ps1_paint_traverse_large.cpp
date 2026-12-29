// Source Engine vphysics: CMatSystemSurface::vfunc_141 (PaintTraverseEx) implementation.
#include "tier0/platform.h"

namespace
{
struct Stencil
{
    bool enabled;
    int fail, zFail, pass, compare, reference;
    unsigned testMask, writeMask;

    Stencil()
    {
        enabled = false;
        fail = zFail = 1;
        pass = 1;
        compare = 8;
        reference = 0;
        testMask = writeMask = ~0u;
    }
};

struct Context
{
    struct Methods
    {
        void* slot0;
        void (*Release)(Context*);
        void* slots2[24];
        void (*Clear)(Context*, bool, bool, bool);
        void* slots27[30];
        void (*RestoreMatrix)(Context*, int);
        void* slots58[91];
        void (*SetStencil)(Context*, const Stencil&);
    }* methods;

    void Release() { methods->Release(this); }
};

struct MaterialSystem
{
    struct Methods
    {
        void* slots[126];
        Context* (*GetContext)(MaterialSystem*);
    }* methods;
};
extern "C" MaterialSystem* g_Materials_14D40B320;

struct ContextRef
{
    Context* p;
    ContextRef(Context* ctx) : p(ctx) {}
    ~ContextRef() { if (p) p->Release(); }
    Context* operator->() const { return p; }
    operator Context*() const { return p; }
};

static FORCEINLINE Context* GetContext()
{
    return g_Materials_14D40B320->methods->GetContext(g_Materials_14D40B320);
}

struct PanelSystem
{
    struct Methods
    {
        void* slots[31];
        bool (*Visible)(PanelSystem*, void*);
        void* slots32[11];
        bool (*IsPopup)(PanelSystem*, void*);
        void* slot44;
        bool (*FullyVisible)(PanelSystem*, void*);
        void* slots46[18];
        void (*Paint)(PanelSystem*, void*, bool, bool, bool);
    }* methods;
};

struct Surface
{
    byte reserved[0xc0];
    void* root;
    byte pad[0x10150 - 0xc8];
    void* popups[8];
    int popupCount;
    byte pad2[0x10248 - 0x10194];
    float z;
};

static PanelSystem* g_Panels_14D40B358;
static bool g_Drawing_16721506F;
extern "C" bool g_Clipping_14D4108BE;
extern "C" void BeginDrawing_14053EFC0(Surface*);
extern "C" void PreparePanels_140546650(Surface*, void*, bool);
}

// @decomp va=0x140546a80 symbol=PaintTraverseEx_140546A80 status=cleaned name=CMatSystemSurface::vfunc_141 subsys=physics
extern "C" DECOMP_NOINLINE void PaintTraverseEx_140546A80(Surface* surface, void* panel, bool paintPopups)
{
    if (!g_Panels_14D40B358->methods->Visible(g_Panels_14D40B358, panel))
        return;

    PreparePanels_140546650(surface, panel, false);
    ContextRef ctx = GetContext();
    bool topLevel = false;
    Stencil state;
    if (!g_Drawing_16721506F)
    {
        topLevel = true;
        BeginDrawing_14053EFC0(surface);
        ctx->methods->Clear(ctx, false, true, true);
    }

    float savedZ = surface->z;
    surface->z = 0;
    if (panel == surface->root)
        g_Panels_14D40B358->methods->Paint(g_Panels_14D40B358, panel, true, true, true);
    else if (!paintPopups || !g_Panels_14D40B358->methods->IsPopup(g_Panels_14D40B358, panel))
        g_Panels_14D40B358->methods->Paint(g_Panels_14D40B358, panel, true, true, true);

    if (paintPopups)
    {
        for (int i = 0; i < surface->popupCount; ++i)
        {
            if (g_Panels_14D40B358->methods->FullyVisible(g_Panels_14D40B358, surface->popups[i]))
                g_Panels_14D40B358->methods->Paint(g_Panels_14D40B358, surface->popups[i], true, true, true);
        }
        surface->popupCount = 0;
    }
    surface->z = savedZ;
    if (topLevel)
    {
        state.enabled = false;
        ctx->methods->SetStencil(ctx, state);
        g_Clipping_14D4108BE = false;
        ContextRef bind = GetContext();
        bind->methods->RestoreMatrix(bind, 2);
        bind->methods->RestoreMatrix(bind, 0);
        bind->methods->RestoreMatrix(bind, 1);
        g_Drawing_16721506F = false;
    }
}
