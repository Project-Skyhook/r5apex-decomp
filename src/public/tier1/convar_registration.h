#pragma once

#include "tier0/platform.h"

namespace ConsoleRegistration
{
struct CvarSystem
{
    struct Methods
    {
        void* reserved[9];
        void (*RegisterCommand)(CvarSystem*, void*);
        void* unregisterCommand;
        void (*UnregisterCommands)(CvarSystem*, int);
        const char* (*GetCommandLineValue)(CvarSystem*, const char*);
    }* methods;
};

extern "C" CvarSystem* g_Cvar_14D40B348;

extern "C" bool g_Registered_14D40BB0A;
extern "C" int g_DllId_14171C19C;

static FORCEINLINE void UnregisterCommands()
{
    if (g_Cvar_14D40B348 && g_Registered_14D40BB0A)
    {
        g_Cvar_14D40B348->methods->UnregisterCommands(g_Cvar_14D40B348, g_DllId_14171C19C);
        g_DllId_14171C19C = -1;
        g_Registered_14D40BB0A = false;
    }
}
}
