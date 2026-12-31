#include "vscript/script_instance.h"
#include <intrin.h>

using namespace ScriptBinding;

namespace
{
extern "C" void Warning_1408DDB70(const char* fmt, ...);
extern "C" u32 GetSeed_140E41CC0();

extern "C" s32 g_nStage_1427B6928;
extern "C" u32 g_uSeed_1427B692C;
extern "C" u32 g_uSaltA_1695075D8;
extern "C" u32 g_uSaltB_16951AF30;

static FORCEINLINE void UpdateRegistrationSeed()
{
    const u32 seed = GetSeed_140E41CC0();
    const u32 level = _mm_cvtsi128_si32(_mm_cvtsi32_si128(g_uSaltA_1695075D8 ^ seed));
    g_uSeed_1427B692C = level ^ u32(_mm_cvtsi128_si32(_mm_cvtsi32_si128(g_uSaltB_16951AF30)));
}
}

// @decomp va=0x140e61cf0 symbol=SqServerCommitStage4_140E61CF0 status=cleaned name=EndRegisteringLevelFunctions subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SqServerCommitStage4_140E61CF0(VM* vm)
{
    if (g_nStage_1427B6928 < 3)
        Warning_1408DDB70("Can't end - Never called BeginRegisteringLevelFunctions().");
    else if (g_nStage_1427B6928 > 3)
        Warning_1408DDB70("Already called EndRegisteringLevelFunctions().");
    else
    {
        g_nStage_1427B6928 = 4;
        UpdateRegistrationSeed();
    }
    return Finish(vm, 0);
}

// @decomp va=0x140e61d80 symbol=SqServerCommitStage2_140E61D80 status=cleaned name=EndRegisteringFunctions subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SqServerCommitStage2_140E61D80(VM* vm)
{
    if (g_nStage_1427B6928 < 1)
        Warning_1408DDB70("Can't end - Never called BeginRegisteringFunctions().");
    else if (g_nStage_1427B6928 > 1)
        Warning_1408DDB70("Already called EndRegisteringFunctions().");
    else
    {
        g_nStage_1427B6928 = 2;
        UpdateRegistrationSeed();
    }
    return Finish(vm, 0);
}
