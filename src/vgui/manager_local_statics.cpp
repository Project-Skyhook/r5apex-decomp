// @decomp-flags /GA
// Function-local static manager accessors registering atexit teardown hooks
#include "tier0/platform.h"
#include <cstdlib>

extern "C" u8 g_Manager_1428657C0[];
extern "C" void DestroyManager_14121B820();

// @decomp va=0x1404cf280 symbol=GetManager_4CF280 status=cleaned name=GetManager_4CF280 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void* GetManager_4CF280()
{
    struct Registration
    {
        Registration()
        {
            std::atexit(DestroyManager_14121B820);
        }
    };
    static Registration registration;
    return g_Manager_1428657C0;
}

extern "C" u8 g_Manager_142865E20[];
extern "C" void DestroyManager_14121D500();

// @decomp va=0x1405c4de0 symbol=GetManager_5C4DE0 status=cleaned name=GetManager_5C4DE0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* GetManager_5C4DE0()
{
    struct Registration
    {
        Registration()
        {
            std::atexit(DestroyManager_14121D500);
        }
    };
    static Registration registration;
    return g_Manager_142865E20;
}

extern "C" u8 g_Manager_16A31DA58[];
extern "C" void DestroyManager_141273190();

// @decomp va=0x140c129b0 symbol=GetManager_C129B0 status=cleaned name=GetManager_C129B0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* GetManager_C129B0()
{
    struct Registration
    {
        Registration()
        {
            std::atexit(DestroyManager_141273190);
        }
    };
    static Registration registration;
    return g_Manager_16A31DA58;
}

extern "C" u8 g_Manager_16A28BDC0[];
extern "C" void DestroyManager_14121B930();
extern "C" void InitManager_1404D4350();

// @decomp va=0x1404d4800 symbol=KeyBindingMapManager_1404D4800 status=cleaned name=KeyBindingMapManager_1404D4800 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void* KeyBindingMapManager_1404D4800()
{
    struct Registration
    {
        Registration()
        {
            InitManager_1404D4350();
            std::atexit(DestroyManager_14121B930);
        }
    };
    static Registration registration;
    return g_Manager_16A28BDC0;
}

extern "C" u8 g_Manager_16A2EC8E0[];
extern "C" void DestroyManager_14125B830();
extern "C" void InitManager_140965B30();

// @decomp va=0x140967ba0 symbol=GetManager_967BA0 status=cleaned name=GetManager_967BA0 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void* GetManager_967BA0()
{
    struct Registration
    {
        Registration()
        {
            InitManager_140965B30();
            std::atexit(DestroyManager_14125B830);
        }
    };
    static Registration registration;
    return g_Manager_16A2EC8E0;
}

extern "C" u8 g_Manager_142865800[];
extern "C" void DestroyManager_14121B890();
extern "C" void InitMapStorage_1404795B0(void*);
extern "C" void InitMessageMaps_1404D49C0();

// @decomp va=0x1404d4770 symbol=MessageMapManager_1404D4770 status=cleaned name=MessageMapManager_1404D4770 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void* MessageMapManager_1404D4770()
{
    struct Registration
    {
        Registration()
        {
            InitMapStorage_1404795B0(g_Manager_142865800 + 0x38);
            InitMessageMaps_1404D49C0();
            std::atexit(DestroyManager_14121B890);
        }
    };
    static Registration registration;
    return g_Manager_142865800;
}
