// Source Engine vgui: CDragDropHelperPanel::DeleteDragDropHelperPanel implementation.
#include "tier1/utl_buffer_purge.h"

namespace
{
struct ImageVector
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

struct DragDropHelperPanel
{
    byte panel[0x280];
    ImageVector images;
};
static_assert(sizeof(DragDropHelperPanel) == 0x2a0, "DragDropHelperPanel size");

extern "C" void DestroyPanel_1404C3050(void*);
extern "C" void Delete_14117FCF0(void*, size_t);
}

// @decomp va=0x1404d1f80 symbol=DeleteDragDropHelperPanel_1404D1F80 status=cleaned name=CDragDropHelperPanel::DeleteDragDropHelperPanel subsys=vgui_and_input
extern "C" DECOMP_NOINLINE DragDropHelperPanel* DeleteDragDropHelperPanel_1404D1F80(DragDropHelperPanel* panel, unsigned flags)
{
    panel->images.Clear();
    DestroyPanel_1404C3050(panel);
    if (flags & 1)
        Delete_14117FCF0(panel, sizeof(*panel));
    return panel;
}
