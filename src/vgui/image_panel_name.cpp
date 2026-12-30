#include <intrin.h>
#include "tier0/platform.h"
#include "tier0/memalloc.h"
#include <cstring>

namespace
{
struct ImagePanel
{
    byte reserved[0x110];
    char* name;
    bool scale, proportional;
    s64 handle;
};
extern "C" void Copy_1411BD6D0(char*, const char*, size_t);
extern "C" void Refresh_1404C9710(ImagePanel*);
}

// @decomp va=0x1404c95f0 symbol=ImagePanel_SetImageName status=cleaned subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void ImagePanel_SetImageName(ImagePanel* panel, const char* name, bool proportional, bool scale)
{
    u64 nameValueBits;
    _addcarry_u64(0, reinterpret_cast<u64>(name), 0, &nameValueBits);
    name = reinterpret_cast<const char*>(nameValueBits);

    char* old = panel->name;
    panel->proportional = proportional;
    panel->scale = scale;
    if (old)
    {
        if (name && !strcmp(old, name))
            return;
        MemAlloc_Get()->FreeImpl(old);
        panel->name = nullptr;
    }
    if (name)
    {
        int length = int(strlen(name));
        auto* alloc = MemAlloc_Get();
        ptrdiff_t size = ptrdiff_t(length) + 1;
        auto* text = static_cast<char*>(alloc->AllocImpl(size));
        panel->name = text;
        Copy_1411BD6D0(text, name, size);
        if (size > 0)
            text[size - 1] = 0;
    }
    panel->handle = -1;
    Refresh_1404C9710(panel);
}
