// Source Engine vphysics: vgui::MemoryBitmap::vfunc_0 (PaintMemoryBitmap) implementation.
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

struct Color { byte r, g, b, a; };

struct Surface
{
    byte reserved[24];
    int x, y;
    float alpha;
    byte pad[20];
    Color color;
    byte pad2[20];
    void* material;
    byte pad3[0x124 - 0x58];
    int texture;
};

struct Bitmap
{
    struct Methods
    {
        void* slots[3];
        void (*Size)(Bitmap*, int*, int*);
    }* methods;

    bool loaded, valid;
    const byte* pixels;
    int x, y;
    Color color;
    int width, height, texture;
};

struct TextureDictionary
{
    struct Methods
    {
        void* slots[7];
        void* (*Material)(TextureDictionary*, int);
        void* slot;
        void (*Coords)(TextureDictionary*, int, float*, float*, float*, float*);
    }* methods;
};

struct Vertex { float x, y, u, v; };
extern "C" TextureDictionary g_Textures_141F0B080;
extern "C" Surface g_Surface_1641EE770;
extern "C" void Upload_14054CEA0(Bitmap*, const byte*, int, int);
extern "C" void Flush_140544790(Surface*);
extern "C" bool Clip_14053B900(Vertex*, Vertex*, Vertex*, Vertex*);
extern "C" void Draw_14053FD30(Surface*, Vertex*, Vertex*, Color*);

static FORCEINLINE void Select(int id)
{
    if (id != g_Surface_1641EE770.texture)
    {
        Flush_140544790(&g_Surface_1641EE770);
        g_Surface_1641EE770.texture = id;
        if (id == -1)
        {
            ContextRef ctx = GetContext();
            ctx->methods->Bind(ctx, g_Surface_1641EE770.material, nullptr);
        }
    }
}

static FORCEINLINE void SetColor(int r, int g, int b, int a)
{
    auto& surface = g_Surface_1641EE770;
    surface.color.r = byte(r);
    surface.color.g = byte(g);
    surface.color.b = byte(b);
    surface.color.a = byte(int(a * surface.alpha));
}

static FORCEINLINE void Paint(int x, int y, int x1, int y1)
{
    auto& s = g_Surface_1641EE770;
    if (!s.color.a)
        return;
    float u0, v0, u1, v1;
    auto& dict = g_Textures_141F0B080;
    dict.methods->Coords(&dict, s.texture, &u0, &v0, &u1, &v1);
    Vertex input[2] = {
        {float(s.x + x), float(s.y + y), u0, v0},
        {float(s.x + x1), float(s.y + y1), u1, v1}
    };
    Vertex output[2];
    if (Clip_14053B900(input, input + 1, output, output + 1))
    {
        void* material = dict.methods->Material(&dict, s.texture);
        if (!material)
            material = s.material;
        {
            ContextRef ctx = GetContext();
            ctx->methods->Bind(ctx, material, nullptr);
        }
        Draw_14053FD30(&s, output, output + 1, &s.color);
    }
}
}

// @decomp va=0x14054cc50 symbol=PaintMemoryBitmap_14054CC50 status=cleaned name=vgui::MemoryBitmap::vfunc_0 subsys=physics
extern "C" DECOMP_NOINLINE void PaintMemoryBitmap_14054CC50(Bitmap* bitmap)
{
    if (!bitmap->valid)
        return;
    if (!bitmap->loaded)
        Upload_14054CEA0(bitmap, bitmap->pixels, bitmap->width, bitmap->height);
    Select(bitmap->texture);
    const Color& color = bitmap->color;
    SetColor(color.r, color.g, color.b, color.a);
    int width, height;
    bitmap->methods->Size(bitmap, &width, &height);
    Paint(bitmap->x, bitmap->y, bitmap->x + width, bitmap->y + height);
}
