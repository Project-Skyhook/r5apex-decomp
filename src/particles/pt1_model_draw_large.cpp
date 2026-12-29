// Source Engine particles: DrawParticleModel implementation.
#include "tier0/platform.h"

namespace
{
struct Matrix { float m[3][4]; };
struct RenderData
{
    u16 model;
    float color[3];
    float alpha;
    u16 skin;
    int body;
    int unused;
    byte flags;
};
struct DrawInfo
{
    void* header;
    void* hardware;
    void *renderable, *lighting;
    Matrix transform;
    int lod, body;
    u16 skin, reserved, decal, instance;
    byte flags;
    byte padding[15];
};
struct ModelCache
{
    struct Methods
    {
        void* slots[13];
        void* (*Header)(ModelCache*, u16, int);
        void* unused[4];
        void* (*Hardware)(ModelCache*, u16);
    }* methods;
};
struct Renderer
{
    struct Methods
    {
        void* slots[23];
        void (*Color)(Renderer*, const float*);
        void (*Alpha)(Renderer*, float, int);
        void (*Draw)(Renderer*, void*, DrawInfo*, const Matrix*, int);
    }* methods;
};
extern "C" void* g_RenderContext_14D40B320;
extern "C" ModelCache* g_ModelCache_14D40B328;
extern "C" Renderer* g_Renderer_14D40B330;
}

// @decomp va=0x140b06ab0 symbol=DrawParticleModel_140B06AB0 status=cleaned name=DrawParticleModel subsys=particles
extern "C" DECOMP_NOINLINE void DrawParticleModel_140B06AB0(const RenderData* data, const Matrix* matrix,
    const Matrix* bones, int flags, u16 instance)
{
    if (!g_RenderContext_14D40B320 || !g_ModelCache_14D40B328 || !g_Renderer_14D40B330 || data->model == 0xffff)
        return;

    g_Renderer_14D40B330->methods->Color(g_Renderer_14D40B330, data->color);
    g_Renderer_14D40B330->methods->Alpha(g_Renderer_14D40B330, data->alpha, 0);
    DrawInfo info;
    info.header = g_ModelCache_14D40B328->methods->Header(g_ModelCache_14D40B328, data->model, 0);
    info.hardware = g_ModelCache_14D40B328->methods->Hardware(g_ModelCache_14D40B328, data->model);
    info.renderable = nullptr;
    info.lod = -1;
    info.body = data->body;
    info.skin = data->skin;
    info.decal = 0;
    info.lighting = nullptr;
    info.transform = *matrix;
    info.instance = instance;
    info.flags = data->flags;
    g_Renderer_14D40B330->methods->Draw(g_Renderer_14D40B330, nullptr, &info, bones, flags);
}
