// Server persistent enum and item lookup helpers.
#include "tier0/platform.h"

namespace ServerPersistence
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
        void* reserved598[2];
        bool (*LookupItem)(Persistence*, const char*, int*);
    }* methods;
};

extern ConVar* g_disallowPersistence; // 0x142320238
extern Globals* g_globals; // 0x14d4ec368
extern Persistence* g_persistence; // 0x14d4ec388
extern "C" ScriptContext* GetScriptContext_140C44B60();
extern "C" void ScriptError_1408DDB70(const char*, ...);
}

using namespace ServerPersistence;

// @decomp va=0x140c67770 symbol=LookupPersistentEnum_140C67770 status=cleaned name=LookupPersistentEnum subsys=server_and_world
extern "C" DECOMP_NOINLINE int LookupPersistentEnum_140C67770(const char* name)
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
    if (!g_persistence->methods->LookupEnum(g_persistence, name, &result))
    {
        ScriptError_1408DDB70("Unknown persistent enum \"%s\".\n", name);
        return -1;
    }
    return result;
}

// @decomp va=0x140c67a90 symbol=LookupPersistentItem_140C67A90 status=cleaned name=LookupPersistentItem subsys=server_and_world
extern "C" DECOMP_NOINLINE int LookupPersistentItem_140C67A90(const char* name)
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
    if (!g_persistence->methods->LookupItem(g_persistence, name, &result))
    {
        ScriptError_1408DDB70("Invalid item path: \"%s\".\n", name);
        return -1;
    }
    return result;
}
