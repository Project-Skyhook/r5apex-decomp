#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client HUD/RUI forwarding thunks: CHLClient and RuiPanel.
// ---------------------------------------------------------------------------

extern "C" int Sub_140982420(void* self, void* vm, bool mode); // 0x140982420
extern "C" void Sub_1406FA3D0(void* self); // 0x1406fa3d0
extern "C" void Sub_1406FCEF0(void* self); // 0x1406fcef0
extern "C" void Sub_140937F80(void* rui, void* panel); // 0x140937f80
extern byte g_Object_1422CAE10[];
extern byte g_Object_1422D0710[];

// @decomp va=0x1405c1860 symbol=CHLClient_Forward_1405C1860 status=cleaned name=CHLClient::vfunc_91 subsys=client_entities
extern "C" DECOMP_NOINLINE void CHLClient_Forward_1405C1860(void*, void* rui, void* panel)
{
    Sub_140937F80(rui, panel);
}

// @decomp va=0x1406f0ef0 symbol=Method_Forward_1406F0EF0 status=cleaned name=Method_Forward_1406F0EF0 subsys=client_entities
extern "C" DECOMP_NOINLINE void Method_Forward_1406F0EF0()
{
    Sub_1406FA3D0(g_Object_1422CAE10);
}

// @decomp va=0x1406fe460 symbol=Method_Forward_1406FE460 status=cleaned name=Method_Forward_1406FE460 subsys=client_entities
extern "C" DECOMP_NOINLINE void Method_Forward_1406FE460()
{
    Sub_1406FCEF0(g_Object_1422D0710);
}

// @decomp va=0x140938b00 symbol=RuiPanel_Forward_140938B00 status=cleaned name=RuiPanel::vfunc_135 subsys=client_entities
extern "C" DECOMP_NOINLINE void RuiPanel_Forward_140938B00(byte* self)
{
    Sub_140937F80(self + 0x280, self);
}

// @decomp va=0x140982410 symbol=Method_ReadColor_140982410 status=cleaned name=Method_ReadColor_140982410 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int Method_ReadColor_140982410(void* self, void* vm)
{
    return Sub_140982420(self, vm, false);
}

// @decomp va=0x140982830 symbol=Method_ReadColor_140982830 status=cleaned name=Method_ReadColor_140982830 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int Method_ReadColor_140982830(void* self, void* vm)
{
    return Sub_140982420(self, vm, true);
}
