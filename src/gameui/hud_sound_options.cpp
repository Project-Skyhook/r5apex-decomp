#include "engine/command_line_access.h"

// @decomp va=0x140951eb0 status=cleaned symbol=UseDevSound_140951EB0 subsys=hud_and_rui
extern "C" bool UseDevSound_140951EB0()
{
    bool enabled = false;
    auto* developer = EngineOptions::Get();
    if (developer->methods->Find(developer, "-devsound"))
        enabled = true;

    auto* shipping = EngineOptions::Get();
    if (shipping->methods->Find(shipping, "-shipsound"))
        enabled = false;
    return enabled;
}
