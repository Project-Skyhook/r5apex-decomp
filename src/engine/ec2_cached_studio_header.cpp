// Source Engine engine: CModelInfoClient::GetCachedStudioHeader implementation.
#include "tier0/platform.h"

namespace
{
struct StudioModelInfo
{
    struct Methods
    {
        void* reserved0[6];
        const void* (*GetStudioHeader)(StudioModelInfo*, const void*);
        void* reserved1;
        const void* (*FindModel)(StudioModelInfo*, const char*);
    }* methods;
};
extern "C" StudioModelInfo g_ModelInfo_14173B210;
}

// @decomp va=0x1402581a0 symbol=GetCachedStudioHeader_1402581A0 status=cleaned name=CModelInfoClient::GetCachedStudioHeader subsys=engine_core
extern "C" DECOMP_NOINLINE const void* GetCachedStudioHeader_1402581A0(void*, void*, const void** model, const char* name)
{
    const void* cached = *model;
    if (!cached)
        *model = cached = g_ModelInfo_14173B210.methods->FindModel(&g_ModelInfo_14173B210, name);
    return g_ModelInfo_14173B210.methods->GetStudioHeader(&g_ModelInfo_14173B210, cached);
}
