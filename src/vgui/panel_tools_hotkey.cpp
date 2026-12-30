// @decomp-flags /d2SSAOptimizer-
#include "engine/command_line_access.h"

namespace
{
struct Panel
{
    byte pad00[0x32c];
    u16 hotkey;
};
}

// @decomp va=0x1404ff2f0 symbol=Panel_SetToolsHotkey status=cleaned subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Panel_SetToolsHotkey(Panel* panel, u16 key)
{
    auto* cmd = EngineOptions::Get();
    if (cmd->methods->Find(cmd, "-tools"))
        panel->hotkey = 0;
    else
        panel->hotkey = key;
}
