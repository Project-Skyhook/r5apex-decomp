#include "tier0/platform.h"

namespace {
struct ConVar {
    byte padding[0x58];
    const char* value;
};
extern "C" u32 g_ConVarFlags_141809E38;
extern "C" ConVar* g_ConVarParent_141809E48;
extern "C" const char g_EmptyLogStr_141324120[];
extern "C" const char g_NeverAsString_141326338[];
extern "C" char* EngineCmd_Strncpy_1411BD6D0(char*, const char*, s64);

static FORCEINLINE const char* GetValue()
{
    if (g_ConVarFlags_141809E38 & 0x1000)
        return g_NeverAsString_141326338;
    const char* val = g_ConVarParent_141809E48->value;
    return val ? val : g_EmptyLogStr_141324120;
}
}
// @decomp va=0x140204f80 symbol=CEngineClient_GetConVarValueStr status=cleaned name=CEngineClient::vfunc_260 subsys=engine_core
extern "C" DECOMP_NOINLINE void CEngineClient_GetConVarValueStr(void*, char* dst, s32 maxLen)
{
    const char* src = GetValue();
    if (src)
    {
        s64 n = maxLen;
        EngineCmd_Strncpy_1411BD6D0(dst, src, n);
        if (n > 0)
            dst[n - 1] = 0;
    }
    else
        *dst = 0;
}
