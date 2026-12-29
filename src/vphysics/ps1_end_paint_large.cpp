// Source Engine vphysics: CMatSystemSurface::vfunc_192 (End3DPaint) implementation.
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
    byte reserved[0x50];
    void* material;
    byte pad[0x1012c - 0x58];
    int x, y, width, height;
    int mode;
    byte flags;
};
extern "C" void Restore_140546F40(Surface*, int, int, int, int, bool);
}

// @decomp va=0x140546e60 symbol=End3DPaint_140546E60 status=cleaned name=CMatSystemSurface::vfunc_192 subsys=physics
extern "C" DECOMP_NOINLINE void End3DPaint_140546E60(Surface* surface, bool copy)
{
    surface->flags &= ~1;
    ContextRef ctx = GetContext();
    ctx->methods->RestoreMatrix(ctx, 0);
    ctx->methods->RestoreMatrix(ctx, 1);
    ctx->methods->RestoreMatrix(ctx, 2);
    ctx->methods->PopTarget(ctx);
    Restore_140546F40(surface, surface->x, surface->width, surface->y, surface->height, copy);
    void* material = surface->material;
    ContextRef bind = GetContext();
    bind->methods->Bind(bind, material, nullptr);
}
