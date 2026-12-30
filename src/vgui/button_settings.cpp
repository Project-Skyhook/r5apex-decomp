#include "vgui/button_settings.h"

using ButtonPanel = ButtonSettings::Panel<0x320, 0x376>;

// @decomp va=0x140499380 symbol=Button_GetSettings_140499380 status=cleaned name=Button_GetSettings subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Button_GetSettings_140499380(ButtonPanel* self, ButtonSettings::KeyValues* kv)
{
    ButtonSettings::GetSettings(self, kv);
}
