#pragma once

#include "tier0/platform.h"

namespace EngineOptions
{
struct CommandLine
{
    struct Methods
    {
        void* pad00[4];
        void* (*Check)(CommandLine*, const char*, void*);
        void* pad28[4];
        const char* (*Value)(CommandLine*, const char*, const char*);
        void* pad50[1];
        int (*Find)(CommandLine*, const char*);
    }* methods;
};
extern "C" CommandLine g_CommandLine_141F07600;
extern "C" bool g_Ready_167208B0D;

// Callers query options after command line initialization.
static FORCEINLINE CommandLine* Get()
{
    return !g_Ready_167208B0D ? nullptr : &g_CommandLine_141F07600;
}
}
