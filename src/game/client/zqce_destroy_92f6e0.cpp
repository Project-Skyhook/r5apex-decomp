// Source Engine vgui: CClientPanel92F6E0::DeleteClientPanel92F6E0 implementation.
#include "tier1/utl_buffer_purge.h"

namespace
{
struct PanelVector
{
    BufferCleanup::Buffer storage;
    int count;

    FORCEINLINE void Clear()
    {
        count = 0;
        BufferCleanup::Purge(storage);
        BufferCleanup::Purge(storage);
    }
};

struct ClientPanel92F6E0
{
    byte panel[0x2d8];
    PanelVector items;
    byte tail[0x60];
};
static_assert(sizeof(ClientPanel92F6E0) == 0x358, "ClientPanel92F6E0 size");

extern "C" void DestroyPanel_14049E930(void*);
extern "C" void Delete_14117FCF0(void*, size_t);
}

// @decomp va=0x14092f6e0 symbol=DeleteClientPanel92F6E0_14092F6E0 status=cleaned name=sub_14092f6e0 subsys=client_entities
extern "C" DECOMP_NOINLINE ClientPanel92F6E0* DeleteClientPanel92F6E0_14092F6E0(ClientPanel92F6E0* panel, unsigned flags)
{
    panel->items.Clear();
    DestroyPanel_14049E930(panel);
    if (flags & 1)
        Delete_14117FCF0(panel, sizeof(*panel));
    return panel;
}
