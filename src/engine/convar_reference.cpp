// @decomp-ltcg
#include "tier1/convar_ref.h"

using namespace ConsoleVariable;

// @decomp va=0x140470740 symbol=ConVarRef_Init status=cleaned subsys=engine_core
extern "C" DECOMP_NOINLINE void ConVarRef_Init(ConVarRef* ref, const char* name)
{
    ref->Init(name);
}
