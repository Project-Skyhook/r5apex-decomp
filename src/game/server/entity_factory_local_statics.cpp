// @decomp-flags /GA /std:c++20 /d2ssa-sdsu-trees-
#include "tier0/platform.h"
#include <intrin.h>

extern "C" __declspec(thread) int _Init_thread_epoch;
extern "C" void _Init_thread_header(int*);
extern "C" void _Init_thread_footer(int*);

namespace {
struct EntityDictionary {
    virtual void InstallFactory(void* factory, const char* name, const char* className) = 0;
};
}
extern "C" EntityDictionary* EntityDictionary_140E36520();

extern "C" u8 g_Factory_142871EC8;

// @decomp va=0x140bd89a0 symbol=CPlayerDecoy_RegisterFactory_BD89A0 status=matched name=sub_140bd89a0 subsys=particles
extern "C" DECOMP_NOINLINE void CPlayerDecoy_RegisterFactory_BD89A0()
{
    static int guard;
    u32 epoch;
    _addcarry_u32(0, static_cast<volatile int&>(_Init_thread_epoch), 0, &epoch);
    if (guard > static_cast<int>(epoch)) [[unlikely]]
    {
        _Init_thread_header(&guard);
        if (guard == -1)
        {
            EntityDictionary_140E36520()->InstallFactory(&g_Factory_142871EC8, "player_decoy", "CPlayerDecoy");
            _Init_thread_footer(&guard);
        }
    }
}

extern "C" u8 g_Factory_142873A30;

// @decomp va=0x140d458c0 symbol=CCascadeLight_RegisterFactory_D458C0 status=matched name=sub_140d458c0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CCascadeLight_RegisterFactory_D458C0()
{
    static int guard;
    u32 epoch;
    _addcarry_u32(0, static_cast<volatile int&>(_Init_thread_epoch), 0, &epoch);
    if (guard > static_cast<int>(epoch)) [[unlikely]]
    {
        _Init_thread_header(&guard);
        if (guard == -1)
        {
            EntityDictionary_140E36520()->InstallFactory(&g_Factory_142873A30, "env_cascade_light", "CCascadeLight");
            _Init_thread_footer(&guard);
        }
    }
}

extern "C" u8 g_Factory_142873608;

// @decomp va=0x140d6f920 symbol=CNPC_Dropship_RegisterFactory_D6F920 status=matched name=sub_140d6f920 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CNPC_Dropship_RegisterFactory_D6F920()
{
    static int guard;
    u32 epoch;
    _addcarry_u32(0, static_cast<volatile int&>(_Init_thread_epoch), 0, &epoch);
    if (guard > static_cast<int>(epoch)) [[unlikely]]
    {
        _Init_thread_header(&guard);
        if (guard == -1)
        {
            EntityDictionary_140E36520()->InstallFactory(&g_Factory_142873608, "npc_dropship", "CNPC_Dropship");
            _Init_thread_footer(&guard);
        }
    }
}

extern "C" u8 g_Factory_142874088;

// @decomp va=0x140db6150 symbol=CPlayer_RegisterFactory_DB6150 status=matched name=sub_140db6150 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CPlayer_RegisterFactory_DB6150()
{
    static int guard;
    u32 epoch;
    _addcarry_u32(0, static_cast<volatile int&>(_Init_thread_epoch), 0, &epoch);
    if (guard > static_cast<int>(epoch)) [[unlikely]]
    {
        _Init_thread_header(&guard);
        if (guard == -1)
        {
            EntityDictionary_140E36520()->InstallFactory(&g_Factory_142874088, "player", "CPlayer");
            _Init_thread_footer(&guard);
        }
    }
}
