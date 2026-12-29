// Source Engine engine: CModelLoader::ClearModels and CModelLoader::PurgeUnusedModels helpers.
#include "tier0/platform.h"

struct PoolNode_GS;
void Pool_FreeBlobs_140479530(PoolNode_GS*);

namespace
{
struct Model
{
    byte reserved[0x108];
    unsigned flags;
};
struct ModelEntry
{
    byte reserved[0x10];
    Model* model;
};
struct ModelLoader
{
    byte reserved[0x10];
    ModelEntry* entries;
    byte padding[0x12];
    u16 count;
    byte mapState[0x38 - 0x2c];
    byte modelPool[0x30];
};
extern "C" void UnloadModel_140256480(ModelLoader*, Model*);

}

// @decomp va=0x140253480 symbol=ClearModels_140253480 status=cleaned name=CModelLoader::ClearModels subsys=engine_core
extern "C" DECOMP_NOINLINE void ClearModels_140253480(ModelLoader* loader)
{
    u16 count = loader->count;
    size_t index = 0;
    if (u16(index) < count)
    {
        size_t remaining = count;
        do
        {
            Model* model = loader->entries[index].model;
            model->flags &= ~2u;
            if (model->flags & 1)
                UnloadModel_140256480(loader, model);
            ++index;
        } while (--remaining != 0);
    }
    Pool_FreeBlobs_140479530(reinterpret_cast<PoolNode_GS*>(loader->modelPool));
}

// @decomp va=0x140254460 symbol=PurgeUnusedModels_140254460 status=cleaned name=CModelLoader::PurgeUnusedModels subsys=engine_core
extern "C" DECOMP_NOINLINE void PurgeUnusedModels_140254460(ModelLoader* loader)
{
    u16 count = loader->count;
    size_t index = 0;
    if (u16(index) < count)
    {
        size_t remaining = count;
        do
        {
            Model* model = loader->entries[index].model;
            if (!(model->flags & 2) && (model->flags & 1))
                UnloadModel_140256480(loader, model);
            ++index;
        } while (--remaining != 0);
    }
}
