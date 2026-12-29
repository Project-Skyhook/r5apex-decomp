// Source Engine: Releases child model groups referenced by a cache entry.
#include "tier0/platform.h"

namespace
{
struct Group
{
    u16 handle;
    u8 reserved[0xee];
};
struct Model
{
    int first;
    u8 pad[0x64];
    Group* groups;
    u8 reserved[0x10];
    int count;
    u8 tail[0x84];
};
static_assert(sizeof(Model) == 0x108, "Model size");
struct Entry
{
    u8 reserved[0x38];
    Model* model;
};
struct Slot
{
    u8 reserved[0x10];
    Entry* entry;
};
struct Cache
{
    u8 reserved[0x10];
    Slot* slots;
};
}

extern "C" void DestroyModel_1401E6790(Model*);
extern "C" void SizedDelete_14117FCF0(void*, size_t);
extern "C" void ReleaseHandle_1401E6310(Cache*, u16);

// @decomp va=0x1401e66c0 symbol=ModelCache_ReleaseGroups_1401E66C0 status=cleaned name=ModelCache_ReleaseGroups subsys=engine_core
extern "C" DECOMP_NOINLINE void ModelCache_ReleaseGroups_1401E66C0(Cache* cache, Entry* entry)
{
    if (!entry || !entry->model)
        return;
    int count = entry->model->count;
    for (int i = entry->model->first; i < count; ++i)
    {
        u16 handle = entry->model->groups[i].handle;
        ModelCache_ReleaseGroups_1401E66C0(cache, cache->slots[handle].entry);
        ReleaseHandle_1401E6310(cache, handle);
    }

    if (Model* model = entry->model)
    {
        DestroyModel_1401E6790(model);
        SizedDelete_14117FCF0(model, sizeof(Model));
    }
    entry->model = nullptr;
}
