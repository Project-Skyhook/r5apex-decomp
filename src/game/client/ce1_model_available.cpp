#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: IsModelAvailable, HasEngineModel.
// ---------------------------------------------------------------------------

namespace
{
struct ClientEntity
{
    struct Methods
    {
        void* reserved[11];
        const void* (*GetModel)(ClientEntity*);
    }* methods;
    byte reserved08[0x40];
    const void* model;
    byte reserved50[0x401];
    bool modelReady;
};

struct ModelInfo
{
    struct Methods
    {
        void* reserved[16];
        bool (*CheckModel)(ModelInfo*, const void*);
    }* methods;
};

struct EngineClient
{
    struct Methods
    {
        void* reserved[26];
        bool (*CheckModel)(EngineClient*, const void*);
    }* methods;
};

extern "C" ModelInfo* g_ModelInfo_14D413E20;
extern "C" EngineClient* g_EngineClient_14D412780;
}

// @decomp va=0x14061a3e0 symbol=IsModelAvailable_14061A3E0 status=cleaned name=IsModelAvailable subsys=client_entities
extern "C" DECOMP_NOINLINE bool IsModelAvailable_14061A3E0(ClientEntity* entity)
{
    return g_ModelInfo_14D413E20->methods->CheckModel(g_ModelInfo_14D413E20, entity->model)
        || entity->modelReady;
}

// @decomp va=0x14061a590 symbol=HasEngineModel_14061A590 status=cleaned name=HasEngineModel subsys=client_entities
extern "C" DECOMP_NOINLINE int HasEngineModel_14061A590(ClientEntity* entity)
{
    const void* model = entity->methods->GetModel(entity);
    if (model && g_EngineClient_14D412780->methods->CheckModel(g_EngineClient_14D412780, model))
        return 1;
    return 0;
}
