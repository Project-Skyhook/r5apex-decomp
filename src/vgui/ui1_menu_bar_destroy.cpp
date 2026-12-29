// Source Engine vgui: vgui::MenuBar::DeleteMenuBar implementation.
#include "tier1/utl_buffer_purge.h"

namespace
{
struct ButtonVector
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
struct MenuBar
{
    const void* methods;
    byte reserved[0x278];
    ButtonVector buttons;
    void* visibleMenu;
};
extern "C" char g_MenuBarMethods_14137EC10[];
extern "C" void DestroyPanel_1404C3050(void*);
extern "C" void Delete_14117FCF0(void*, size_t);
}

// @decomp va=0x1404bab10 symbol=DeleteMenuBar_1404BAB10 status=cleaned name=vgui::MenuBar::DeleteMenuBar subsys=vgui_and_input
extern "C" DECOMP_NOINLINE MenuBar* DeleteMenuBar_1404BAB10(MenuBar* menu, unsigned flags)
{
    menu->methods = g_MenuBarMethods_14137EC10;
    menu->buttons.Clear();
    DestroyPanel_1404C3050(menu);
    if (flags & 1)
        Delete_14117FCF0(menu, sizeof(*menu));
    return menu;
}
