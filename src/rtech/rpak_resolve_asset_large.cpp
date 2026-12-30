// RPak asset relation processing and dependency resolution routine
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct PakAsset;
struct PakFile
{
    u8 pad[0x580];
    u32* loadedAssetIndices;
    byte pad588[0x40];
    PakAsset* assets;
    byte pad5D0[8];
    u32* dependencyIndices;
};

struct PakAsset
{
    u64 guid;
    byte pad08[0x2a];
    s16 pending;
    u32 firstDependent;
    u32 firstRelation;
    u32 dependentCount;
    u32 relationCount;
    byte pad44[8];
    u32 type;
};
static_assert(sizeof(PakAsset) == 80, "Asset size");

struct Binding
{
    byte data[64];
};
struct LoadedAsset
{
    u64 guid;
    u32 index;
    u8 pad[20];
};
struct AssetRecord
{
    void* data;
    u8 pad[16];
};
struct Globals
{
    Binding bindings[64];
    LoadedAsset assets[0x40000];
    AssetRecord records[0x20000];
};

extern "C" Globals g_PakGlobals_16723FB30;
extern "C" void ProcessRelations_14043CCA0(PakFile*, PakAsset*);
extern "C" void PublishAsset_14043D0B0(Binding*, u64, LoadedAsset*, void*, void*);
}

// @decomp va=0x14043cdf0 symbol=ResolveDependencies_14043CDF0 status=cleaned subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void ResolveDependencies_14043CDF0(PakFile* pak, PakAsset* asset)
{
    auto& globals = g_PakGlobals_16723FB30;
    for (size_t i = 0; i != asset->dependentCount; ++i)
    {
        u32 index = pak->dependencyIndices[asset->firstDependent + i];
        auto* child = &pak->assets[index];
        if (_InterlockedExchangeAdd16(&child->pending, -1) == 1)
        {
            u32 binding = ((child->type * 0x01020601u) >> 24) & 63;
            ProcessRelations_14043CCA0(pak, child);
            u32 slot = pak->loadedAssetIndices[index];
            auto* loaded = &globals.assets[slot];
            if (loaded->guid == 2)
            {
                auto* data = globals.records[globals.assets[slot].index].data;
                PublishAsset_14043D0B0(&globals.bindings[binding], child->guid, loaded, data, nullptr);
                u64 guid = child->guid;
                _ReadWriteBarrier();
                loaded->guid = guid;
                ResolveDependencies_14043CDF0(pak, child);
            }
        }
    }
}

// @decomp va=0x14043d150 symbol=Pak_ResolveAsset_14043D150 status=cleaned name=Pak_ProcessAssetRelationsAndResolveDependencies subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void Pak_ResolveAsset_14043D150(PakFile* pak, PakAsset* asset, u32 index, u32 binding)
{
    ProcessRelations_14043CCA0(pak, asset);
    auto& globals = g_PakGlobals_16723FB30;
    u32 slot = pak->loadedAssetIndices[index];
    size_t entryOffset = size_t(slot) * sizeof(LoadedAsset);
    u64 address;
    _addcarry_u64(0, reinterpret_cast<u64>(&globals), entryOffset, &address);
    auto* loaded = reinterpret_cast<LoadedAsset*>(address + sizeof(globals.bindings));
    if (loaded->guid == 2)
    {
        auto* data = globals.records[globals.assets[slot].index].data;
        PublishAsset_14043D0B0(&globals.bindings[binding], asset->guid, loaded, data, nullptr);
        u64 guid = asset->guid;
        _ReadWriteBarrier();
        loaded->guid = guid;
        ResolveDependencies_14043CDF0(pak, asset);
    }
}
