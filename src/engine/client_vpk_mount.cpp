#include "tier0/platform.h"
#include <string.h>

namespace
{
struct ConVarObj
{
    u8 pad00[0x38];
    u32 flags;           // +0x38
    u8 pad3c[0x1c];
    const char* str;     // +0x58
    u8 pad60[0x0c];
    s32 intVal;          // +0x6c
};
extern "C" {
    extern ConVarObj* g_pMapCvar_23bf80;    // 0x141740c58
    extern s32 g_MapCount_23bf80;           // 0x141716e54
    extern u8 g_SkipNotify_23bf80;          // 0x14b37d96b
    ptrdiff_t Format_14047CBE0(char* dst, ptrdiff_t maxLen, const char* fmt, ...);              // 0x14047cbe0
    void sub_140341700(const char* path, const char* name, s32 zero);          // 0x140341700
    void sub_140759710();                                                      // 0x140759710
    void sub_14022a4a0(const char* name);                                      // 0x14022a4a0
    void sub_1403420b0(bool flag);                                             // 0x1403420b0
}
}

// @decomp va=0x14023bf80 symbol=Engine_MountClientVpk status=cleaned name=sub_14023bf80 subsys=engine_core
extern "C" DECOMP_NOINLINE void Engine_MountClientVpk(const char* mapName)
{
    {
        char vpkPath[0x104];
        Format_14047CBE0(vpkPath, 0x104, "vpk/client_%s.bsp", mapName);
        sub_140341700(vpkPath, mapName, 0);
    }
    ++g_MapCount_23bf80;
    if (g_pMapCvar_23bf80->intVal != 0)
        sub_140759710();
    {
        char cleanName[0x400];
        strcpy(cleanName, mapName);
        char* ext = strstr(cleanName, ".bsp");
        if (ext)
            *ext = '\0';
        if (!g_SkipNotify_23bf80)
            sub_14022a4a0(cleanName);
    }
    sub_1403420b0(true);
}
