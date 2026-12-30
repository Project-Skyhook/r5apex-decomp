#include "tier0/platform.h"

extern "C" u8* g_pDroneTypeTable_165E4B850;
extern "C" void AI_SetInterval_140EBAE10(u8*, float, float);

// @decomp va=0x140d6f430 size=91 symbol=CNPC_Drone_TryAttack_140D6F430 status=cleaned name=CNPC_Drone::vfunc_410 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 CNPC_Drone_TryAttack_140D6F430(u8* self)
{
    if ((u8(*reinterpret_cast<u32*>(self + 0x5a34) >> 13) & 1) != 0)
    {
        float val = *reinterpret_cast<float*>(self + 0x69f4);
        if (val > 0.0f)
        {
            s64 typeIdx = *reinterpret_cast<s32*>(self + 0x5b40);
            float scale = *reinterpret_cast<float*>(g_pDroneTypeTable_165E4B850 + typeIdx * 0x1e10 + 0x1dfc);
            AI_SetInterval_140EBAE10(self, val * scale, 0.0f);
            return 0xc;
        }
    }
    return 0;
}
