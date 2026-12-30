#include "tier0/platform.h"

namespace
{
struct Vertex { float x, y, u, v; };
struct Surface
{
    byte reserved[0x18];
    int x, y;
    byte pad20[0x18];
    byte color[4];
    byte pad3C[0xe8];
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
extern "C" Dictionary g_Dictionary_141F0B080;
extern "C" bool ClipRect_14053B900(const Vertex*, const Vertex*, Vertex*, Vertex*);
extern "C" void BindMaterial_14053F620(Surface*, void*);
extern "C" void SubmitQuad_14053FD30(Surface*, const Vertex*, const Vertex*, const byte*);
}

// @decomp va=0x140542120 symbol=MatSurface_DrawTexturedRect status=cleaned subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void MatSurface_DrawTexturedRect(Surface* self, int x0, int y0, int x1, int y1)
{
    if (!self->color[3])
        return;
    float u0, v0, u1, v1;
    auto dictionary = &g_Dictionary_141F0B080;
    dictionary->methods->GetTextureCoordinates(dictionary, self->texture, &u0, &v0, &u1, &v1);
    Vertex extent[2], clipped[2];
    auto& a = extent[0];
    auto& b = extent[1];
    auto& first = clipped[0];
    auto& second = clipped[1];

    a.x = float(self->x + x0);
    a.y = float(self->y + y0);
    a.u = u0;
    a.v = v0;
    b.x = float(self->x + x1);
    b.y = float(self->y + y1);
    b.u = u1;
    b.v = v1;
    if (ClipRect_14053B900(&a, &b, &first, &second))
    {
        BindMaterial_14053F620(self, dictionary->methods->GetMaterial(dictionary, self->texture));
        SubmitQuad_14053FD30(self, &first, &second, self->color);
    }
}

// @decomp va=0x1405424a0 symbol=MatSurface_DrawTexturedSubRect status=cleaned subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void MatSurface_DrawTexturedSubRect(Surface* self, int x0, int y0, int x1, int y1, float s0, float t0, float s1, float t1)
{
    if (!self->color[3])
        return;
    float u0, v0, u1, v1;
    auto dictionary = &g_Dictionary_141F0B080;
    dictionary->methods->GetTextureCoordinates(dictionary, self->texture, &u0, &v0, &u1, &v1);
    Vertex extent[2], clipped[2];
    auto& a = extent[0];
    auto& b = extent[1];
    auto& first = clipped[0];
    auto& second = clipped[1];
    float du = u1 - u0;
    float dv = v1 - v0;

    a.x = float(self->x + x0);
    a.y = float(self->y + y0);
    a.u = u0 + du * s0;
    a.v = v0 + dv * t0;
    b.x = float(self->x + x1);
    b.y = float(self->y + y1);
    b.u = u0 + du * s1;
    b.v = v0 + dv * t1;
    if (ClipRect_14053B900(&a, &b, &first, &second))
    {
        BindMaterial_14053F620(self, dictionary->methods->GetMaterial(dictionary, self->texture));
        SubmitQuad_14053FD30(self, &first, &second, self->color);
    }
}
