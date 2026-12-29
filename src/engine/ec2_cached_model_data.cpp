// Source Engine engine: CModelInfoClient::GetCachedModelData implementation.
#include "tier0/platform.h"

namespace
{
struct Model;
struct ModelInfo
{
    struct Methods
    {
        void* reserved;
        Model* (*GetModel)(ModelInfo*, int);
    }* methods;
};
struct ModelCache
{
    struct Methods
    {
        void* slots[21];
        const void* (*GetModelData)(ModelCache*, u16);
    }* methods;
};
struct Model
{
    byte reserved[0x140];
    u16 handle;
};
extern "C" ModelCache* g_ModelCache_14D40B328;
extern "C" double g_ModelLookupTime_14B37D088;
extern "C" double Plat_FloatTime_140466C00();
}

// @decomp va=0x140258740 symbol=GetCachedModelData_140258740 status=cleaned name=CModelInfoClient::GetCachedModelData subsys=engine_core
extern "C" DECOMP_NOINLINE const void* GetCachedModelData_140258740(ModelInfo* info, int index)
{
    if (index > 0)
    {
        const Model* model = info->methods->GetModel(info, index);
        if (model)
        {
            double start = Plat_FloatTime_140466C00();
            const void* data = g_ModelCache_14D40B328->methods->GetModelData(g_ModelCache_14D40B328, model->handle);
            g_ModelLookupTime_14B37D088 += Plat_FloatTime_140466C00() - start;
            return data;
        }
    }
    return nullptr;
}

