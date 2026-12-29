#include "tier0/platform.h"
#include <string.h>

namespace
{
struct Model;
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

// @decomp va=0x14033da20 symbol=InitializeChildModelList_14033DA20 status=matched name=sub_14033da20 subsys=network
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

// @decomp va=0x14033dac0 symbol=GetChildModel_14033DAC0 status=matched name=sub_14033dac0 subsys=network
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


