// @decomp-ltcg
#include "tier0/platform.h"

namespace
{
struct Mesh
{
    u64 format;
    unsigned stride;
    unsigned offset;
    void* vertices;
};

struct Context
{
    struct Methods
    {
        void* slot0;
        void (*Release)(Context*);
        void* slots2[17];
        void (*Bind)(Context*, void*, void*);
        void* slots20[37];
        void (*RestoreMatrix)(Context*, int);
        void* slots58[25];
        void* (*Lock)(Context*, int, Mesh*, int);
        void* slot84;
        void (*Unlock)(Context*, int);
        void* slots86[10];
        void (*Draw)(Context*, Mesh*, int);
        void* slots97[47];
        void (*PopTarget)(Context*);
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
    ~ContextRef() { p->Release(); }
    Context* operator->() const { return p; }
    operator Context*() const { return p; }
};

static FORCEINLINE Context* GetContext()
{
    return g_Materials_14D40B320->methods->GetContext(g_Materials_14D40B320);
}

struct Surface
{
    byte reserved[0xd0];
    void** popups;
    byte storage[16];
    int count;
    byte state[0x10248 - 0xec];
    float z;
};

struct PanelSystem
{
    struct Methods
    {
        void* slots[45];
        bool (*Visible)(PanelSystem*, void*);
        void* slots46[18];
        void (*Paint)(PanelSystem*, void*, bool, int, bool);
        void* slots65[16];
        bool (*Topmost)(PanelSystem*, void*);
    }* methods;
};

extern "C" PanelSystem* g_Panels_14D40B358;
extern "C" bool g_Painting_14D4108BE;
extern "C" bool g_Drawing_16721506F;
extern "C" void BeginPaint_14053EFC0(Surface*);
}

// @decomp va=0x140546900 symbol=PaintPopups_140546900 status=cleaned name=CMatSystemSurface::vfunc_142 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void PaintPopups_140546900(Surface* surface)
{
    BeginPaint_14053EFC0(surface);
    int count = surface->count;
    float depth = float(count);
    float saved = surface->z;
    surface->z = 0;
    for (int pass = 0; pass < 2; ++pass)
    {
        bool topmost = pass != 0;
        int layer = 0;
        for (size_t i = 0; i != size_t(count); ++layer, ++i)
        {
            void* panel = surface->popups[i];
            if (topmost == g_Panels_14D40B358->methods->Topmost(g_Panels_14D40B358, panel)
                && g_Panels_14D40B358->methods->Visible(g_Panels_14D40B358, panel))
            {
                PanelSystem* panels = g_Panels_14D40B358;
                surface->z = float(layer) / depth;
                panels->methods->Paint(panels, panel, true, 0, true);
            }
        }
    }
    surface->z = saved;
    g_Painting_14D4108BE = false;
    ContextRef ctx = GetContext();
    ctx->methods->RestoreMatrix(ctx, 2);
    ctx->methods->RestoreMatrix(ctx, 0);
    ctx->methods->RestoreMatrix(ctx, 1);
    g_Drawing_16721506F = false;
}
