// Client trace: validates trace hull height bounds via ConVar check.
// @decomp-remove-flags /GT
// @decomp-flags /GA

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

// @decomp-remove-flag /fp:fast
// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <cmath>

struct Vector { float x, y, z; };
extern "C" const char* Format_140437B60(const char*, ...);
extern "C" void Append_140437D00(const char*, ...);
extern "C" void ScriptError_1408DDB70(const char*, ...);

// @decomp va=0x1408b43c0 symbol=ValidateTraceHull_1408B43C0 status=cleaned name=ValidateTraceHull subsys=client_entities
extern "C" DECOMP_NOINLINE bool ValidateTraceHull_1408B43C0(const Vector& mins, const Vector& maxs)
{
    static ConVarRef check("tracehull_height_error_check");
    int mode = check.variable->value;
    if (mins.x > maxs.x || mins.y > maxs.y || mins.z > maxs.z ||
        float(std::fabs(double((maxs.y - mins.y) - (maxs.x - mins.x)))) > 1e-5 ||
        (mode == 2 && maxs.x - mins.x > maxs.z - mins.z))
    {
        const char* message = Format_140437B60(
            "Hull mins(%.2f, %.2f, %.2f) maxs(%.2f, %.2f, %.2f) are invalid. Must be square in the X/Y, mins must be less than maxs",
            mins.x, mins.y, mins.z, maxs.x, maxs.y, maxs.z);
        if (mode == 2)
            Append_140437D00(", and height must be greater or equal to the width");
        ScriptError_1408DDB70(message);
        return false;
    }
    return true;
}
