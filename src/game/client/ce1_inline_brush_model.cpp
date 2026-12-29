#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: IsInlineBrushModel.
// ---------------------------------------------------------------------------

namespace
{
struct ClientEntity
{
    byte reserved[0x48];
    const void* model;
};
struct ModelInfo
{
    struct Methods
    {
        void* reserved[3];
        const char* (*GetModelName)(ModelInfo*, const void*);
        void* reserved20[8];
        int (*GetModelType)(ModelInfo*, const void*);
    }* methods;
};
extern "C" ModelInfo* g_ModelInfo_14D413E20;
}

// @decomp va=0x14061cf40 symbol=IsInlineBrushModel_14061CF40 status=cleaned name=IsInlineBrushModel subsys=client_entities
extern "C" DECOMP_NOINLINE bool IsInlineBrushModel_14061CF40(const ClientEntity* entity)
{
    if (entity->model && g_ModelInfo_14D413E20->methods->GetModelType(g_ModelInfo_14D413E20, entity->model) == 1
        && g_ModelInfo_14D413E20->methods->GetModelName(g_ModelInfo_14D413E20, entity->model)[0] == '*')
        return true;
    return false;
}
