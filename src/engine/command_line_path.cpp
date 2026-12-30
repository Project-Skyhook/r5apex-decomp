#include "engine/command_line_access.h"

// @decomp va=0x140448e00 symbol=CommandLine_GetGamePath status=cleaned subsys=engine_core
extern "C" DECOMP_NOINLINE const char* CommandLine_GetGamePath()
{
    auto* cmd = EngineOptions::Get();
    auto value = cmd->methods->Value;
    return value(cmd, "-vproject", value(cmd, "-game", nullptr));
}
