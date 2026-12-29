// Source Engine networksystem: InitializeChildModelList, GetChildModel, and GetModelGroupEntry implementations.
#include "tier0/platform.h"
#include <string.h>

namespace
{
struct Model { byte reserved[0x14c]; int entryOffset; };
struct ChildModel
{
    u16 handle;
    byte reserved[0xee];
};

struct Group
{
    byte reserved[0x68];
    const ChildModel* children;
    byte pad[0x10];
    int count;
    byte entryPadding[0x44];
    struct Entry { int child; int index; }* entries;
};

struct ChildCache
{
    Model** models;
    size_t capacity;
    size_t growSize;
    int count;
};

struct ModelList
{
    byte reserved[8];
    Model* fallback;
    Group* group;
    ChildCache cache;
    int generation;
    const int* currentGeneration;
};

struct ModelCache
{
    struct Methods
    {
        void* reserved[13];
        Model* (*GetModel)(ModelCache*, u16, int);
    }* methods;
};

extern "C" void InsertModels_140226BF0(ChildCache*, int, int);
extern "C" ModelCache* g_ModelCache_14D40B328;
extern "C" int g_BadModelIndexCount;
}

// @decomp va=0x14033da20 symbol=InitializeChildModelList_14033DA20 status=cleaned name=InitializeChildModelList subsys=network
extern "C" DECOMP_NOINLINE Group* InitializeChildModelList_14033DA20(ModelList* list, Group* group)
{
    if (group)
    {
        list->group = group;
        const int count = group->count;
        list->cache.count = 0;
        InsertModels_140226BF0(&list->cache, 0, count);
        for (int i = 0; i < list->cache.count; ++i)
            list->cache.models[i] = nullptr;
        return group;
    }

    list->group = nullptr;
    return nullptr;
}

// @decomp va=0x14033dac0 symbol=GetChildModel_14033DAC0 status=cleaned name=GetChildModel subsys=network
extern "C" DECOMP_NOINLINE Model* GetChildModel_14033DAC0(ModelList* list, int i)
{
    if (list->generation != *list->currentGeneration)
    {
        memset(list->cache.models, 0, static_cast<size_t>(list->cache.count) * sizeof(Model*));
        list->generation = *list->currentGeneration;
    }

    if (i < 0 || i >= list->cache.count)
    {
        if (g_BadModelIndexCount < 5)
            ++g_BadModelIndexCount;
        return list->fallback;
    }

    Model* model = list->cache.models[i];
    if (!model)
    {
        const u16 handle = list->group->children[i].handle;
        auto* cache = g_ModelCache_14D40B328;
        model = cache->methods->GetModel(cache, handle, 0);
        list->cache.models[i] = model;
    }
    return model;
}



// @decomp va=0x14033e180 symbol=GetModelGroupEntry_14033E180 status=cleaned name=GetModelGroupEntry subsys=network
extern "C" DECOMP_NOINLINE byte* GetModelGroupEntry_14033E180(ModelList* list, int index)
{
    if (!list->group)
    {
        auto* model = list->fallback;
        return reinterpret_cast<byte*>(model) + model->entryOffset + static_cast<ptrdiff_t>(index) * 16;
    }
    auto* model = GetChildModel_14033DAC0(list, list->group->entries[index].child);
    const int entryOffset = model->entryOffset;
    const int entryIndex = list->group->entries[index].index;
    return reinterpret_cast<byte*>(model) + static_cast<ptrdiff_t>(entryIndex) * 16 + entryOffset;
}
