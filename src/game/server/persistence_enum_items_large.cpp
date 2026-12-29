// Server persistence enum lookup and membership check helpers.
#include "tier0/platform.h"

namespace ServerEnumPersistence
{
struct ConVar
{
    u8 reserved[0x6c];
    int value;
};

struct Globals
{
    u8 reserved[0x3c];
    int mode;
};

struct ScriptContext
{
    u8 reserved[0x34];
    int depth;
};

struct Persistence
{
    struct Methods
    {
        void* reserved[177];
        bool (*IsLoaded)(Persistence*);
        bool (*LookupEnum)(Persistence*, const char*, int*);
        bool (*LookupIndex)(Persistence*, const char*, const char*, int*);
        bool (*LookupName)(Persistence*, const char*, int, const char**);
        void* reserved5a8;
        bool (*Contains)(Persistence*, const char*, const char*, bool*);
    }* methods;
};

extern ConVar* g_disallowPersistence; // 0x142320238
extern Globals* g_globals; // 0x14d4ec368
extern Persistence* g_persistence; // 0x14d4ec388
extern "C" ScriptContext* GetScriptContext_140C44B60();
extern "C" void ScriptError_1408DDB70(const char*, ...);
}

using namespace ServerEnumPersistence;

// @decomp va=0x140c67820 symbol=PersistentEnumLookupIndex_140C67820 status=cleaned name=PersistentEnumLookupIndex subsys=server_and_world
extern "C" DECOMP_NOINLINE int PersistentEnumLookupIndex_140C67820(const char* name, const char* item)
{
    if (g_disallowPersistence->value && g_globals->mode == 3 && GetScriptContext_140C44B60()->depth > 0)
    {
        ScriptError_1408DDB70("ScriptDisallowedToUsePersistenceOnSP is set ( call not allowed ).\n");
        return 0;
    }
    if (!g_persistence->methods->IsLoaded(g_persistence))
    {
        ScriptError_1408DDB70("Persistence datadef is not loaded.\n");
        return -1;
    }
    int result;
    if (!g_persistence->methods->LookupIndex(g_persistence, name, item, &result))
    {
        ScriptError_1408DDB70("Invalid enum or item name.\n");
        return -1;
    }
    return result;
}

// @decomp va=0x140c678f0 symbol=PersistentEnumLookupName_140C678F0 status=cleaned name=PersistentEnumLookupName subsys=server_and_world
extern "C" DECOMP_NOINLINE const char* PersistentEnumLookupName_140C678F0(const char* name, int item)
{
    if (g_disallowPersistence->value && g_globals->mode == 3 && GetScriptContext_140C44B60()->depth > 0)
    {
        ScriptError_1408DDB70("ScriptDisallowedToUsePersistenceOnSP is set ( call not allowed ).\n");
        return 0;
    }
    if (!g_persistence->methods->IsLoaded(g_persistence))
    {
        ScriptError_1408DDB70("Persistence datadef is not loaded.\n");
        return "";
    }
    const char* result;
    if (!g_persistence->methods->LookupName(g_persistence, name, item, &result))
    {
        ScriptError_1408DDB70("Invalid enum or item index.\n");
        return "";
    }
    return result;
}

// @decomp va=0x140c679c0 symbol=PersistentEnumContains_140C679C0 status=cleaned name=PersistentEnumContains subsys=server_and_world
extern "C" DECOMP_NOINLINE bool PersistentEnumContains_140C679C0(const char* name, const char* item)
{
    if (g_disallowPersistence->value && g_globals->mode == 3 && GetScriptContext_140C44B60()->depth > 0)
    {
        ScriptError_1408DDB70("ScriptDisallowedToUsePersistenceOnSP is set ( call not allowed ).\n");
        return 0;
    }
    if (!g_persistence->methods->IsLoaded(g_persistence))
    {
        ScriptError_1408DDB70("Persistence datadef is not loaded.\n");
        return true;
    }
    bool result;
    if (!g_persistence->methods->Contains(g_persistence, name, item, &result))
    {
        ScriptError_1408DDB70("Unknown persistent enum \"%s\".\n", name);
        return true;
    }
    return result;
}
