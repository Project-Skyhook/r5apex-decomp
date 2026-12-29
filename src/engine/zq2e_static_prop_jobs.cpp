// @decomp-remove-flags /fp:fast
// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
using Callback = void (*)();
struct JobType
{
    Callback run;
    void* data;
    void* context;
    u64 stack;
    const char* label;
    u64 flags;
    unsigned count;
    bool serial;
    byte pad[11];
    u64 budget;
    byte tail[56];
};

struct CommandLine
{
    int (**methods)(CommandLine*, const char*);
};
extern "C"
{
    extern CommandLine g_CommandLine_141F07600;
    extern bool g_CommandLineReady_167208B0D;
    extern volatile char g_TypeCount_167EDD977;
    extern volatile __int64 g_TypeMask_167EDD950;
    extern JobType g_JobTypes_167EE1E00[];
    extern byte g_GatherProps_14B383390;
    extern byte g_SecondPass_14B383394;
    extern byte g_ShadowPass_14B383395;
    struct JobSystem
    {
        byte data[0x44ec];
        struct Limits
        {
            unsigned minimum, maximum;
            byte rest[120];
        } limits[64];
    };
    extern JobSystem g_Jobs_167EDD940;
    extern unsigned g_Threads_167EDD948;
    void GatherLegacy_14029BEF0();
    void ShadowLegacy_14029C740();
    void Gather_14029CE40();
    void Shadow_14029D780();
    void FirstPass_140291780();
    float Floor_141201848(float);
}

FORCEINLINE byte RegisterJob(Callback run, const char* label)
{
    unsigned id = byte(_InterlockedExchangeAdd8(&g_TypeCount_167EDD977, 1));
    _InterlockedOr64(&g_TypeMask_167EDD950, 1ull << id);
    JobType& type = g_JobTypes_167EE1E00[id];
    type.run = run;
    type.data = nullptr;
    type.context = nullptr;
    type.flags = 11;
    type.count = 0;
    type.serial = false;
    type.stack = 0x20000;
    type.label = label;
    type.budget = 0x400000;
    return byte(id);
}
}

// @decomp va=0x14028fb80 symbol=RegisterStaticPropJobs status=cleaned name=RegisterStaticPropJobs subsys=engine_core
extern "C" DECOMP_NOINLINE bool RegisterStaticPropJobs()
{
    CommandLine* cmd = &g_CommandLine_141F07600;
    if (!g_CommandLineReady_167208B0D)
        cmd = nullptr;
    if (cmd->methods[11](cmd, "-force_old_gather_props"))
    {
        g_SecondPass_14B383394 = RegisterJob(GatherLegacy_14029BEF0, "Gather static props second pass");
        g_ShadowPass_14B383395 = RegisterJob(ShadowLegacy_14029C740, "Gather static props second pass use shadow lod");
    }
    else
    {
        g_SecondPass_14B383394 = RegisterJob(Gather_14029CE40, "Gather static props second pass");
        g_ShadowPass_14B383395 = RegisterJob(Shadow_14029D780, "Gather static props second pass use shadow lod");
    }

    byte id = RegisterJob(FirstPass_140291780, "Gather static props");
    unsigned threads = g_Threads_167EDD948;

    size_t slot = _mm_cvtsi128_si32(_mm_cvtsi32_si128(id));
    g_GatherProps_14B383390 = byte(slot);
    g_Jobs_167EDD940.limits[slot].minimum = 8;
    float scale = 1.0f / ((float(threads) - 1.0f) * 2.25f + 1.0f);
    float count = Floor_141201848(scale * 65536.0f);
    g_Jobs_167EDD940.limits[slot].maximum = unsigned(_mm_cvtss_f32(_mm_max_ss(_mm_set_ss(1.0f), _mm_set_ss(count))));
    return true;
}
