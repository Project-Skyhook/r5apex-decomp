// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast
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

extern "C"
{
    extern volatile char g_TypeCount_167EDD977;
    extern volatile __int64 g_TypeMask_167EDD950;
    extern JobType g_JobTypes_167EE1E00[];
    extern byte g_Queue_14D475396;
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
    void UpdateCollisionJob_1407EE270();
    float Floor_141201848(float);
}

FORCEINLINE byte RegisterJob(Callback run, const char* label)
{
    // Each registered job type has one bit and a corresponding limits entry.
    const unsigned id = byte(_InterlockedExchangeAdd8(&g_TypeCount_167EDD977, 1));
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
    g_Queue_14D475396 = static_cast<byte>(id);
    return byte(id);
}
}

// @decomp va=0x1407ee370 symbol=InitSpatialPartitionJobs_1407EE370 status=cleaned name=C_DirtySpatialPartitionEntityList::Init subsys=animation
extern "C" DECOMP_NOINLINE bool InitSpatialPartitionJobs_1407EE370()
{
    byte id = RegisterJob(UpdateCollisionJob_1407EE270, "UpdateCollPRop");
    unsigned threads = g_Threads_167EDD948;
    g_Jobs_167EDD940.limits[id].minimum = 1;
    float scale = 1.0f / ((float(threads) - 1.0f) * 2.25f + 1.0f);
    float count = Floor_141201848(scale * 65536.0f);
    g_Jobs_167EDD940.limits[id].maximum = unsigned(_mm_cvtss_f32(_mm_max_ss(_mm_set_ss(1.0f), _mm_set_ss(count))));
    return true;
}
