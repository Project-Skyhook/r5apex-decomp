// @decomp-remove-flags /GT
// @decomp-flags /GA

// ---------------------------------------------------------------------------
// Source Engine client entities: ParticleCpuLevel.
// ---------------------------------------------------------------------------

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

// @decomp va=0x140772a20 symbol=ParticleCpuLevel_140772A20 status=cleaned name=ParticleCpuLevel subsys=client_entities
extern "C" __declspec(noinline) int ParticleCpuLevel_140772A20()
{
    static ConVarRef cpuLevel("particle_cpu_level");
    return cpuLevel.variable->value;
}
