// Source Engine tier1: ConVar multiple-inheritance this-pointer adjustor thunks.
#include <intrin.h>
#include "tier0/platform.h"

struct ConVarParent08Sys;
extern "C" void* ConVar_vfunc_6(const ConVarParent08Sys* self);
extern "C" bool ConVar_IsFlagSet(const ConVarParent08Sys* self, u32 flag);

// @decomp va=0x140482ccc symbol=ConVar_AdjustedVFunc4 status=cleaned name=ConVar::AdjustedVFunc4 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void* ConVar_AdjustedVFunc4(const byte* self)
{
    u64 base;
    _subborrow_u64(0, reinterpret_cast<u64>(self), 64, &base);
    return ConVar_vfunc_6(reinterpret_cast<const ConVarParent08Sys*>(base));
}

// @decomp va=0x140482cd8 symbol=ConVar_AdjustedIsFlagSet status=cleaned name=ConVar::AdjustedIsFlagSet subsys=vgui_and_input
extern "C" DECOMP_NOINLINE bool ConVar_AdjustedIsFlagSet(const byte* self, u32 flag)
{
    u64 base;
    _subborrow_u64(0, reinterpret_cast<u64>(self), 64, &base);
    return ConVar_IsFlagSet(reinterpret_cast<const ConVarParent08Sys*>(base), flag);
}
