#include "tier0/platform.h"

namespace
{
extern "C" bool g_Requested_14B3836A5;
extern "C" bool g_Ready_1634F1690;
extern "C" int g_Status_1634F16A8;
extern "C" void* g_Service_1634F16B0;
extern "C" void* GetUser_1410A2CF0();
extern "C" void AchievementCallback_1401E3990();
extern "C" void Grant_1410A30C0(void*, void*, int, int, const char*, int, void (*)(), void*);
}

// @decomp va=0x1401ff1b0 symbol=Origin_UnlockAchievementByID status=cleaned subsys=engine_core
extern "C" DECOMP_NOINLINE void Origin_UnlockAchievementByID(void*, int id)
{
    if (!g_Requested_14B3836A5)
        g_Requested_14B3836A5 = true;
    if (g_Ready_1634F1690 && !g_Status_1634F16A8)
    {
        Grant_1410A30C0(g_Service_1634F16B0, GetUser_1410A2CF0(), id, 1,
            "18802df3-429b-4c1e-9826-2514df4fb188", 10000, AchievementCallback_1401E3990, nullptr);
    }
}
