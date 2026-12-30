#include "tier0/platform.h"

namespace
{
struct CommandLine
{
    struct Methods
    {
        void* pad00[4];
        void* (*Check)(CommandLine*, const char*, void*);
    }* methods;
};
extern "C" bool g_Checked_1696A9B98;
extern "C" bool g_Enabled_1696A9BEC;
extern "C" CommandLine g_CommandLine_141F07600;
extern "C" bool g_Ready_167208B0D;
extern "C" int g_Default_1634F16A9;
}

// @decomp va=0x1401feef0 symbol=EngineClient_GetOriginDefault status=cleaned subsys=engine_core
extern "C" DECOMP_NOINLINE int EngineClient_GetOriginDefault()
{
    if (!g_Checked_1696A9B98)
    {
        g_Checked_1696A9B98 = true;
        CommandLine* cmd = !g_Ready_167208B0D ? nullptr : &g_CommandLine_141F07600;
        g_Enabled_1696A9BEC = !cmd->methods->Check(cmd, "-noorigin", nullptr);
    }
    return g_Enabled_1696A9BEC ? g_Default_1634F16A9 : 0;
}
