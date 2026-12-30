// @decomp-flags /d2SSAOptimizer-
// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast
#include "tier0/job_types.h"
#include <intrin.h>

namespace AgW5bClientEntities { struct DispatchMsg; }

namespace
{
using EngineJobs::Callback;
using EngineJobs::JobType;
using EngineJobs::JobSystem;

struct PvsData
{
    byte data[232];
};
extern "C"
{
    extern PvsData g_PvsData_1693B4BA0;
    extern int g_PvsLimit_14D4DCF78;
    void MarkStaleEntries_912a40();
    void JT_SetJobTypeAffinity(u8 jobType, u32 helpThreadMask, u32 sleepThreadMask);
    float Floor_141201848(float);
    extern volatile char g_TypeCount_167EDD975;
    extern volatile __int64 g_TypeMask_167EDD950;
    extern JobType g_JobTypes_167EE1E00[];
    extern JobSystem g_Jobs_167EDD940;
    extern unsigned g_Threads_167EDD948;
    extern byte g_Master_14D4D969F;
    void TlsSwitchDispatch_14091A150(void*, AgW5bClientEntities::DispatchMsg*);
    extern byte g_CullAccessPath_14D4D9697;
    void T1_912A20(void*, void*, void*);
    extern byte g_PortalVerts_14D4D975C;
    void PvsPortalVerts_140912AB0();
    extern byte g_PortalEdges_14D4D9656;
    void PvsPortalEdges_140912C50();
    extern byte g_ProjectAccessPathsThroughCell_14D4D9657;
    void PvsProjectAccessPathsThroughCell_140914EA0();
    extern byte g_GetPrecalc_14D4D975D;
    void PvsGetPrecalc_140919990();
}

FORCEINLINE byte RegisterJob(Callback run, const char* label, size_t stack)
{
    unsigned id = byte(_InterlockedExchangeAdd8(&g_TypeCount_167EDD975, 1));
    _InterlockedOr64(&g_TypeMask_167EDD950, 1ull << id);
    JobType& type = g_JobTypes_167EE1E00[id];
    type.run = run;
    type.data = nullptr;
    type.context = nullptr;
    type.label = label;
    type.flags = 9;
    type.count = 0;
    type.serial = false;
    type.stack = stack;
    type.budget = 0x400000;
    return byte(id);
}

FORCEINLINE void SetPvsLimit(byte id, float weight, __m128 minimum)
{
    unsigned threads = g_Threads_167EDD948;
    g_Jobs_167EDD940.limits[id].minimum = 1;
    float scale = 1.0f / ((float(threads) - 1.0f) * weight + 1.0f);
    float count = Floor_141201848(scale * 65536.0f);
    g_Jobs_167EDD940.limits[id].maximum = unsigned(_mm_cvtss_f32(_mm_max_ss(minimum, _mm_set_ss(count))));
}
}

// @decomp va=0x14091a230 symbol=InitPvs_14091A230 status=cleaned name=InitPvs subsys=client_entities
extern "C" void InitPvs_14091A230(const PvsData* __restrict source)
{
    g_PvsData_1693B4BA0 = *source;
    MarkStaleEntries_912a40();
    if (!g_Master_14D4D969F)
    {
        g_Master_14D4D969F = RegisterJob(reinterpret_cast<Callback>(TlsSwitchDispatch_14091A150), "PvsMaster", 0xe3110);
        g_CullAccessPath_14D4D9697 = RegisterJob(reinterpret_cast<Callback>(T1_912A20), "PvsCullAccessPath", 0x20000);
        g_PortalVerts_14D4D975C = RegisterJob(PvsPortalVerts_140912AB0, "PvsPortalVerts", 0x20000);
        g_PortalEdges_14D4D9656 = RegisterJob(PvsPortalEdges_140912C50, "PvsPortalEdges", 0x20000);
        g_ProjectAccessPathsThroughCell_14D4D9657 = RegisterJob(PvsProjectAccessPathsThroughCell_140914EA0, "PvsProjectAccessPathsThroughCell", 0x81000);

        const __m128 minimum = _mm_set_ss(1.0f);
        SetPvsLimit(g_CullAccessPath_14D4D9697, 10.25f, minimum);
        SetPvsLimit(g_PortalVerts_14D4D975C, 1.25f, minimum);
        SetPvsLimit(g_PortalEdges_14D4D9656, 1.25f, minimum);
        g_GetPrecalc_14D4D975D = RegisterJob(PvsGetPrecalc_140919990, "PvsGetPrecalc", 0x20000);
        SetPvsLimit(g_GetPrecalc_14D4D975D, 4.25f, minimum);
        JT_SetJobTypeAffinity(g_Master_14D4D969F, -3, -1);
    }
    g_PvsLimit_14D4DCF78 = 0x3000;
}
