// Server script bindings setting and resetting ConVar values with validation.
#include "tier0/platform.h"

namespace ServerScriptCvar
{
struct IConVar
{
    virtual void Slot0();
    virtual void SetInt(int);
    virtual void SetFloat(float);
    virtual void SetString(const char*);
    virtual void Slot4();
    virtual void Slot5();
    virtual bool IsFlagSet(int);

    void* parent;
    const char* defaultValue;
};

struct ConVar
{
    u8 reserved[0x40];
    IConVar value;
};

struct Cvar
{
    struct Methods
    {
        void* reserved[16];
        ConVar* (*FindVar)(Cvar*, const char*);
    }* methods;
};

struct Engine
{
    struct Methods
    {
        void* reserved[23];
        void (*Command)(Engine*, const char*);
    }* methods;
};

struct Globals
{
    u8 reserved[0x3c];
    int mode;
};

extern Cvar* g_cvar; // 0x14d40b348
extern ConVar g_empty; // 0x141f0a360
extern Globals* g_globals; // 0x14d4ec368
extern Engine* g_engine; // 0x14d4ec388
extern bool g_warn; // 0x1427d7d3f
extern "C" void ScriptError_1408DDB70(const char*, ...);

static FORCEINLINE IConVar* Find(const char* name)
{
    ConVar* var = g_cvar ? g_cvar->methods->FindVar(g_cvar, name) : &g_empty;
    IConVar* result = var ? &var->value : nullptr;
    if (!result || result == &g_empty.value)
    {
        if (g_cvar || g_warn)
            g_warn = false;
        ScriptError_1408DDB70("ConVar %s is not valid", name);
        return nullptr;
    }
    return result;
}

static FORCEINLINE void SaveProfile(IConVar* var)
{
    if (var->IsFlagSet(0x1000000))
    {
        if (static_cast<unsigned>(g_globals->mode) - 1 <= 1)
            ScriptError_1408DDB70("MP script shouldn't be setting player profile convars on the server. This is likely invalid.");
        else
            g_engine->methods->Command(g_engine, "savePlayerConfig\n");
    }
}
}

using namespace ServerScriptCvar;

// @decomp va=0x140c67b40 symbol=ScriptConVarSetString_140C67B40 status=cleaned name=ScriptConVarSetString subsys=server_and_world
extern "C" DECOMP_NOINLINE void ScriptConVarSetString_140C67B40(const char* name, const char* value)
{
    if (IConVar* var = Find(name))
    {
        var->SetString(value);
        SaveProfile(var);
    }
}

// @decomp va=0x140c67c40 symbol=ScriptConVarSetInt_140C67C40 status=cleaned name=ScriptConVarSetInt subsys=server_and_world
extern "C" DECOMP_NOINLINE void ScriptConVarSetInt_140C67C40(const char* name, int value)
{
    if (IConVar* var = Find(name))
    {
        var->SetInt(value);
        SaveProfile(var);
    }
}

// @decomp va=0x140c67d40 symbol=ScriptConVarSetFloat_140C67D40 status=cleaned name=ScriptConVarSetFloat subsys=server_and_world
extern "C" DECOMP_NOINLINE void ScriptConVarSetFloat_140C67D40(const char* name, float value)
{
    if (IConVar* var = Find(name))
    {
        var->SetFloat(value);
        SaveProfile(var);
    }
}

// @decomp va=0x140c67e40 symbol=ScriptConVarSetBool_140C67E40 status=cleaned name=ScriptConVarSetBool subsys=server_and_world
extern "C" DECOMP_NOINLINE void ScriptConVarSetBool_140C67E40(const char* name, bool value)
{
    if (IConVar* var = Find(name))
    {
        var->SetInt(value);
        SaveProfile(var);
    }
}

// @decomp va=0x140c67f40 symbol=ScriptConVarReset_140C67F40 status=cleaned name=ScriptConVarReset subsys=server_and_world
extern "C" DECOMP_NOINLINE void ScriptConVarReset_140C67F40(const char* name)
{
    if (IConVar* var = Find(name))
    {
        var->SetString(var->defaultValue);
        SaveProfile(var);
    }
}
