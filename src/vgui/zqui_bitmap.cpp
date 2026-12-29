// VGUI: paints a vgui::Bitmap via the surface interface.
#include "tier0/platform.h"

namespace
{
struct Vertex
{
    float x, y, u, v;
};
struct Surface
{
    struct Methods
    {
        void* slots[14];
        void (*SetColor)(Surface*, int, int, int, int);
        void* pad[28];
        void (*SetTexture)(Surface*, int);
        void (*TextureSize)(Surface*, int, int*, int*);
        void (*DrawTexture)(Surface*, int, int, int, int);
        void* pad2[6];
        int (*CreateTexture)(Surface*, bool);
        void* pad3[76];
        void (*DrawPolygon)(Surface*, int, Vertex*);
    }* methods;
};
struct Bitmap
{
    struct Methods
    {
        void* slots[3];
        void (*GetSize)(Bitmap*, int*, int*);
    }* methods;
    int texture;
    bool loaded, visible;
    byte reserved[10];
    int x, y;
    byte r, g, b, a;
    int reserved2;
    int width, height;
    int pad[2];
    int rotation;
};
extern "C" Surface* g_Surface_14D410958;
extern "C" void Load_14052A150(Bitmap*);
}

// @decomp va=0x140529e30 symbol=Bitmap_Paint_140529E30 status=cleaned name=vgui::Bitmap::vfunc_0 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Bitmap_Paint_140529E30(Bitmap* self)
{
    if (!self->visible)
        return;
    if (self->texture == -1)
        self->texture = g_Surface_14D410958->methods->CreateTexture(g_Surface_14D410958, false);
    if (!self->loaded)
        Load_14052A150(self);
    g_Surface_14D410958->methods->SetColor(g_Surface_14D410958, self->r, self->g, self->b, self->a);
    g_Surface_14D410958->methods->SetTexture(g_Surface_14D410958, self->texture);
    if (!self->width)
        self->methods->GetSize(self, &self->width, &self->height);
    int h = self->height;
    if (!self->rotation)
        g_Surface_14D410958->methods->DrawTexture(g_Surface_14D410958, self->x, self->y, self->x + self->width, self->y + h);
    else
    {
        Vertex quad[4];
        quad[0].x = 0;
        quad[0].y = 0;
        quad[1].x = static_cast<float>(self->width);
        quad[1].y = 0;
        quad[2].x = static_cast<float>(self->width);
        quad[2].y = static_cast<float>(h);
        quad[3].x = 0;
        quad[3].y = static_cast<float>(h);
        switch (self->rotation)
        {
        case 1:
            quad[0].u = 1; quad[0].v = 0;
            quad[1].u = 1; quad[1].v = 1;
            quad[2].u = 0; quad[2].v = 1;
            quad[3].u = 0; quad[3].v = 0;
            break;
        case 2:
            quad[0].u = 0; quad[0].v = 1;
            quad[1].u = 0; quad[1].v = 0;
            quad[2].u = 1; quad[2].v = 0;
            quad[3].u = 1; quad[3].v = 1;
            break;
        case 3:
            quad[0].u = 1; quad[0].v = 1;
            quad[1].u = 0; quad[1].v = 1;
            quad[2].u = 0; quad[2].v = 0;
            quad[3].u = 1; quad[3].v = 0;
            break;
        }
        g_Surface_14D410958->methods->DrawPolygon(g_Surface_14D410958, 4, quad);
    }
}

