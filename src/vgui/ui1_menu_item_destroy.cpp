// Source Engine vgui: vgui::MenuItem::DeleteMenuItem implementation.
#include "tier0/platform.h"

namespace
{
struct Panel
{
    struct Methods
    {
        void* slots[37];
        void (*Release)(Panel*, unsigned);
    }* methods;
};
struct Image
{
    struct Methods
    {
        void* slots[6];
        void (*Release)(Image*, unsigned);
    }* methods;
};
struct MenuItem
{
    const void* methods;
    byte reserved1[0x468];
    Panel* subMenu;
    byte reserved2[8];
    Image* icon;
    Image* checkMark;
    byte reserved3[8];
    Image* extraImage;
    void* message;
};
struct KeySystem
{
    struct Methods
    {
        void* slots[2];
        void (*Free)(KeySystem*, void*);
    }* methods;
};
extern "C" char g_MenuItemMethods_14137FF08[];
extern "C" KeySystem g_KeySystem_141F105C0;
extern "C" void DestroyMessage_140473210(void*);
extern "C" void DestroyButton_1404979A0(MenuItem*);
extern "C" void Delete_14117FCF0(void*, size_t);
}

// @decomp va=0x1404bc910 symbol=DeleteMenuItem_1404BC910 status=cleaned name=vgui::MenuItem::DeleteMenuItem subsys=vgui_and_input
extern "C" DECOMP_NOINLINE MenuItem* DeleteMenuItem_1404BC910(MenuItem* item, unsigned flags)
{
    item->methods = g_MenuItemMethods_14137FF08;
    if (item->subMenu)
        item->subMenu->methods->Release(item->subMenu, 1);
    if (item->icon)
        item->icon->methods->Release(item->icon, 1);
    if (item->checkMark)
        item->checkMark->methods->Release(item->checkMark, 1);
    if (auto message = item->message)
    {
        DestroyMessage_140473210(message);
        g_KeySystem_141F105C0.methods->Free(&g_KeySystem_141F105C0, message);
    }
    if (item->extraImage)
        item->extraImage->methods->Release(item->extraImage, 1);
    DestroyButton_1404979A0(item);
    if (flags & 1)
        Delete_14117FCF0(item, sizeof(*item));
    return item;
}
