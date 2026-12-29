// Source Engine vgui: vgui::ClientPanel91D450::DeleteClientPanel91D450 implementation.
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
struct ClientPanel91D450
{
    const void* methods;
    byte reserved[0x270];
    PanelVector items;
};
extern "C" char g_ClientPanel91D450Methods_14147B718[];
extern "C" void DestroyPanel_1404C3050(void*);
extern "C" void Delete_14117FCF0(void*, size_t);
}

// @decomp va=0x14091d450 symbol=DeleteClientPanel91D450_14091D450 status=cleaned name=sub_14091d450 subsys=client_entities
extern "C" DECOMP_NOINLINE ClientPanel91D450* DeleteClientPanel91D450_14091D450(ClientPanel91D450* menu, unsigned flags)
{
    menu->methods = g_ClientPanel91D450Methods_14147B718;
    menu->items.Clear();
    DestroyPanel_1404C3050(menu);
    if (flags & 1)
        Delete_14117FCF0(menu, sizeof(*menu));
    return menu;
}
