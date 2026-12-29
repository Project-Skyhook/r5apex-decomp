// Source Engine: CBik asset lookup and removal by case-insensitive stripped filename.

#include "tier0/platform.h"
#include <string.h>
#include <intrin.h>

struct MovieAsset
{
    char *path;
    s64 capacity, grow, length;
    void *data;
    byte pad[80];
};

struct AssetList
{
    MovieAsset *assets;
    s64 capacity, grow;
    int count;
};

struct MovieLibrary
{
    byte pad[0x68];
    AssetList list;
};

extern "C" void Grow_1401C8320(MovieAsset *, s64);
extern "C" int Compare_140466D30(const char *, const char *);
extern "C" void Remove_1402B2FB0(AssetList *, int);

static FORCEINLINE const char *FileName(const char *path)
{
    if (!path || !*path)
        return path;

    const char *name = path + strlen(path) - 1;
    while (name > path && name[-1] != '\\' && name[-1] != '/')
        --name;
    return name;
}

static FORCEINLINE const char *GetPath(MovieAsset &asset)
{
    if (!asset.length)
    {
        asset.length = 1;
        _ReadWriteBarrier();
        if (asset.capacity < 1)
        {
            Grow_1401C8320(&asset, 1 - asset.capacity);
            if (asset.capacity < 1)
                asset.length = asset.capacity;
        }
        asset.path[0] = 0;
    }
    return asset.path;
}

// @decomp va=0x1402b2600 symbol=CBik_FindAsset_1402B2600 status=cleaned name=CBik::FindAsset subsys=engine_core
extern "C" DECOMP_NOINLINE void * CBik_FindAsset_1402B2600(MovieLibrary *self, const char *path)
{
    const char *name = FileName(path);
    for (int i = 0; i < self->list.count; ++i)
    {
        if (!Compare_140466D30(GetPath(self->list.assets[i]), name))
            return self->list.assets[i].data;
    }
    return nullptr;
}

// @decomp va=0x1402b2710 symbol=CBik_RemoveAsset_1402B2710 status=cleaned name=CBik::RemoveAsset subsys=engine_core
extern "C" DECOMP_NOINLINE void CBik_RemoveAsset_1402B2710(MovieLibrary *self, const char *path)
{
    const char *name = FileName(path);
    for (int i = 0; i < self->list.count; ++i)
    {
        if (!Compare_140466D30(GetPath(self->list.assets[i]), name))
        {
            Remove_1402B2FB0(&self->list, i);
            return;
        }
    }
}
