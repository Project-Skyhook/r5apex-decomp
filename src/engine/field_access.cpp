// Source Engine: Reads a boolean field from CEngineClient (vfunc_356).
#include "tier0/platform.h"
#include <intrin.h>

// @decomp va=0x1401ffc60 symbol=CEngineClient_vfunc_356_1FFC60 status=cleaned name=CEngineClient::vfunc_356 subsys=engine_core
extern "C" DECOMP_NOINLINE bool CEngineClient_vfunc_356_1FFC60(void*, int* p)
{
    return p[5] >= p[6] || !*reinterpret_cast<u8*>(p + 4);
}
