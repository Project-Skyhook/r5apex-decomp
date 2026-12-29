// Source Engine engine: CModelLoader::UnloadModelData implementation.
#include "tier0/platform.h"

namespace
{
struct Sprite
{
    struct Methods
    {
        void* reserved[13];
        void (*Unload)(Sprite*);
    }* methods;
};
struct Model
{
    byte reserved[4];
    char name[0x104];
    unsigned flags;
    int checkedFrame;
    int type;
    byte data[0x2c];
    union
    {
        u16 handle;
        Sprite* sprite;
    };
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
};
struct ModelCache
{
    struct Methods
    {
        void* reserved[41];
        void (*UnloadStudioModel)(ModelCache*, u16);
    }* methods;
};
extern "C" ModelCache* g_ModelCache_14D40B328;
extern "C" void UnloadBrushModel_140255FC0(ModelLoader*, Model*);
}

// @decomp va=0x140254380 symbol=UnloadModelData_140254380 status=cleaned name=CModelLoader::UnloadModelData subsys=engine_core
extern "C" DECOMP_NOINLINE void UnloadModelData_140254380(ModelLoader* loader)
{
    u16 count = loader->count;
    size_t index = 0;
    if (u16(index) < count)
    {
        size_t remaining = count;
        do
        {
            Model* model = loader->entries[index].model;
            switch (model->type)
            {
            case 1:
                UnloadBrushModel_140255FC0(loader, model);
                break;
            case 2:
                if (model->flags & 4)
                {
                    if (model->sprite)
                    {
                        model->sprite->methods->Unload(model->sprite);
                        model->sprite = nullptr;
                    }
                    model->flags &= ~4u;
                }
                break;
            case 3:
                g_ModelCache_14D40B328->methods->UnloadStudioModel(g_ModelCache_14D40B328, model->handle);
                break;
            }
            ++index;
        } while (--remaining != 0);
    }
}
