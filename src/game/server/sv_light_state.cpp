#include "tier0/platform.h"

extern "C"
{
    extern u8* g_pLightMgr_14D4ECBD0;
    extern float g_LightPos_16953AEC0[3];
    extern u8 g_LightDirty_14D4EBF4F;
    extern u8 g_LightActive_14D4EBF4E;
    extern u8 g_LightReset_141721BAB;
    extern u8 g_LightFlag_14D4EC3B0;
    extern float g_LightVector_16953AE70[3];
    extern u32 g_LightState_14D4ECC18;
    void LightMgrNotify_140D46650(u8* mgr);
}

// @decomp va=0x140d46970 symbol=ResetLightState_140D46970 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void ResetLightState_140D46970()
{
    g_LightPos_16953AEC0[0] = 0.0f;
    g_LightPos_16953AEC0[1] = 0.0f;
    g_LightPos_16953AEC0[2] = 0.0f;
    g_LightDirty_14D4EBF4F = 0;
    g_LightActive_14D4EBF4E = 0;
    g_LightReset_141721BAB = 1;
    g_LightFlag_14D4EC3B0 = 0;
    g_LightVector_16953AE70[2] = 0.0f;
    g_LightVector_16953AE70[1] = 0.0f;
    g_LightVector_16953AE70[0] = 0.0f;
    g_LightState_14D4ECC18 = 0;
    if (g_pLightMgr_14D4ECBD0)
        LightMgrNotify_140D46650(g_pLightMgr_14D4ECBD0);
}
