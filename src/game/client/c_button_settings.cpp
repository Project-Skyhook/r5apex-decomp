#include "vgui/button_settings.h"

using ButtonPanel = ButtonSettings::Panel<0x31E, 0x33C>;

// @decomp va=0x140925f90 symbol=Button_GetSettings_140925F90 status=cleaned name=Button_GetSettings subsys=client_entities
extern "C" DECOMP_NOINLINE void Button_GetSettings_140925F90(ButtonPanel* self, ButtonSettings::KeyValues* kv)
{
    ButtonSettings::GetSettings(self, kv);
}
