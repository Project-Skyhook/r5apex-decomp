// Filesystem: tears down a directory find iterator and frees its lists.
#include "tier0/platform.h"
#include <intrin.h>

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
    byte nodes[24];
};

struct FindIterator
{
    byte reserved[0x148];
    Vector filenames;
    byte handle[8];
    Vector visited;
    byte symbol[8];
    Tree records;
    Vector pending;
    Vector loaded;
};
extern "C" void DestroyElements_14038D200(Vector*);
extern "C" void TreeFreeValues_140224560(Tree*);
extern "C" void PurgeTree_140224700(Tree*);
}

// @decomp va=0x14038a090 symbol=DestroyFindIterator_14038A090 status=cleaned name=DestroyFindIterator subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void DestroyFindIterator_14038A090(FindIterator* state)
{
    DestroyElements_14038D200(&state->loaded);
    state->loaded.Purge();
    state->loaded.storage.Purge();
    DestroyElements_14038D200(&state->pending);
    state->pending.Purge();
    state->pending.storage.Purge();
    Tree* records = &state->records;
    TreeFreeValues_140224560(records);
    PurgeTree_140224700(records);
    PurgeTree_140224700(records);
    records->storage.Purge();
    state->visited.Purge();
    state->visited.storage.Purge();
    state->filenames.Purge();
    state->filenames.storage.Purge();
}
