#pragma once

#include "tier0/platform.h"
#include <stddef.h>

namespace MatSurface
{
struct Vertex { float x, y, u, v; };
struct Surface
{
    byte reserved[0x18];
    int x, y;
    byte pad20[0x18];
    byte color[4];
    byte pad3C[0x14];
    void* defaultMaterial;
    byte pad58[0xcc];
    int texture;
};
struct Dictionary
{
    struct Methods
    {
        void* pad00[7];
        void* (*GetMaterial)(Dictionary*, int);
        void* pad40[1];
        void (*GetTextureCoordinates)(Dictionary*, int, float*, float*, float*, float*);
    }* methods;
};
static_assert(offsetof(Surface, defaultMaterial) == 0x50, "Default material offset");
static_assert(offsetof(Surface, texture) == 0x124, "Texture ID offset");

struct Context
{
    struct Methods
    {
        void* pad00[1];
        void (*Release)(Context*);
        void* pad10[17];
        void (*Bind)(Context*, void*, void*);
    }* methods;
};

struct ContextRef
{
    Context* p;
    ContextRef(Context* ctx) : p(ctx) {}
    ~ContextRef() { if (p) p->methods->Release(p); }
};

struct BoundContext
{
    Context* const p;
    FORCEINLINE BoundContext(Context* ctx) : p(ctx) {}
    FORCEINLINE ~BoundContext() { p->methods->Release(p); }
};

struct Materials
{
    struct Methods
    {
        void* pad00[126];
        Context* (*GetContext)(Materials*);
    }* methods;
};
extern "C" Materials* g_Materials_14D40B320;
extern "C" Dictionary g_Dictionary_141F0B080;
}
