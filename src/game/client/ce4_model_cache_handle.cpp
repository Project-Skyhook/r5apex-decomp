#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: Script_GetModelCacheHandle.
// ---------------------------------------------------------------------------

namespace
{
struct Model;
struct ModelInfo
{
    struct Methods
    {
        void* reserved;
        const Model* (*GetModel)(ModelInfo*, int);
        int (*GetModelIndex)(ModelInfo*, const char*);
        void* slots[33];
        unsigned short (*GetCacheHandle)(ModelInfo*, const Model*);
    }* methods;
};

extern "C" ModelInfo* g_ModelInfo_14D413E20;
extern "C" void Script_Error_1408DDB70(const char*, ...);
}

// @decomp va=0x140771020 symbol=Script_GetModelCacheHandle_140771020 status=cleaned name=Script_GetModelCacheHandle subsys=client_entities
extern "C" DECOMP_NOINLINE unsigned short Script_GetModelCacheHandle_140771020(const char* caller, const char* modelName)
{
    constexpr unsigned short InvalidHandle = 0xffff;
    if (!modelName)
    {
        Script_Error_1408DDB70("%s: Null model name.", caller, modelName);
        return InvalidHandle;
    }

    const int index = g_ModelInfo_14D413E20->methods->GetModelIndex(g_ModelInfo_14D413E20, modelName);
    if (index == -1)
    {
        Script_Error_1408DDB70("%s: GetModelIndex failed for model '%s'", caller, modelName);
        return InvalidHandle;
    }

    const Model* model = g_ModelInfo_14D413E20->methods->GetModel(g_ModelInfo_14D413E20, index);
    if (!model)
    {
        Script_Error_1408DDB70("%s: GetModel failed for model '%s'.", caller, modelName);
        return InvalidHandle;
    }

    const unsigned short handle = g_ModelInfo_14D413E20->methods->GetCacheHandle(g_ModelInfo_14D413E20, model);
    if (handle != InvalidHandle)
        return handle;
    Script_Error_1408DDB70("%s: GetCacheHandle failed for model '%s'.", caller, modelName);
    return InvalidHandle;
}

