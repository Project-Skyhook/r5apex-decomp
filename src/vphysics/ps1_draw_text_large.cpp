// Source Engine vphysics: DrawTextV implementation.
#include <stdio.h>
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
    ~ContextRef() { if (p) p->Release(); }
    Context* operator->() const { return p; }
    operator Context*() const { return p; }
};

static FORCEINLINE Context* GetContext()
{
    return g_Materials_14D40B320->methods->GetContext(g_Materials_14D40B320);
}

struct Surface
{
    byte reserved[0x40];
    int x, y;
    byte pad[0x110 - 0x48];
    int font;
};

struct Localize
{
    struct Methods
    {
        void* slots[13];
        size_t (*ToWide)(Localize*, const char*, wchar_t*, size_t);
    }* methods;
};

extern "C" Localize* g_Localize_14D40B388;
extern "C" void SetColor_140544AA0(Surface*, int, int, int, int);
extern "C" void DrawText_1405450C0(Surface*, const wchar_t*, size_t);
}

// @decomp va=0x140547400 symbol=DrawTextV_140547400 status=cleaned name=DrawTextV subsys=physics
extern "C" DECOMP_NOINLINE void DrawTextV_140547400(Surface* surface, int font, int x, int y,
    int r, int g, int b, int a, const char* format, va_list args)
{
    char text[8192];
    wchar_t wide[8192];
    int n = _vsnprintf(text, sizeof(text), format, args);
    if (unsigned(n) > sizeof(text) - 1)
        text[sizeof(text) - 1] = 0;
    size_t len = g_Localize_14D40B388->methods->ToWide(g_Localize_14D40B388, text, wide, 8192);
    surface->x = x;
    surface->y = y;
    SetColor_140544AA0(surface, r, g, b, a);
    ContextRef ctx = GetContext();
    surface->font = font;
    DrawText_1405450C0(surface, wide, len - 1);
}
