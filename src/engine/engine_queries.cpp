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

namespace
{
struct UniformStream
{
    struct Methods
    {
        void* reserved[3];
        s32 (*RandomInt)(UniformStream*, s32, s32);
    }* methods;
};

struct StringDictionary
{
    byte pad00[8];
    bool enabled;
    byte pad09[15];
    u64* entries;
};
extern "C" UniformStream g_Random_141739BF8;
extern "C" void UpdateEntry_14025C060(void*);
}

// @decomp va=0x14025c030 symbol=CNetworkStringDict_UpdateDictionary status=cleaned name=CNetworkStringDict::UpdateDictionary subsys=engine_core
extern "C" DECOMP_NOINLINE void CNetworkStringDict_UpdateDictionary(StringDictionary* self, u16 index)
{
    if (self->enabled)
        UpdateEntry_14025C060(self->entries + size_t(index) * 9 + 1);
}

// @decomp va=0x14027aac0 symbol=CEngineUniformRandomStream_RandomIntZeroMax status=cleaned name=CEngineUniformRandomStream::RandomIntZeroMax subsys=engine_core
extern "C" DECOMP_NOINLINE s32 CEngineUniformRandomStream_RandomIntZeroMax()
{
    return g_Random_141739BF8.methods->RandomInt(&g_Random_141739BF8, 0, 0x7fff);
}

extern "C" int g_OverlayState_14B37BD04;
extern "C" int g_OverlaySaved_14B37BCC4;
extern "C" int g_OverlayFrame_14B37C504;
extern "C" int g_ServerState_16073AE08;
extern "C" int g_DefaultFrame_141809DA8;

// @decomp va=0x140209810 symbol=CIVDebugOverlay_vfunc_22 status=cleaned name=CIVDebugOverlay::vfunc_22 subsys=engine_core
extern "C" DECOMP_NOINLINE void CIVDebugOverlay_vfunc_22(void*)
{
    g_OverlaySaved_14B37BCC4 = g_OverlayState_14B37BD04;
    g_OverlayFrame_14B37C504 = g_ServerState_16073AE08 != 3 ? g_DefaultFrame_141809DA8 : g_OverlayFrame_14B37C504;
}
