// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"

namespace
{
struct Panel
{
    struct Methods
    {
        void* (*GetPanel)(Panel*);
    }* methods;
    byte panel[0x1fc];
    float opacity;
    byte attributes[0x74];
    int verticalInset;
    int horizontalInset;
    int verticalBorder;
    int horizontalBorder;
    int textureId;
    float uInset;
    float vInset;
    byte textureNameAndFlags[0x10];
    byte red;
    byte green;
    byte blue;
};

struct Panels
{
    struct Methods
    {
        void* reserved[12];
        void (*GetSize)(Panels*, void*, int*, int*);
    }* methods;
};

struct Vertex
{
    float x;
    float y;
    float u;
    float v;
};

struct Surface
{
    struct Methods
    {
        void* reserved[14];
        void (*SetColor)(Surface*, int, int, int, int);
        void* drawing[28];
        void (*SetTexture)(Surface*, int);
        void* textureOptions[85];
        void (*DrawPolygon)(Surface*, int, const Vertex*);
    }* methods;
};

extern "C" Panels* g_Panels_14D40B358;
extern "C" Surface* g_Surface_14D40B3B0;
}

// @decomp va=0x1404e2c00 symbol=PaintNineSliceImage_1404E2C00 status=cleaned name=vgui::ScalableImagePanel::vfunc_134 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void PaintNineSliceImage_1404E2C00(Panel* panel)
{
    int width, height;
    Panels* panels = g_Panels_14D40B358;
    panels->methods->GetSize(panels, panel->methods->GetPanel(panel), &width, &height);
    g_Surface_14D40B3B0->methods->SetColor(g_Surface_14D40B3B0, panel->red, panel->green, panel->blue, static_cast<int>(panel->opacity));
    g_Surface_14D40B3B0->methods->SetTexture(g_Surface_14D40B3B0, panel->textureId);

    int y = 0;
    float v = 0.f;
    for (int row = 0; row < 3; ++row)
    {
        int x = 0;
        float u = 0.f;
        int h = panel->verticalBorder;
        float dv;
        if (row == 0 || row == 2)
            dv = panel->vInset;
        else
        {
            h = height - 2 * h;
            if (h < 0) h = 0;
            double middle = 1.0 - 2.f * panel->vInset;
            dv = float(middle > 0 ? middle : 0);
        }
        int col = 0;
        float bottom = float(y) + float(h);
        float v1 = v + dv;
        do
        {
            int w = panel->horizontalBorder;
            float du;
            if (col == 0 || col == 2)
                du = panel->uInset;
            else
            {
                w = width - 2 * w;
                if (w < 0) w = 0;
                double middle = 1.0 - 2.f * panel->uInset;
                du = float(middle > 0 ? middle : 0);
            }
            float right = float(x) + float(w);
            float u1 = u + du;
            Vertex rect[4] = {
                {float(x), float(y), u, v},
                {right, float(y), u1, v},
                {right, bottom, u1, v1},
                {float(x), bottom, u, v1}
            };
            g_Surface_14D40B3B0->methods->DrawPolygon(g_Surface_14D40B3B0, 4, rect);
            x = int(right);
            u = u1;
        } while (++col < 3);
        y = int(bottom);
        v = v1;
    }
    g_Surface_14D40B3B0->methods->SetTexture(g_Surface_14D40B3B0, 0);
}
