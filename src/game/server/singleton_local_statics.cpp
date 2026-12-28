// @decomp-flags /GA /std:c++20 /d2ssa-sdsu-trees-
#include "tier0/platform.h"
#include <intrin.h>

extern "C" __declspec(thread) int _Init_thread_epoch;
extern "C" void _Init_thread_header(int*);
extern "C" void _Init_thread_footer(int*);

struct ServerSingleton { const void* const* methods; };

extern "C" const void* const g_Methods_14150FAE8[];

// @decomp va=0x140d10520 symbol=Server_GetSingleton_D10520 status=matched name=sub_140d10520 subsys=server_and_world
extern "C" DECOMP_NOINLINE ServerSingleton* Server_GetSingleton_D10520()
{
    static int guard;
    static ServerSingleton instance;
    u32 epoch;
    _addcarry_u32(0, static_cast<volatile int&>(_Init_thread_epoch), 0, &epoch);
    if (guard > static_cast<int>(epoch)) [[unlikely]]
    {
        _Init_thread_header(&guard);
        if (guard == -1)
        {
            instance.methods = g_Methods_14150FAE8;
            _Init_thread_footer(&guard);
        }
    }
    return &instance;
}

extern "C" const void* const g_Methods_14150E2E0[];

// @decomp va=0x140d11770 symbol=Server_GetSingleton_D11770 status=matched name=sub_140d11770 subsys=server_and_world
extern "C" DECOMP_NOINLINE ServerSingleton* Server_GetSingleton_D11770()
{
    static int guard;
    static ServerSingleton instance;
    u32 epoch;
    _addcarry_u32(0, static_cast<volatile int&>(_Init_thread_epoch), 0, &epoch);
    if (guard > static_cast<int>(epoch)) [[unlikely]]
    {
        _Init_thread_header(&guard);
        if (guard == -1)
        {
            instance.methods = g_Methods_14150E2E0;
            _Init_thread_footer(&guard);
        }
    }
    return &instance;
}

extern "C" const void* const g_Methods_14153EE40[];

// @decomp va=0x140e5bee0 symbol=Server_GetSingleton_E5BEE0 status=matched name=sub_140e5bee0 subsys=server_and_world
extern "C" DECOMP_NOINLINE ServerSingleton* Server_GetSingleton_E5BEE0()
{
    static int guard;
    static ServerSingleton instance;
    u32 epoch;
    _addcarry_u32(0, static_cast<volatile int&>(_Init_thread_epoch), 0, &epoch);
    if (guard > static_cast<int>(epoch)) [[unlikely]]
    {
        _Init_thread_header(&guard);
        if (guard == -1)
        {
            instance.methods = g_Methods_14153EE40;
            _Init_thread_footer(&guard);
        }
    }
    return &instance;
}
