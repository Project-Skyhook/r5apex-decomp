// @decomp-flags /GA
#include "vscript/server_script_binding.h"

namespace
{
using ServerScriptBinding::ScriptClassDesc;
extern "C" bool g_Registered_16A32D498;
extern "C" bool g_Registered_16A32D408;
extern "C" ScriptClassDesc g_Class_14241EC20;
extern "C" ScriptClassDesc g_Class_14241ECA0;
extern "C" ScriptClassDesc g_Base_1423A29D0;
extern "C" ScriptClassDesc g_Next_1423A31D8;
extern "C" void RegisterDescriptor_1410987F0(u64, ScriptClassDesc*);

static FORCEINLINE void Register(ScriptClassDesc& desc, const char* name, const char* description)
{
    desc.m_pszDescription = description;
    desc.m_pszScriptName = name;
    desc.m_pszClassName = name;
    desc.m_pBaseClass = &g_Base_1423A29D0;
    desc.m_pNext = &g_Next_1423A31D8;

    u64 hash = 0;
    for (const char* p = name; *p; ++p)
    {
        hash += *p;
        hash += hash << 10;
        hash ^= hash >> 6;
    }
    RegisterDescriptor_1410987F0(hash, &desc);
}
}

// @decomp va=0x140d47170 size=8 symbol=GetCEnvExplosionDescriptor_140D47170 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE ScriptClassDesc* GetCEnvExplosionDescriptor_140D47170()
{
    return &g_Class_14241EC20;
}

// @decomp va=0x140d47180 size=131 symbol=RegisterCEnvExplosion_140D47180 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void RegisterCEnvExplosion_140D47180()
{
    if (g_Registered_16A32D498)
        return;
    g_Registered_16A32D498 = true;
    Register(g_Class_14241EC20, "CEnvExplosion", "Server only entity: Environment explosion. Deals radial linear falloff damage.");
}

// @decomp va=0x140d4d620 size=8 symbol=GetCBreakableDescriptor_140D4D620 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE ScriptClassDesc* GetCBreakableDescriptor_140D4D620()
{
    return &g_Class_14241ECA0;
}

// @decomp va=0x140d4d630 size=131 symbol=RegisterCBreakable_140D4D630 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void RegisterCBreakable_140D4D630()
{
    if (g_Registered_16A32D408)
        return;
    g_Registered_16A32D408 = true;
    Register(g_Class_14241ECA0, "CBreakable", "Breakable.");
}
