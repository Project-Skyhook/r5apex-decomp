// Source Engine filesystem: CZipPackFile preload setup and initialization.
#include <intrin.h>
#include "tier0/platform.h"

namespace ZipPreload {
struct Header {
    u32 version, fileCount, entryCount, alignment;
};
struct Entry { u32 offset, length; };

struct Allocator {
    virtual void Reserved() = 0;
    virtual void* Allocate(size_t bytes) = 0;
};
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();

struct ZipPack {
    struct Methods {
        void* reserved[5];
        s64 (*read)(ZipPack*, int, void*, s64, u64, u64);
    }* methods;
    int references;
    alignas(8) u8 lock[0x38 - 0x10];
    u16 symbol;
    u64 position;
    u64 metadata[4];
    bool active;
    u32 state[3];
    u64 start;
    int index;
    u8 reserved[0x3c];
    char name[16];
    u64 end;
    void* owner;
    u64 files[3];
    u32 count;
    u64 table;
    bool ready;
    u64 preloadOffset;
    u32 preloadSize;
    Header* header;
    u16* remap;
    Entry* entries;
    u8* data;
    u32 flags;
    u32 length;
    u8 extra[0xa8];
    u8* mapped;
};
}
using namespace ZipPreload;

// @decomp va=0x140380fa0 symbol=ZipPack_SetupPreload_380FA0 status=cleaned name=CZipPackFile::SetupPreload subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void ZipPack_SetupPreload_380FA0(ZipPack* pack)
{
    if (pack->header || !pack->preloadSize)
        return;
    Header* header;
    if (pack->mapped)
        header = reinterpret_cast<Header*>(pack->mapped + pack->preloadOffset);
    else
    {
        size_t bytes = pack->preloadSize;
        if (!g_Allocator_14D40B538)
            g_Allocator_14D40B538 = CreateAllocator_140462930();
        header = static_cast<Header*>(g_Allocator_14D40B538->Allocate(bytes));
        if (!header)
            return;
        pack->methods->read(pack, -1, header, -1, pack->preloadSize, pack->preloadOffset);
    }
    pack->header = header;
    pack->entries = reinterpret_cast<Entry*>(header + 1);
    pack->remap = reinterpret_cast<u16*>(pack->entries + header->entryCount);
    pack->data = reinterpret_cast<u8*>(pack->remap + header->fileCount);
}

extern "C" ZipPack::Methods g_BasePackMethods_141355F40;
extern "C" ZipPack::Methods g_ZipPackMethods_141356038;
extern "C" int (*InitLock_1412969B8)(void*, unsigned);
extern "C" void InitIndex_140480680(void*);

// @decomp va=0x1403819c0 symbol=ZipPack_Init_3819C0 status=cleaned name=ZipPack_Init subsys=files_and_rpak
extern "C" DECOMP_NOINLINE ZipPack* ZipPack_Init_3819C0(ZipPack* pack, void* owner)
{
    pack->methods = &g_BasePackMethods_141355F40;
    pack->references = 1;
    InitLock_1412969B8(pack->lock, 4000);
    pack->symbol = 0xffff;
    pack->metadata[0] = 0;
    pack->metadata[1] = 0;
    pack->metadata[2] = 0;
    pack->metadata[3] = 0;
    pack->index = -1;
    pack->name[0] = 0;
    pack->end = 0;
    pack->start = 0;
    pack->owner = nullptr;
    pack->position = 0;
    pack->active = false;
    pack->state[0] = 0;
    pack->state[1] = 0;
    pack->state[2] = 0;
    pack->methods = &g_ZipPackMethods_141356038;
    pack->files[0] = 0;
    pack->files[1] = 0;
    pack->files[2] = 0;
    pack->count = 0;
    pack->table = 0;
    pack->ready = false;
    // Keep the flag update after the table initialization.
    auto* initialized = reinterpret_cast<ZipPack*>(
        _mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<s64>(pack))));
    initialized->flags &= ~3u;
    InitIndex_140480680(pack->extra);
    pack->owner = owner;
    pack->entries = nullptr;
    pack->data = nullptr;
    pack->header = nullptr;
    pack->remap = nullptr;
    pack->preloadOffset = 0;
    pack->preloadSize = 0;
    pack->length = 0;
    pack->mapped = nullptr;
    return pack;
}
