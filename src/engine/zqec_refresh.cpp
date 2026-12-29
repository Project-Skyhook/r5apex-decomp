// Engine model loader: refreshes brush and model sources against the cache.
#include <intrin.h>
// @decomp-ltcg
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
struct ModelSourceEntry
{
    const void* data;
    byte reserved[8];
    volatile unsigned state;
};
struct ModelSourceResult
{
    byte reserved[0x10];
    const ModelSourceEntry* entry;
};
struct ModelSource
{
    struct Methods
    {
        void* reserved0[76];
        bool (*Find)(ModelSource*, const char*, ModelSourceResult*);
    }* methods;
};
struct MaterialSystem
{
    struct Methods
    {
        void* reserved[96];
        void (*Purge)(MaterialSystem*);
    }* methods;
};
extern "C" MaterialSystem* g_Materials_14D40B378;
extern "C" ModelCache* g_ModelCache_14D40B328;
extern "C" ModelSource* g_ModelSource_14D40B390;
extern "C" int g_ModelCheckFrame_141716E54;
extern "C" void UnloadBrushModel_140255FC0(ModelLoader*, Model*);
extern "C" void UnloadModel_140256480(ModelLoader*, Model*);
}

// @decomp va=0x1402544c0 symbol=RefreshModelSources_1402544C0 status=cleaned name=CModelLoader::RefreshModelSources subsys=engine_core
extern "C" DECOMP_NOINLINE void RefreshModelSources_1402544C0(ModelLoader* loader, bool force)
{
    u16 count = loader->count;
    size_t index = 0;
    int frame = g_ModelCheckFrame_141716E54;
    if (u16(index) < count)
    {
        size_t remaining = count;
        do
        {
            Model* model = loader->entries[index].model;
            if ((model->flags & 1) && (force || model->checkedFrame != frame))
            {
                ModelSourceResult result;
                if (g_ModelSource_14D40B390->methods->Find(g_ModelSource_14D40B390, model->name, &result) &&
                    result.entry->data && result.entry->state == 0)
                    model->checkedFrame = frame;
                else
                    model->flags &= ~2u;
            }
            ++index;
        } while (--remaining != 0);
    }
    count = loader->count;
    index = 0;
    if (u16(index) < count)
    {
        size_t remaining = count;
        do
        {
            Model* model = reinterpret_cast<ModelEntry*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(intptr_t(loader->entries))))[index].model;
            if (!(model->flags & 2) && (model->flags & 1))
                UnloadModel_140256480(loader, model);
            ++index;
        } while (--remaining != 0);
    }
    g_Materials_14D40B378->methods->Purge(g_Materials_14D40B378);
}
