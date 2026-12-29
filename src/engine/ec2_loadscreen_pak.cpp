// Source Engine engine: Mod_LoadLoadscreenPakForLevel implementation.
#include "tier0/platform.h"
#include <string.h>

namespace
{
extern "C" bool g_OverrideLoadscreen_14D475220;
extern "C" char g_LoadscreenOverride_14D475233[];
extern "C" char g_LoadedLoadscreen_1666ECF20[];
extern "C" int g_LoadscreenPak_141717BB8;
extern "C" byte g_PakAlloc_14171C180[];
extern "C" int FormatPath_1401DBD00(char*, const char*, ...);
extern "C" void ClearLevelLoadscreen_14023BDD0();
extern "C" void UnloadPak_1404418A0(int);
extern "C" int LoadPak_140441C60(const char*, void*, int, bool);
extern "C" void LoadscreenPakCallback_1401B3280();
extern "C" bool WaitForPak_140441520(int, void(*)());
}

// @decomp va=0x14023be30 symbol=LoadLoadscreenPakForLevel_14023BE30 status=cleaned name=Mod_LoadLoadscreenPakForLevel subsys=engine_core
extern "C" DECOMP_NOINLINE void LoadLoadscreenPakForLevel_14023BE30(const char* level)
{
    char path[260];
    const char* name = !g_OverrideLoadscreen_14D475220 ? level : g_LoadscreenOverride_14D475233;
    const char* format = !g_OverrideLoadscreen_14D475220 ? "%s_loadscreen.rpak" : "%s.rpak";
    FormatPath_1401DBD00(path, format, name);
    if (strcmp(g_LoadedLoadscreen_1666ECF20, path))
    {
        strcpy(g_LoadedLoadscreen_1666ECF20, path);
        ClearLevelLoadscreen_14023BDD0();
        if (g_LoadscreenPak_141717BB8 != -1)
            UnloadPak_1404418A0(g_LoadscreenPak_141717BB8);
        int pak = LoadPak_140441C60(path, g_PakAlloc_14171C180, 8, false);
        if (pak != -1 && !WaitForPak_140441520(pak, LoadscreenPakCallback_1401B3280))
            pak = -1;
        g_LoadscreenPak_141717BB8 = pak;
    }
}

