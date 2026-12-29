// Engine core: initializes CBSPPack CPU checks, gamma/noise tables, and pack commands.
// @decomp-flags /d2SSAOptimizer-
#include "tier0/platform.h"

namespace
{
struct CpuFeatures
{
    u32 size;
    u8 flags;
};

extern "C" const CpuFeatures* GetCpuFeatures_140463890();
extern "C" void ReportError_140464C60(const char*, ...);
extern "C" void InitGammaTables_1404271F0(float, float);
extern "C" void InitNoiseTables_140430DB0(u32);
extern "C" void InitBSPPackCommands_1401DC4B0(void*);
extern "C" bool g_BSPPackInitialized_14D403A2A;
extern "C" byte* g_BSPPackServices_14D40B390;
extern "C" byte* g_BSPPackServiceInterface_14B35CC68;
}

// @decomp va=0x1401e06a0 symbol=BSPPackInit_1401E06A0 status=cleaned name=CBSPPack::Init subsys=engine_core
extern "C" DECOMP_NOINLINE void BSPPackInit_1401E06A0(void*, byte* services, void* context)
{
    if (!g_BSPPackInitialized_14D403A2A)
    {
        if ((GetCpuFeatures_140463890()->flags & 0x18) != 0x18)
            ReportError_140464C60("SSE and SSE2 are required.");
        g_BSPPackInitialized_14D403A2A = true;
        InitGammaTables_1404271F0(2.2f, 2.2f);
        InitNoiseTables_140430DB0(0x31415926);
    }
    g_BSPPackServices_14D40B390 = services;
    if (services)
        services += 8;
    g_BSPPackServiceInterface_14B35CC68 = services;
    InitBSPPackCommands_1401DC4B0(context);
}
