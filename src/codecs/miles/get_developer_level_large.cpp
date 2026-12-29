// @decomp-remove-flags /GT
// @decomp-flags /GA
// Source Engine vscript (codecs/miles): Miles_GetDeveloperLevel implementation.

namespace
{
struct Base
{
    char data[0x40];
};

struct IConVar
{
    void* methods;
};

struct ConVar : Base, IConVar
{
    char data[0x24];
    int value;
};

struct CvarSystem
{
    using Find = ConVar* (*)(CvarSystem*, const char*);
    Find* methods;
};

extern "C" CvarSystem* g_Cvars_14D40B348;
extern "C" ConVar g_EmptyCvar_141F0A360;
extern "C" bool g_WarnMissing_1427D7D3F;

struct ConVarRef
{
    IConVar* object;
    ConVar* variable;

    explicit ConVarRef(const char* name)
    {
        ConVar* found = g_Cvars_14D40B348
            ? g_Cvars_14D40B348->methods[16](g_Cvars_14D40B348, name)
            : &g_EmptyCvar_141F0A360;
        object = found;
        if (!object)
            object = static_cast<IConVar*>(&g_EmptyCvar_141F0A360);
        variable = static_cast<ConVar*>(object);
        if (object == static_cast<IConVar*>(&g_EmptyCvar_141F0A360) && (g_Cvars_14D40B348 || g_WarnMissing_1427D7D3F))
            g_WarnMissing_1427D7D3F = false;
    }
};
}

#include "vscript/script_numeric.h"

using namespace ScriptNumeric;
extern "C" int Miles_DeveloperLevel_141053A40();

// @decomp va=0x141053b20 symbol=Miles_GetDeveloperLevel_141053B20 status=cleaned name=Miles_GetDeveloperLevel subsys=audio_and_miles
extern "C" __declspec(noinline) int Miles_GetDeveloperLevel_141053B20(VM* vm)
{
    static ConVarRef developer("developer");
    Value result;
    result.tag = 0x05000002;
    result.object = nullptr;
    result.integer = Miles_DeveloperLevel_141053A40();
    PushValue(vm, result);
    return 1;
}
