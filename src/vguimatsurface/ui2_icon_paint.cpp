// Source Engine vguimatsurface: CIconImage::Paint implementation.
#include "tier0/platform.h"

namespace
{
struct DrawingContext
{
    void* reserved;
    void* device;
};

struct ContextSource
{
    struct Methods
    {
        void* reserved[2];
        DrawingContext* (*GetContext)(ContextSource*);
    }* methods;
};

struct IconImage
{
    void* methods;
    void* icon;
    int x;
    int y;
    int width;
    int height;
};
}

extern "C" ContextSource* g_ContextSource_1641E5598;
extern "C" __declspec(dllimport) int DrawIconEx(void*, int, int, void*, int, int, unsigned, void*, unsigned);

// @decomp va=0x140518d40 symbol=PaintIconImage_140518D40 status=cleaned name=CIconImage::Paint subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void PaintIconImage_140518D40(IconImage* image)
{
    if (image->icon && image->width && image->height)
    {
        void* device = g_ContextSource_1641E5598->methods->GetContext(g_ContextSource_1641E5598)->device;
        DrawIconEx(device, image->x, image->y, image->icon, image->width, image->height, 0, nullptr, 3);
    }
}
