#include "tier0/platform.h"
namespace
{
struct Vertex
{
    byte data[24];
    void* handle;
    byte tail[16];
};
struct Index { byte data[8]; void* handle; };
struct Context
{
    struct Methods
    {
        void* pad;
        void (*Release)(Context*);
        void* pad2[75];
        bool (*Create)(Context*, int, int, int, u64, const void*, int, Vertex*);
        void* unused;
        bool (*CreateIndex)(Context*, int, const void*, int, Index*);
    }* methods;
};
struct Scope
{
    Context* ctx;
    Scope(Context* c) : ctx(c) {}
    ~Scope() { if (ctx) ctx->methods->Release(ctx); }
    Context* operator->() const { return ctx; }
    operator Context*() const { return ctx; }
};
struct Device
{
    struct Methods { void* pad[126]; Context* (*Get)(Device*); }* methods;
};
struct Mesh
{
    int counts[4];
    byte pad[0x48];
    const void* data[4];
    Vertex streams[4];
    unsigned flags;
};
struct World { byte pad[0x90]; Mesh* mesh; };
extern "C"
{
extern Device* g_Device_14D40B378;
extern World* g_World_141740D58;
extern int g_State_141717BBC;
extern Vertex g_Vertex_14B37BD28;
extern byte __ImageBase[];
extern Index g_Index_14B37BD60;
extern int g_VertexCount_14B37DA44, g_IndexCount_14B37DA48;
extern const void* g_Vertices_14B37D9D8;
extern const void* g_Indices_14B37D9E0;
extern const u64 g_Formats_1412FF440[4];
void Clear_14024B750();
void Error_140464C60(const char*, ...);
}
}

// @decomp va=0x14024b4b0 symbol=CreateStreams_14024B4B0 status=matched name=sub_14024b4b0 subsys=engine_core
extern "C" DECOMP_NOINLINE void CreateStreams_14024B4B0()
{
    g_State_141717BBC = 1;
    Clear_14024B750();
    Scope ctx = g_Device_14D40B378->methods->Get(g_Device_14D40B378);
    unsigned flags = g_World_141740D58->mesh->flags;
    bool cache = (flags & 1) != 0;
    bool cached = (flags & 2) != 0;
    auto* streams = reinterpret_cast<Vertex*>(__ImageBase + 0x0b37bd80);
    const auto* strides = reinterpret_cast<const int*>(__ImageBase + 0x12ff3d0);
    s64 remaining = 4;
    for (int i = 0; remaining; ++i, --remaining)
    {
        Mesh* mesh = g_World_141740D58->mesh;
        int count = mesh->counts[i];
        if (!count)
            continue;
        if (cached)
            streams[i] = mesh->streams[i];
        else
        {
            Vertex* stream = &streams[i];
            if (!ctx->methods->Create(ctx, 0, count, strides[i], g_Formats_1412FF440[i], mesh->data[i], 17, stream))
                Error_140464C60("Couldn't create a world static vertex buffer\n");
            if (cache)
                g_World_141740D58->mesh->streams[i] = *stream;
        }
    }
    if (cache)
        g_World_141740D58->mesh->flags |= 2;
    if (g_VertexCount_14B37DA44)
    {
        if (!ctx->methods->Create(ctx, 0, g_VertexCount_14B37DA44, 12, 1, g_Vertices_14B37D9D8, 17, &g_Vertex_14B37BD28))
            Error_140464C60("Couldn't create occluder vertex buffer\n");
        if (!ctx->methods->CreateIndex(ctx, g_IndexCount_14B37DA48, g_Indices_14B37D9E0, 17, &g_Index_14B37BD60))
            Error_140464C60("Couldn't create occluder index buffer\n");
    }
    else
    {
        g_Vertex_14B37BD28.handle = nullptr;
        g_Index_14B37BD60.handle = nullptr;
    }
}
