// @decomp-flags /GA /std:c++20 /d2ssa-sdsu-trees-
#include "tier0/platform.h"
#include <intrin.h>

extern "C" __declspec(thread) int _Init_thread_epoch;
extern "C" void _Init_thread_header(int*);
extern "C" void _Init_thread_footer(int*);

#include <cstdlib>

extern "C" u8 g_Manager_1428657C0[];
extern "C" void DestroyManager_14121B820();

// @decomp va=0x1404cf280 symbol=GetManager_4CF280 status=matched name=sub_1404cf280 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void* GetManager_4CF280()
{
    static int guard;
    u32 epoch;
    _addcarry_u32(0, static_cast<volatile int&>(_Init_thread_epoch), 0, &epoch);
    if (guard > static_cast<int>(epoch)) [[unlikely]]
    {
        _Init_thread_header(&guard);
        if (guard == -1)
        {
            std::atexit(DestroyManager_14121B820);
            _Init_thread_footer(&guard);
        }
    }
    return g_Manager_1428657C0;
}

extern "C" u8 g_Manager_142865E20[];
extern "C" void DestroyManager_14121D500();

// @decomp va=0x1405c4de0 symbol=GetManager_5C4DE0 status=matched name=sub_1405c4de0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* GetManager_5C4DE0()
{
    static int guard;
    u32 epoch;
    _addcarry_u32(0, static_cast<volatile int&>(_Init_thread_epoch), 0, &epoch);
    if (guard > static_cast<int>(epoch)) [[unlikely]]
    {
        _Init_thread_header(&guard);
        if (guard == -1)
        {
            std::atexit(DestroyManager_14121D500);
            _Init_thread_footer(&guard);
        }
    }
    return g_Manager_142865E20;
}

extern "C" u8 g_Manager_16A31DA58[];
extern "C" void DestroyManager_141273190();

// @decomp va=0x140c129b0 symbol=GetManager_C129B0 status=matched name=sub_140c129b0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* GetManager_C129B0()
{
    static int guard;
    u32 epoch;
    _addcarry_u32(0, static_cast<volatile int&>(_Init_thread_epoch), 0, &epoch);
    if (guard > static_cast<int>(epoch)) [[unlikely]]
    {
        _Init_thread_header(&guard);
        if (guard == -1)
        {
            std::atexit(DestroyManager_141273190);
            _Init_thread_footer(&guard);
        }
    }
    return g_Manager_16A31DA58;
}

extern "C" u8 g_Manager_16A28BDC0[];
extern "C" void DestroyManager_14121B930();
extern "C" void InitManager_1404D4350();

// @decomp va=0x1404d4800 symbol=KeyBindingMapManager_1404D4800 status=matched name=sub_1404d4800 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void* KeyBindingMapManager_1404D4800()
{
    static int guard;
    u32 epoch;
    _addcarry_u32(0, static_cast<volatile int&>(_Init_thread_epoch), 0, &epoch);
    if (guard > static_cast<int>(epoch)) [[unlikely]]
    {
        _Init_thread_header(&guard);
        if (guard == -1)
        {
            InitManager_1404D4350();
            std::atexit(DestroyManager_14121B930);
            _Init_thread_footer(&guard);
        }
    }
    return g_Manager_16A28BDC0;
}

extern "C" u8 g_Manager_16A2EC8E0[];
extern "C" void DestroyManager_14125B830();
extern "C" void InitManager_140965B30();

// @decomp va=0x140967ba0 symbol=GetManager_967BA0 status=matched name=sub_140967ba0 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void* GetManager_967BA0()
{
    static int guard;
    u32 epoch;
    _addcarry_u32(0, static_cast<volatile int&>(_Init_thread_epoch), 0, &epoch);
    if (guard > static_cast<int>(epoch)) [[unlikely]]
    {
        _Init_thread_header(&guard);
        if (guard == -1)
        {
            InitManager_140965B30();
            std::atexit(DestroyManager_14125B830);
            _Init_thread_footer(&guard);
        }
    }
    return g_Manager_16A2EC8E0;
}

extern "C" u8 g_Manager_142865800[];
extern "C" void DestroyManager_14121B890();
extern "C" void InitMapStorage_1404795B0(void*);
extern "C" void InitMessageMaps_1404D49C0();

// @decomp va=0x1404d4770 symbol=MessageMapManager_1404D4770 status=matched name=sub_1404d4770 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void* MessageMapManager_1404D4770()
{
    static int guard;
    u32 epoch;
    _addcarry_u32(0, static_cast<volatile int&>(_Init_thread_epoch), 0, &epoch);
    if (guard > static_cast<int>(epoch)) [[unlikely]]
    {
        _Init_thread_header(&guard);
        if (guard == -1)
        {
            InitMapStorage_1404795B0(g_Manager_142865800 + 0x38);
            InitMessageMaps_1404D49C0();
            std::atexit(DestroyManager_14121B890);
            _Init_thread_footer(&guard);
        }
    }
    return g_Manager_142865800;
}
