// @decomp-remove-flags /fp:fast
// @decomp-flags /fp:precise
#include "tier0/platform.h"

namespace
{
struct Base
{
    virtual void ReservedBase();
    char data[0x38];
};

struct IConVar
{
    virtual void Reserved();
    virtual void SetInt(int);
    virtual void SetFloat(float);
};

struct ConVar : Base, IConVar
{
    void* parent;
    const char* defaultValue;
    const char* currentValue;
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

    FORCEINLINE void UpdateDefault()
    {
        const char* text = variable->currentValue;
        variable->defaultValue = text ? text : "";
    }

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

// @decomp va=0x140368840 symbol=SetDvsTarget_140368840 status=cleaned name=SetDvsTarget subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void SetDvsTarget_140368840(unsigned fps)
{
    ConVarRef enabled("dvs_enable");
    ConVarRef maximum("dvs_gpuframetime_max");
    ConVarRef minimum("dvs_gpuframetime_min");

    if (fps == 0)
    {
        enabled.object->SetInt(0);
        enabled.UpdateDefault();
        return;
    }
    enabled.object->SetInt(1);
    unsigned time = unsigned((1.0 / fps) * 1000000.0);
    unsigned margin = (2 * time) / 100;
    maximum.object->SetInt(time - margin);
    minimum.object->SetInt(time - (3 * time) / 100 - margin);
    enabled.UpdateDefault();
    maximum.UpdateDefault();
    minimum.UpdateDefault();
}
