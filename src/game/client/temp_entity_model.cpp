#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct Renderable
{
    struct Methods
    {
        void* reserved[11];
        const void* (*GetModel)(Renderable*);
    }* methods;
};

struct LocalTempEntity
{
    struct Methods
    {
        void* reserved[8];
        const float* (*GetOrigin)(LocalTempEntity*);
    }* methods;
    void* unknown;
    Renderable renderable;
    byte reserved[0x38 - 0x18];
    int modelIndex;
};

struct ModelInfo
{
    struct Methods
    {
        void* reserved[8];
        void (*GetBounds)(ModelInfo*, const void*, float*, float*);
    }* methods;
};

extern "C" ModelInfo* g_ModelInfo_14D413E20;
extern "C" void ResetLocalModel_14061E4D0(LocalTempEntity*, void*);
}

// @decomp va=0x1406d64e0 symbol=ClearTempEntityModel status=cleaned name=sub_1406d64e0 subsys=client_entities
extern "C" DECOMP_NOINLINE uintptr_t ClearTempEntityModel(void*, LocalTempEntity* entity)
{
    unsigned __int64 entityValueBits;
    _addcarry_u64(0, reinterpret_cast<unsigned __int64>(entity), 0, &entityValueBits);
    entity = reinterpret_cast<LocalTempEntity*>(entityValueBits);

    const void* model = entity->renderable.methods->GetModel(&entity->renderable);
    if (!model)
        return reinterpret_cast<uintptr_t>(model);

    auto* methods = g_ModelInfo_14D413E20->methods;
    model = entity->renderable.methods->GetModel(&entity->renderable);
    alignas(16) float maxs[3];
    alignas(16) float mins[3];
    methods->GetBounds(g_ModelInfo_14D413E20, model, mins, maxs);
    alignas(16) float worldMins[3], worldMaxs[3];
    for (s64 i = 0; i < 3; ++i)
    {
        worldMins[i] = mins[i] + entity->methods->GetOrigin(entity)[i];
        worldMaxs[i] = maxs[i] + entity->methods->GetOrigin(entity)[i];
    }

    entity->modelIndex = -1;
    ResetLocalModel_14061E4D0(entity, nullptr);
    return 1;
}
