// @decomp-flags /d2SSAOptimizer-
#include "tier0/platform.h"

namespace
{
struct Surface
{
    struct Methods
    {
        void* slots[16];
        void (*DrawFilledRect)(Surface*, int, int, int, int);
    }* methods;
};
extern "C" Surface* g_Surface_14D40B3B0;
}

// @decomp va=0x1404ac190 symbol=Label_DrawDashedLine_1404AC190 status=cleaned name=vgui::Label::DrawDashedLine subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Label_DrawDashedLine_1404AC190(void*, int startx, int y1, int x2, int y2, int dash, int gap)
{
    int x1 = startx;
    if (x2 - x1 > y2 - y1)
    {
        do
        {
            auto surface = g_Surface_14D40B3B0;
            int edge = x1 + dash;
            if (edge > x2)
                surface->methods->DrawFilledRect(surface, x1, y1, x2, y2);
            else
                surface->methods->DrawFilledRect(surface, x1, y1, edge, y2);
            x1 = edge + gap;
        } while (x1 <= x2);
    }
    else
    {
        do
        {
            auto surface = g_Surface_14D40B3B0;
            int edge = y1 + dash;
            if (edge > y2)
                surface->methods->DrawFilledRect(surface, x1, y1, x2, y2);
            else
                surface->methods->DrawFilledRect(surface, x1, y1, x2, edge);
            y1 = edge + gap;
        } while (y1 <= y2);
    }
}
