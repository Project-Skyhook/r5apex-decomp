// @decomp-flags /d2ssa-sdsu-trees- /d2ssa-pre-
#include "tier1/utl_buffer_purge.h"

using namespace BufferCleanup;

namespace PanelCleanup
{
struct PanelVector
{
    Buffer memory;
    int count;
    FORCEINLINE void Clear()
    {
        count = 0;
        // The vector and the underlying memory each release their storage.
        Purge(memory);
        Purge(memory);
    }
};
struct Menu
{
    const char* table;
    byte panel[0x288];
    void* scrollbar;
    Buffer items;
    byte gap[32];
    PanelVector lists[4];
};

extern const char vtable_141394AA8[];
extern void ClearItems_1404BA520(Buffer*);
extern void DestroyPanel_1404C3050(void*);
}
using namespace PanelCleanup;

// @decomp va=0x14050c860 symbol=DestroyMenu_14050C860 status=matched name=sub_14050c860 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void DestroyMenu_14050C860(Menu* self)
{
    self->table = vtable_141394AA8;
    if (self->scrollbar)
    {
        using Destroy = void (*)(void*, unsigned);
        (*static_cast<Destroy**>(self->scrollbar))[37](self->scrollbar, 1);
    }
    self->lists[3].Clear();
    self->lists[2].Clear();
    self->lists[1].Clear();
    self->lists[0].Clear();
    ClearItems_1404BA520(&self->items);
    Purge(self->items);
    DestroyPanel_1404C3050(self);
}
