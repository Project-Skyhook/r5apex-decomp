// @decomp-flags /GA
// @decomp-remove-flags /GT
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"

// --- Merged from particle_ops_ga.cpp ---
namespace ag_u0 {
// ConVarRef check for sv_single_core_dedi.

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
    char data[0x20];
    f32 number;
    s32 value;
};

struct CvarSystem
{
    using Find = ConVar* (*)(CvarSystem*, const char*);
    Find* methods;
};

extern "C" CvarSystem* g_Cvars_14D40B348;
extern "C" ConVar g_EmptyCvar_141F0A360;
extern "C" bool g_WarnMissing_1427D7D3F;
extern "C" ConVar* g_pOtherCVar_142373E98;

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

// @decomp va=0x140b3d3e0 symbol=IsSingleCoreDedi_140B3D3E0 status=cleaned name=IsSingleCoreDedi subsys=particles
extern "C" DECOMP_NOINLINE bool IsSingleCoreDedi_140B3D3E0()
{
    static ConVarRef sv_single_core_dedi("sv_single_core_dedi");
    return sv_single_core_dedi.variable->value == 0 && g_pOtherCVar_142373E98->value != 0;
}
} // namespace ag_u0
