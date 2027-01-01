#include "tier0/platform.h"

extern "C" __declspec(dllimport) void* SetCursor(void*);
extern "C" void* g_Cursors_167F4FDA0[];

namespace
{
struct Surface
{
    byte reserved[0x88];
    void* volatile cursor;
};
}

// @decomp va=0x140518270 symbol=Surface_SetCursor_140518270 status=cleaned name=Surface_SetCursor subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Surface_SetCursor_140518270(Surface* self, unsigned index)
{
    if (index == 0)
        goto update;
    if (index > 14)
    {
        if (index != 15)
            goto update;
        return;
    }
    self->cursor = g_Cursors_167F4FDA0[index];
update:
    SetCursor(self->cursor);
}
