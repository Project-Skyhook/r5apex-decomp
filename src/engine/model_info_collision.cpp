#include <intrin.h>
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
        void* slots[4];
        const void* (*GetStudioHeader)(ModelInfo*, const Model*);
    }* methods;
};
struct ModelCache
{
    struct Methods
    {
        void* slots[21];
        const void* (*GetModelData)(ModelCache*, u16);
        void* otherSlots[2];
        const void* (*GetCollisionData)(ModelCache*, u16);
    }* methods;
};
struct Model
{
    byte reserved[0x110];
    int type;
    unsigned flags;
    byte data[0x28];
    u16 handle;
};
extern "C" ModelCache* g_ModelCache_14D40B328;
extern "C" double g_ModelLookupTime_14B37D088;
extern "C" double Plat_FloatTime_140466C00();
extern "C" const void** g_BrushCollisionData_1634F14F0;
}

// @decomp va=0x1402587c0 symbol=GetModelCollisionData_1402587C0 status=cleaned name=CModelInfoClient::vfunc_7 subsys=engine_core
extern "C" DECOMP_NOINLINE const void* GetModelCollisionData_1402587C0(ModelInfo* info, int indexInput)
{
    unsigned indexBits;
    _addcarry_u32(0, static_cast<unsigned>(indexInput), 0, &indexBits);
    int index = static_cast<int>(indexBits);
    if (unsigned(index) > 4095)
        goto noCollision;
    {
        const Model* model = info->methods->GetModel(info, index);
        if (!model)
            goto brushCollision;
        switch (model->type)
        {
        case 1:
            goto brushCollision;
        case 3:
            break;
        default:
            goto noCollision;
        }
        double start = Plat_FloatTime_140466C00();
        const void* data = g_ModelCache_14D40B328->methods->GetCollisionData(g_ModelCache_14D40B328, model->handle);
        g_ModelLookupTime_14B37D088 += Plat_FloatTime_140466C00() - start;
        return data;
    }
brushCollision:
    return g_BrushCollisionData_1634F14F0[index - 1LL];
noCollision:
    return nullptr;
}
