#include "tier0/platform.h"
#include <intrin.h>

extern "C" __declspec(align(16)) const float g_AbsMask_14130D8C0[4];
extern "C" byte g_EngineClientFlag_14B3B3757;
extern "C" volatile int g_QueueTestState_1641E4980;

// @decomp va=0x1401ff2c0 symbol=EngineClient_ReadFlag status=cleaned name=CEngineClient::vfunc_190 subsys=engine_core
extern "C" DECOMP_NOINLINE int EngineClient_ReadFlag(void*)
{
    return g_EngineClientFlag_14B3B3757 != 0;
}

// @decomp va=0x140467060 symbol=QueueTest_IsEmpty status=cleaned name=TSListTests::CQueueOps::vfunc_3 subsys=engine_core
extern "C" DECOMP_NOINLINE bool QueueTest_IsEmpty(void*)
{
    return g_QueueTestState_1641E4980 == 0;
}

// @decomp va=0x1401f9720 symbol=AbsVector4 status=cleaned name=AbsVector4 subsys=engine_core
extern "C" DECOMP_NOINLINE __m128 AbsVector4(const float* value)
{
    return _mm_and_ps(_mm_load_ps(g_AbsMask_14130D8C0), _mm_load_ps(value));
}
