// Server entity factory registration with local static instances.
// @decomp-flags /GA
#include "tier0/platform.h"

namespace {
struct EntityDictionary {
    virtual void InstallFactory(void* factory, const char* name, const char* className) = 0;
};
}
extern "C" EntityDictionary* EntityDictionary_140E36520();

namespace
{
struct RegisterFactory
{
    RegisterFactory(void* factory, const char* name, const char* className)
    {
        EntityDictionary_140E36520()->InstallFactory(factory, name, className);
    }
};
}

extern "C" u8 g_Factory_142871EC8;

// @decomp va=0x140bd89a0 symbol=CPlayerDecoy_RegisterFactory_BD89A0 status=cleaned name=CPlayerDecoy_RegisterFactory subsys=particles
extern "C" DECOMP_NOINLINE void CPlayerDecoy_RegisterFactory_BD89A0()
{
    static RegisterFactory registration(&g_Factory_142871EC8, "player_decoy", "CPlayerDecoy");
}

extern "C" u8 g_Factory_142873A30;

// @decomp va=0x140d458c0 symbol=CCascadeLight_RegisterFactory_D458C0 status=cleaned name=CCascadeLight_RegisterFactory subsys=server_and_world
extern "C" DECOMP_NOINLINE void CCascadeLight_RegisterFactory_D458C0()
{
    static RegisterFactory registration(&g_Factory_142873A30, "env_cascade_light", "CCascadeLight");
}

extern "C" u8 g_Factory_142873608;

// @decomp va=0x140d6f920 symbol=CNPC_Dropship_RegisterFactory_D6F920 status=cleaned name=CNPC_Dropship_RegisterFactory subsys=server_and_world
extern "C" DECOMP_NOINLINE void CNPC_Dropship_RegisterFactory_D6F920()
{
    static RegisterFactory registration(&g_Factory_142873608, "npc_dropship", "CNPC_Dropship");
}

extern "C" u8 g_Factory_142874088;

// @decomp va=0x140db6150 symbol=CPlayer_RegisterFactory_DB6150 status=cleaned name=CPlayer_RegisterFactory subsys=server_and_world
extern "C" DECOMP_NOINLINE void CPlayer_RegisterFactory_DB6150()
{
    static RegisterFactory registration(&g_Factory_142874088, "player", "CPlayer");
}
