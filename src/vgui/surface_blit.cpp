#include "tier0/platform.h"

namespace
{
struct Platform
{
    void* window;
    void* source;
    void* target;
    byte reserved[16];
    void* region;
};
struct Window
{
    struct Methods
    {
        void* pad[2];
        Platform* (*GetPlatform)(Window*);
        void* pad18[15];
        void (*GetSize)(Window*, int*, int*);
    }* methods;
};
extern "C" void* (*GetDC_141296C78)(void*);
extern "C" int (*ReleaseDC_141296AB8)(void*, void*);
extern "C" int (*SetRectRgn_141296170)(void*, int, int, int, int);
extern "C" void* (*SelectObject_141296230)(void*, void*);
extern "C" int (*SetViewportOrgEx_1412961A0)(void*, int, int, void*);
extern "C" int (*BitBlt_141296220)(void*, int, int, int, int, void*, int, int, unsigned);
}

// @decomp va=0x140517ad0 symbol=Surface_BlitWindow status=cleaned subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Surface_BlitWindow(void*, Window* window)
{
    if (!window->methods->GetPlatform(window))
        return;
    auto platform = window->methods->GetPlatform(window);
    int width, height;
    window->methods->GetSize(window, &width, &height);
    platform->target = GetDC_141296C78(platform->window);
    SetRectRgn_141296170(platform->region, 0, 0, width, height);
    SelectObject_141296230(platform->source, platform->region);
    SetViewportOrgEx_1412961A0(platform->source, 0, 0, nullptr);
    BitBlt_141296220(platform->target, 0, 0, width, height, platform->source, 0, 0, 0xcc0020);
    ReleaseDC_141296AB8(platform->window, platform->target);
    platform->target = nullptr;
}
