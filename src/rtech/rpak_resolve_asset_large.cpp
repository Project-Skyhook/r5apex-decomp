// RPak asset relation processing and dependency resolution routine
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct PakFile
{
    u8 pad[0x580];
    u32* loadedAssetIndices;
};

struct PakAsset
{
    u64 guid;
};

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
extern "C" void ProcessRelations_14043CCA0(PakFile*, PakAsset*, u32, u32);
extern "C" void PublishAsset_14043D0B0(Binding*, u64, LoadedAsset*, void*, void*);
extern "C" void ResolveDependencies_14043CDF0(PakFile*, PakAsset*);
}

// @decomp va=0x14043d150 symbol=Pak_ResolveAsset_14043D150 status=cleaned name=Pak_ProcessAssetRelationsAndResolveDependencies subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void Pak_ResolveAsset_14043D150(PakFile* pak, PakAsset* asset, u32 index, u32 binding)
{
    ProcessRelations_14043CCA0(pak, asset, index, binding);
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
