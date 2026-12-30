#include "tier1/convar_ref.h"

using namespace ConsoleVariable;
extern "C" ConVar* g_AmbientOcclusionMode_1422DFA58;

// @decomp va=0x1407595f0 symbol=ClientUseSSAO_1407595F0 status=cleaned name=ClientUseSSAO subsys=client_entities
extern "C" DECOMP_NOINLINE bool ClientUseSSAO_1407595F0()
{
    ConVarRef ssao("ssao_enabled");
    if (!ssao.variable->value)
        return false;
    return static_cast<u32>(g_AmbientOcclusionMode_1422DFA58->value) - 1 <= 6;
}
