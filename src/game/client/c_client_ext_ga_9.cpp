// @decomp-flags /GA
// @decomp-remove-flag /GT
#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities (4 functions): ClientSettings_SetVolume, and 3 more.
// ---------------------------------------------------------------------------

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
    char data[0x20];
    float number;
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

// @decomp va=0x1407724f0 symbol=ClientSettings_SetVolume_1407724F0 status=cleaned name=ClientSettings_SetVolume subsys=client_entities
extern "C" DECOMP_NOINLINE void ClientSettings_SetVolume_1407724F0(float volume)
{
    ConVarRef var("sound_volume");
    var.object->SetFloat(volume);
}

// @decomp va=0x140772580 symbol=ClientSettings_SetJoyInvertY_140772580 status=cleaned name=ClientSettings_SetJoyInvertY subsys=client_entities
extern "C" DECOMP_NOINLINE void ClientSettings_SetJoyInvertY_140772580(bool invert)
{
    ConVarRef var("joy_inverty");
    var.object->SetInt(invert);
}
// @decomp va=0x140772b60 symbol=ClientSettings_UsesSoftenedLocale_140772B60 status=cleaned name=ClientSettings_UsesSoftenedLocale subsys=client_entities
extern "C" DECOMP_NOINLINE bool ClientSettings_UsesSoftenedLocale_140772B60()
{
    static ConVarRef setting("cl_is_softened_locale");
    return setting.variable->value != 0;
}
#pragma float_control(precise, on, push)
// @decomp va=0x1407714b0 symbol=ClientSettings_IsOverviewEnabled_1407714B0 status=cleaned name=ClientSettings_IsOverviewEnabled subsys=client_entities
extern "C" DECOMP_NOINLINE bool ClientSettings_IsOverviewEnabled_1407714B0()
{
    ConVarRef level("cl_leveloverview");
    ConVarRef cloudMask("cl_cloudmaskoverview");
    return level.variable->value != 0 || cloudMask.variable->number != 0.0f;
}

#pragma float_control(pop)
