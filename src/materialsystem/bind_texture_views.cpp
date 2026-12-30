#include "tier0/platform.h"

namespace
{
struct TextureSlot
{
    void* view;
    byte reserved[24];
};

struct Context
{
    using Bind = void (*)(Context*, int, u32, void**);
    Bind* methods;
};
extern "C" Context* g_Context_14D3F7F10;
extern "C" TextureSlot g_Textures_167198988[];
}

// @decomp va=0x1403f08e0 symbol=BindTextureViews_1403F08E0 status=cleaned name=BindTextureViews subsys=rendering
extern "C" DECOMP_NOINLINE void BindTextureViews_1403F08E0(u32 mask, int first, u32 count, const int* handles)
{
    void* views[8];
    for (size_t i = 0; i < count; ++i)
    {
        int handle = handles[i];
        if (handle != -1)
            views[i] = g_Textures_167198988[handle & 0x7ff].view;
        else
            views[i] = nullptr;
    }
    if (mask & 2)
        g_Context_14D3F7F10->methods[8](g_Context_14D3F7F10, first, count, views);
    if (mask & 4)
        g_Context_14D3F7F10->methods[25](g_Context_14D3F7F10, first, count, views);
    if (mask & 1)
        g_Context_14D3F7F10->methods[67](g_Context_14D3F7F10, first, count, views);
    if (mask & 8)
        g_Context_14D3F7F10->methods[31](g_Context_14D3F7F10, first, count, views);
}
