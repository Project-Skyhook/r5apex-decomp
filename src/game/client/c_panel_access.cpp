#include "tier0/platform.h"

namespace
{
struct Setting { u8 reserved[0x6c]; int value; };
extern "C" void* g_UI_167F508D8;
extern "C" void* g_Mode_14D413E30;
extern "C" void* g_Panel_14D40B350;
extern "C" void* g_Client_14D415040;
extern "C" Setting* g_Override_1422C1858;
}

// @decomp va=0x1406fd100 symbol=CanAccessClientPanel_1406FD100 status=cleaned name=CanAccessClientPanel subsys=client_entities
extern "C" DECOMP_NOINLINE bool CanAccessClientPanel_1406FD100(u8* self)
{
    using Query = bool (*)(void*);
    using Check = int (*)(void*);
    using Visible = bool (*)(void*, void*);
    void* ui = g_UI_167F508D8;
    if (!(*reinterpret_cast<Query**>(ui))[0x108 / 8](ui))
        return false;
    void* mode = g_Mode_14D413E30;
    if (!(*reinterpret_cast<Check**>(mode))[0xa0 / 8](mode))
        return false;
    void* panel = g_Panel_14D40B350;
    if (!(*reinterpret_cast<Visible**>(panel))[0x78 / 8](panel, *reinterpret_cast<void**>(self + 0xe48)))
        return false;
    void* client = g_Client_14D415040;
    if (!(*reinterpret_cast<Query**>(client))[0x998 / 8](client) && g_Override_1422C1858->value)
        return false;
    return true;
}
