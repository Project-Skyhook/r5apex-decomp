// vgui::Image filled rect, outlined rect, and line draw helpers
#include "tier0/platform.h"

namespace ImageDrawing
{
struct Image { void* methods; int x, y; };
struct Surface;
using Draw = void (*)(Surface*, int, int, int, int);
struct Surface { Draw* methods; };
extern Surface* surface_14D40B3B0;
}
using namespace ImageDrawing;

// @decomp va=0x1404a8be0 symbol=Image_DrawFilledRect_1404A8BE0 status=cleaned name=vgui::Image::DrawFilledRect subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Image_DrawFilledRect_1404A8BE0(Image* self, int x0, int y0, int x1, int y1)
{
    auto surface = surface_14D40B3B0;
    surface->methods[16](surface, self->x + x0, self->y + y0, self->x + x1, self->y + y1);
}

// @decomp va=0x1404a8c30 symbol=Image_DrawOutlinedRect_1404A8C30 status=cleaned name=vgui::Image::DrawOutlinedRect subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Image_DrawOutlinedRect_1404A8C30(Image* self, int x0, int y0, int x1, int y1)
{
    auto surface = surface_14D40B3B0;
    surface->methods[19](surface, self->x + x0, self->y + y0, self->x + x1, self->y + y1);
}

// @decomp va=0x1404a8c80 symbol=Image_DrawLine_1404A8C80 status=cleaned name=vgui::Image::DrawLine subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Image_DrawLine_1404A8C80(Image* self, int x0, int y0, int x1, int y1)
{
    auto surface = surface_14D40B3B0;
    surface->methods[20](surface, self->x + x0, self->y + y0, self->x + x1, self->y + y1);
}
