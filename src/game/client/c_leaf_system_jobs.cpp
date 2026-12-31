#include "tier0/job_types.h"
#include <intrin.h>

namespace
{
using EngineJobs::JobType;

extern "C" volatile char g_TypeCount_167EDD977;
extern "C" volatile __int64 g_TypeMask_167EDD950;
extern "C" JobType g_JobTypes_167EE1E00[64];
extern "C" unsigned char g_BuildListJob_14D413E62;
extern "C" void BuildRenderableLists_1405CC560();
}

// @decomp va=0x1405c6670 symbol=InitClientLeafSystem_1405C6670 status=cleaned name=CClientLeafSystem::Init subsys=client_entities
extern "C" DECOMP_NOINLINE bool InitClientLeafSystem_1405C6670()
{
    // Each registered type occupies one slot in the 64-bit mask.
    const unsigned id = static_cast<unsigned char>(_InterlockedExchangeAdd8(&g_TypeCount_167EDD977, 1));
    _InterlockedOr64(&g_TypeMask_167EDD950, 1ull << id);
    JobType& job = g_JobTypes_167EE1E00[id];
    job.run = BuildRenderableLists_1405CC560;
    job.data = nullptr;
    job.context = nullptr;
    job.count = 0;
    job.serial = false;
    job.label = "BuildRenderableRenderAndStaticPropLists";
    job.flags = 11;
    job.stack = 0x64000;
    job.budget = 0x400000;
    g_BuildListJob_14D413E62 = static_cast<byte>(id);
    return true;
}
