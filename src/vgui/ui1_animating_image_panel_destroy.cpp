// Source Engine vgui: vgui::AnimatingImagePanel::DeleteAnimatingImagePanel implementation.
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

struct AnimatingImagePanel
{
    byte panel[0x288];
    ImageVector images;
    void* image;
    byte flags[3];
};
static_assert(sizeof(AnimatingImagePanel) == 0x2b8, "AnimatingImagePanel size");

extern "C" void DestroyPanel_1404C3050(void*);
extern "C" void Delete_14117FCF0(void*, size_t);
}

// @decomp va=0x140483f90 symbol=DeleteAnimatingImagePanel_140483F90 status=cleaned name=vgui::AnimatingImagePanel::DeleteAnimatingImagePanel subsys=vgui_and_input
extern "C" DECOMP_NOINLINE AnimatingImagePanel* DeleteAnimatingImagePanel_140483F90(AnimatingImagePanel* panel, unsigned flags)
{
    panel->images.Clear();
    DestroyPanel_1404C3050(panel);
    if (flags & 1)
        Delete_14117FCF0(panel, sizeof(*panel));
    return panel;
}
