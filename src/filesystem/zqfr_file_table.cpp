// Filesystem: destroys a file table and releases its tree entries.
#include "tier0/platform.h"

namespace
{
struct Allocator
{
    virtual void Reserved0() = 0;
    virtual void Reserved1() = 0;
    virtual void Reserved2() = 0;
    virtual void Reserved3() = 0;
    virtual void Reserved4() = 0;
    virtual void Free(void*) = 0;
};

static Allocator* allocator;
extern "C" Allocator* CreateGlobalMemAlloc();
extern "C" const void* g_FileTable_141357E60[];
extern "C" const void* g_BaseTable_141324A78[];

struct Memory
{
    void* data;
    s64 capacity;
    s64 growSize;

    FORCEINLINE void Purge()
    {
        if (growSize >= 0)
        {
            if (data)
            {
                if (!allocator)
                    allocator = CreateGlobalMemAlloc();
                allocator->Free(data);
                data = nullptr;
            }
            capacity = 0;
        }
    }
};

struct Vector
{
    Memory storage;
    int count;

    FORCEINLINE void Purge()
    {
        count = 0;
        storage.Purge();
    }

    FORCEINLINE void Destroy()
    {
        Purge();
        storage.Purge();
    }
};

struct Tree
{
    void* compare;
    Memory storage;
    int root, count, firstFree, last;
    void* elements;
};

struct FileTable
{
    const void** methods;
    u8 reserved[0x40];
    Tree entries;
    Vector lists[3];
    Tree index;
    u8 padding[8];
    Vector extra;
    Memory scratch;
};

extern "C" void TreeRemoveAll_1403A6B50(Tree*);
extern "C" void TreePurge_1403A6990(Tree*);
}

// @decomp va=0x1403a3580 symbol=FileTable_Destroy status=cleaned subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void FileTable_Destroy(FileTable* self)
{
    self->methods = g_FileTable_141357E60;
    self->lists[0].Purge();
    self->lists[1].Purge();
    self->lists[2].Purge();
    self->scratch.Purge();
    self->extra.Destroy();

    Tree& index = self->index;
    TreeRemoveAll_1403A6B50(&index);
    index.firstFree = -1;
    index.storage.Purge();
    index.last = -1;
    index.storage.Purge();

    self->lists[2].Destroy();
    self->lists[1].Destroy();
    self->lists[0].Destroy();
    TreePurge_1403A6990(&self->entries);
    self->entries.storage.Purge();
    self->methods = g_BaseTable_141324A78;
}
