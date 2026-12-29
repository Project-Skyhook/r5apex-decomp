// @decomp-ltcg
extern "C" __declspec(selectany) int _fltused = 0x9875;
#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct Panel
{
    struct Methods { void* (*Handle)(Panel*); }* methods;
};
struct PanelManager
{
    struct Methods
    {
        void* slots[12];
        void (*GetSize)(PanelManager*, void*, int*, int*);
        void* slots1[6];
        void (*GetPosition)(PanelManager*, void*, int*, int*);
    }* methods;
};
extern "C" PanelManager* g_PanelManager_14D40B358;

struct Vertex
{
    float x, y, z, u, v;
    FORCEINLINE void SetPosition(float a, float b, float c)
    {
        x = a;
        y = b;
        z = c;
    }
};
struct Format { u64 attributes; int stride, reserved; void* data; };
struct Context
{
    struct Methods
    {
        void* slot;
        void (*Release)(Context*);
        void* slots0[17];
        void (*Bind)(Context*, void*, int);
        void* slots1[63];
        Vertex* (*Begin)(Context*, int, Format*, int);
        void* slot1;
        void (*End)(Context*, int);
        void* slots2[10];
        void (*Draw)(Context*, Format*, int);
    }* methods;
};
struct Display
{
    struct Methods
    {
        void* slots[126];
        Context* (*GetContext)(Display*);
    }* methods;
};
extern "C" Display* g_Display_14D40B378;
struct Bindings;
extern "C" void NetworkBindings_Clear_1402C3F20(Bindings*);
extern "C" bool Less_1402C3F00(const void*, const void*);
struct Bindings
{
    decltype(&Less_1402C3F00) compare;
    void* nodes;
    u64 capacity;
    s64 growth;
    u16 root, count, freeHead, last;
    void* elements;

    FORCEINLINE Bindings()
    {
        compare = Less_1402C3F00;
        _mm_storeu_si128(reinterpret_cast<__m128i*>(&nodes), _mm_setzero_si128());
        growth = 0;
        root = 0xffff;
        count = 0;
        freeHead = 0xffff;
        last = 0xffff;
        elements = nullptr;
    }
    FORCEINLINE ~Bindings() { NetworkBindings_Clear_1402C3F20(this); }
};
}

// @decomp va=0x1402c4310 symbol=DrawPanelTexture_1402C4310 status=cleaned name=DrawPanelTexture subsys=network
extern "C" DECOMP_NOINLINE void DrawPanelTexture_1402C4310(Panel* panel, void* material, int x, int y, int right, int bottom, int dx, int dy)
{
    Bindings bindings;
    int height;
    int width[2];
    auto manager = g_PanelManager_14D40B358;
    auto methods = manager->methods;
    methods->GetSize(manager, panel->methods->Handle(panel), &width[0], &height);
    float scale = 1.0f;
    if (bottom > height)
    {
        scale = float(height - y) / float(bottom - y);
        bottom = height;
    }
    if (bottom > y)
    {
        {
            int left, top;
            manager = g_PanelManager_14D40B358;
            methods = manager->methods;
            methods->GetPosition(manager, panel->methods->Handle(panel), &left, &top);
            x += left;
            y += top;
        }
        {
            manager = g_PanelManager_14D40B358;
            methods = manager->methods;
            methods->GetPosition(manager, panel->methods->Handle(panel), &height, &width[0]);
            right += height + dx;
            bottom += width[0] + dy;
        }
        auto context = g_Display_14D40B378->methods->GetContext(g_Display_14D40B378);
        context = reinterpret_cast<Context*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(context))));
        context->methods->Bind(context, material, 0);
        Format format = { 0x2000001, 20, 0, nullptr };
        Vertex* vertices = context->methods->Begin(context, 4, &format, 9);
        if (vertices)
        {
            vertices[0].SetPosition(float(x + dx), float(y + dy), 0);
            vertices[0].u = 0;
            vertices[0].v = 0;
            vertices[1].SetPosition(float(right), float(y + dy), 0);
            vertices[1].u = 1;
            vertices[1].v = 0;
            vertices[2].SetPosition(float(right), float(bottom), 0);
            vertices[2].u = 1;
            vertices[2].v = scale;
            vertices[3].SetPosition(float(x + dx), float(bottom), 0);
            vertices[3].u = 0;
            vertices[3].v = scale;
            context->methods->End(context, 4);
            context->methods->Draw(context, &format, 0);
        }
        context->methods->Release(context);
    }
}
