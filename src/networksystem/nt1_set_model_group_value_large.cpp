// Source Engine networksystem: SetModelGroupValue implementation.
#include "tier0/platform.h"

namespace
{
struct Model;
struct ChildModel
{
    u16 handle;
    byte reserved[0xee];
};

struct ModelGroup
{
    int firstChild;
    byte reserved[0x64];
    const ChildModel* children;
    byte pad[0x10];
    int childCount;
};

struct ModelCache
{
    struct Methods
    {
        void* reserved[13];
        Model* (*GetModel)(ModelCache*, u16, int);
        void* pad[24];
        ModelGroup* (*GetGroup)(ModelCache*, Model*, u16);
    }* methods;
};

struct Model
{
    byte reserved[0xc8];
    int value;
    byte pad[0x8c];
    int hasGroup;
    byte pad2[4];
    u16 group;
};

extern "C" ModelCache* g_ModelCache_14D40B328;
}

// @decomp va=0x14033d790 symbol=SetModelGroupValue_14033D790 status=cleaned name=SetModelGroupValue subsys=network
extern "C" DECOMP_NOINLINE void SetModelGroupValue_14033D790(Model* model, int value)
{
    const int hasGroup = model->hasGroup;
    model->value = value;
    if (!hasGroup)
        return;

    auto* cache = g_ModelCache_14D40B328;
    const auto* group = cache->methods->GetGroup(cache, model, model->group);
    for (int i = group->firstChild; i < group->childCount; ++i)
    {
        const u16 handle = group->children[i].handle;
        auto* cache = g_ModelCache_14D40B328;
        SetModelGroupValue_14033D790(cache->methods->GetModel(cache, handle, 0), value);
    }
}
