// Source Engine vphysics: CMatSystemSurface::vfunc_191 (Begin3DPaint) implementation.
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
        void* slots2[5];
        void (*SetTarget)(Context*, void*, void*, const void*, int);
        void* slots8[11];
        void (*Bind)(Context*, void*, void*);
        void* slots20[33];
        void (*SaveMatrix)(Context*, int);
        void* slots54[3];
        void (*RestoreMatrix)(Context*, int);
        void* slots58[25];
        void* (*Lock)(Context*, int, Mesh*, int);
        void* slot84;
        void (*Unlock)(Context*, int);
        void* slots86[10];
        void (*Draw)(Context*, Mesh*, int);
        void* slots97[46];
        void (*PushTarget)(Context*);
        void (*PopTarget)(Context*);
        void* slots145[4];
        void (*Clear)(Context*, const void*);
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
    byte reserved[0x60];
    void* target;
    byte pad[0x28];
    const char* targetName;
    byte namePad[16];
    size_t nameLength;
    byte state[0x1012c - 0xb0];
    int x0, x1, y0, y1;
    int mode;
    byte flags;
};

struct Viewport
{
    int x, y, width, height;
};

struct ClearState
{
    bool clear;
    int r, g, b;
    u64 mode, mask;
};

struct Textures
{
    struct Methods
    {
        void* slots[111];
        void* (*Find)(Textures*, const char*, bool);
    }* methods;
};
extern "C" Textures* g_Textures_14D40B378;
extern "C" void SetTarget_14032C520(void**, void*);
}

// @decomp va=0x140546cc0 symbol=Begin3DPaint_140546CC0 status=cleaned name=CMatSystemSurface::vfunc_191 subsys=physics
extern "C" DECOMP_NOINLINE void Begin3DPaint_140546CC0(Surface* surface, int x0, int y0, int x1, int y1)
{
    if (surface->flags & 2)
        return;
    surface->x0 = x0;
    surface->x1 = x1;
    surface->y0 = y0;
    surface->y1 = y1;
    surface->flags |= 1;
    ContextRef ctx = GetContext();
    ctx->methods->SaveMatrix(ctx, 0);
    ctx->methods->SaveMatrix(ctx, 1);
    ctx->methods->SaveMatrix(ctx, 2);
    if (!surface->target)
    {
        const char* name = "";
        if (surface->nameLength)
            name = surface->targetName;
        SetTarget_14032C520(&surface->target, g_Textures_14D40B378->methods->Find(g_Textures_14D40B378, name, true));
    }
    Viewport viewport = {0, 0, x1 - x0, y1 - y0};
    ctx->methods->PushTarget(ctx);
    ctx->methods->SetTarget(ctx, surface->target, nullptr, &viewport, 0);
    ClearState state;
    state.b = state.r = state.g = 1;
    state.mode = 8;
    state.mask = ~u64(0);
    state.clear = false;
    ctx->methods->Clear(ctx, &state);
}
