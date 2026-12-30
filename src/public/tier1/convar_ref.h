#pragma once

#include "tier0/platform.h"
#include <stddef.h>

namespace ConsoleVariable
{
struct CommandBase { byte pad[0x40]; };

struct IConVar
{
    struct Methods
    {
        void* reserved;
        void (*SetInt)(IConVar*, int);
        void* reserved10;
        void (*SetString)(IConVar*, const char*);
    }* methods;
};

struct ConVar : CommandBase, IConVar
{
    ConVar* parent;
    const char* initial;
    const char* text;
    byte pad60[8];
    float number;
    int value;
};

static_assert(offsetof(ConVar, parent) == 0x48, "ConVar parent");
static_assert(offsetof(ConVar, value) == 0x6C, "ConVar integer value");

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

    explicit ConVarRef(const char* name) { Init(name); }

    FORCEINLINE void Init(const char* name)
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

} // namespace ConsoleVariable
