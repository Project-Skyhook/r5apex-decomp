// Source Engine vgui: vgui::FrameSystemButton::DeleteFrameSystemButton implementation.
#include "tier1/utl_buffer_purge.h"

namespace
{
struct Image
{
    struct Methods
    {
        void* slots[6];
        void (*Release)(Image*, unsigned);
    }* methods;
};
struct ImageVector
{
    BufferCleanup::Buffer memory;
    size_t count;
    FORCEINLINE void Clear()
    {
        count = 0;
        BufferCleanup::Purge(memory);
    }
};
struct FrameSystemButton
{
    const void* methods;
    byte reserved1[0x480];
    Image* arrow;
    byte reserved2[0x30];
    ImageVector images[2];
};
extern "C" char g_FrameButtonMethods_14137F3D8[];
extern "C" void DestroyButton_1404979A0(void*);
extern "C" void Delete_14117FCF0(void*, size_t);
}

// @decomp va=0x1404a3a60 symbol=DeleteFrameSystemButton_1404A3A60 status=cleaned name=vgui::FrameSystemButton::DeleteFrameSystemButton subsys=vgui_and_input
extern "C" DECOMP_NOINLINE FrameSystemButton* DeleteFrameSystemButton_1404A3A60(FrameSystemButton* button, unsigned flags)
{
    button->images[1].Clear();
    button->images[0].Clear();
    auto arrow = button->arrow;
    button->methods = g_FrameButtonMethods_14137F3D8;
    if (arrow)
        arrow->methods->Release(arrow, 1);
    DestroyButton_1404979A0(button);
    if (flags & 1)
        Delete_14117FCF0(button, sizeof(*button));
    return button;
}
