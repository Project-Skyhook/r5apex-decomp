#include "engine/command_line_access.h"

namespace
{
extern "C" bool g_Checked_1696A9B98;
extern "C" bool g_Enabled_1696A9BEC;
extern "C" int g_Default_1634F16A9;
}

// @decomp va=0x1401feef0 symbol=EngineClient_GetOriginDefault status=cleaned subsys=engine_core
extern "C" DECOMP_NOINLINE int EngineClient_GetOriginDefault()
{
    if (!g_Checked_1696A9B98)
    {
        g_Checked_1696A9B98 = true;
        auto* cmd = EngineOptions::Get();
        g_Enabled_1696A9BEC = !cmd->methods->Check(cmd, "-noorigin", nullptr);
    }
    return g_Enabled_1696A9BEC ? g_Default_1634F16A9 : 0;
}
