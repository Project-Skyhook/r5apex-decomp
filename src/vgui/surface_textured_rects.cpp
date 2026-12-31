#include "vgui/surface_draw.h"

using namespace MatSurface;

extern "C" bool ClipRect_14053B900(const Vertex*, const Vertex*, Vertex*, Vertex*);
extern "C" void BindMaterial_14053F620(Surface*, void*);
extern "C" void SubmitQuad_14053FD30(Surface*, const Vertex*, const Vertex*, const byte*);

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

// @decomp va=0x140540b40 symbol=MatSurface_DrawFilledRect status=cleaned subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void MatSurface_DrawFilledRect(Surface* self, int x0, int y0, int x1, int y1)
{
    auto materials = g_Materials_14D40B320;
    ContextRef context = materials->methods->GetContext(materials);
    if (self->color[3])
    {
        Vertex extent[2] = {
            { float(self->x + x0), float(self->y + y0), 0, 0 },
            { float(self->x + x1), float(self->y + y1), 0, 0 }
        };
        Vertex clipped[2];
        if (ClipRect_14053B900(&extent[0], &extent[1], &clipped[0], &clipped[1]))
        {
            void* white = self->defaultMaterial;

            materials = g_Materials_14D40B320;
            {
                BoundContext current(materials->methods->GetContext(materials));
                current.p->methods->Bind(current.p, white, nullptr);
            }
            SubmitQuad_14053FD30(self, &clipped[0], &clipped[1], self->color);
        }
    }
}
