// Source Engine filesystem: Pack_OpenByIndex implementation.
#include <intrin.h>
#include "tier0/platform.h"

namespace PakDirectory {
#pragma pack(push, 1)
struct Chunk {
    u16 archive;
    u8 flags[6];
    u64 offset;
    u64 compressedSize;
    u64 size;
};
struct DirectoryEntry {
    u32 crc;
    u16 preloadSize;
    Chunk chunks[1];
};
#pragma pack(pop)

struct File {
    const char* pathParts[3];
    DirectoryEntry* entry;
    u8 reserved[32];
    u8 flags;
    u8 extra[15];
};
struct Pack {
    u8 pad[0x248];
    File* files;
};

struct ReadState {
    int archive;
    u64 offset;
    u64 size;
    u64 position;
    const u8* preload;
    u16 preloadSize;
    u32 index;
    Pack* pack;
    DirectoryEntry* entry;
    bool active;
};
static_assert(sizeof(File) == 80, "VPK directory index stride");
}
using namespace PakDirectory;

// @decomp va=0x140395370 symbol=Pack_OpenByIndex_395370 status=cleaned name=Pack_OpenByIndex subsys=files_and_rpak
extern "C" DECOMP_NOINLINE ReadState* Pack_OpenByIndex_395370(Pack* pack, ReadState* state, u32 index)
{
    state->archive = -1;
    state->active = false;
    File& file = pack->files[index];
    _ReadWriteBarrier();
    DirectoryEntry* entry = file.entry;
    if (entry && (file.flags & 1))
    {
        // The archive list ends with a 16-bit terminator before the preload bytes.
        Chunk* chunks = entry->chunks;
        const u16 first = chunks->archive;
        state->offset = entry->chunks[0].offset;
        state->index = index;
        state->archive = first;
        u64 size = 0;
        Chunk* chunk = chunks;
        if (first != 0xffff)
        {
            do { size += chunk->size; } while ((++chunk)->archive != 0xffff);
        }
        const u16 preloadBytes = entry->preloadSize;
        state->size = size;
        state->position = 0;
        const u8* preload = nullptr;
        if (preloadBytes)
        {
            while (chunks->archive != 0xffff)
                ++chunks;
            preload = reinterpret_cast<const u8*>(chunks) + 2;
        }
        state->preloadSize = preloadBytes;
        state->preload = preload;
        state->entry = entry;
        state->pack = pack;
    }
    else
    {
        state->archive = -1;
        state->pack = nullptr;
    }
    return state;
}
