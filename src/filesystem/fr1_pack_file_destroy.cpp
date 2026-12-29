// Source Engine filesystem: DestroyPack implementation.
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Allocator
{
    struct Methods
    {
        void* slots[5];
        void (*Free)(Allocator*, void*);
    }* methods;
};

struct PackFile;
struct FileSystem
{
    struct Methods
    {
        void* slots[110];
        void (*Close)(FileSystem*, void*);
    }* methods;
    byte reserved[0x138];
    PackFile** packs;
    size_t capacity;
    ptrdiff_t growth;
    int count;
};

struct PackFile
{
    const void* methods;
    byte reserved08[8];
    byte mutex[0x38];
    void* records;
    size_t capacity;
    ptrdiff_t growth;
    size_t count;
    byte reserved68[0xc];
    int openFiles;
    void* file;
    byte reserved80[0x58];
    FileSystem* fs;
};

extern "C" const void* g_PackVTable_141355F40[];
extern "C" const void* g_BaseVTable_141324D00[];
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* InitAllocator_140462930();
extern "C" void Warning_140464C60(const char*, ...);
extern "C" void MoveMemory_14119E100(void*, const void*, size_t);
extern "C" __declspec(dllimport) void DeleteCriticalSection(void*);
}

// @decomp va=0x14037e130 symbol=DestroyPack_14037E130 status=cleaned name=DestroyPack subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void DestroyPack_14037E130(PackFile* pack)
{
    pack->methods = g_PackVTable_141355F40;
    if (pack->openFiles)
        Warning_140464C60("Closing pack file with %d open files!\n", pack->openFiles);
    if (pack->file)
    {
        pack->fs->methods->Close(pack->fs, pack->file);
        pack->file = nullptr;
    }

    FileSystem* fs = pack->fs;
    int count = fs->count;
    int index = 0;
    if (count > 0)
    {
        auto* items = fs->packs;
        auto* current = items;
        do
        {
            if (*current == pack)
                goto found;
            ++index;
            ++current;
        } while (index < count);
        goto release;
found:
        if (index != -1)
        {
            ptrdiff_t remaining = static_cast<ptrdiff_t>(count - index - 1);
            if (remaining > 0)
            {
                MoveMemory_14119E100(items + index, items + (index + 1), remaining * sizeof(*items));
                count = fs->count;
            }
            fs->count = count - 1;
        }
    }

release:
    pack->count = 0;
    if (pack->growth >= 0)
    {
        void* allocation = pack->records;
        if (allocation)
        {
            Allocator* allocator = g_Allocator_14D40B538;
            if (!allocator)
            {
                allocator = InitAllocator_140462930();
                allocation = pack->records;
                _ReadWriteBarrier();
                g_Allocator_14D40B538 = allocator;
            }
            allocator->methods->Free(allocator, allocation);
            pack->records = nullptr;
        }
        pack->capacity = 0;
    }
    DeleteCriticalSection(pack->mutex);
    pack->methods = g_BaseVTable_141324D00;
}
