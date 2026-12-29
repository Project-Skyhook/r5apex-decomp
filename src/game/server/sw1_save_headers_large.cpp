// Server CSaveRestoreBlockSet helper: write block headers.
// @decomp-flags /GA
// @decomp-remove-flags /GT
#include "tier0/platform.h"
#include <intrin.h>
#include <cstring>

namespace
{
struct Save
{
    struct Methods
    {
        void* slots[2];
        int (*Position)(Save*);
        void (*Seek)(Save*, int);
        void* reserved[8];
        void (*WriteInt)(Save*, int*, int);
    }* methods;
};

struct Handler
{
    struct Methods
    {
        const char* (*Name)(Handler*);
        void* reserved[2];
        void (*WriteHeaders)(Handler*, Save*);
    }* methods;
};

struct Block
{
    char name[32];
    int headerOffset;
    int bodyOffset;
};

template<class T>
struct List
{
    T* data;
    s64 capacity;
    s64 grow;
    int size;
};

struct BlockSet
{
    byte pad[0x28];
    List<Handler*> handlers;
    int headerSize;
    int bodySize;
    List<Block> blocks;
};

struct SaveContext
{
    List<Block>* blocks;
    void* owner;
    void* field;
};

struct FieldOps;
struct Methods
{
    void (*Write)(FieldOps*, SaveContext*, Save*);
};

extern "C" Methods g_Methods_1414F5038;
struct FieldOps
{
    Methods* methods;
    FieldOps() { _ReadWriteBarrier(); methods = &g_Methods_1414F5038; }
};

}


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

static Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();
extern "C" void Resize_140C8F810(List<Block>*, int, int);
extern "C" void* Clear_14119FFD0(void*, int, size_t);

static FORCEINLINE void Purge(List<Block>& blocks)
{
    if (blocks.grow >= 0)
    {
        if (blocks.data)
        {
            if (!g_Allocator_14D40B538)
                g_Allocator_14D40B538 = CreateAllocator_140462930();
            g_Allocator_14D40B538->Free(blocks.data);
            blocks.data = nullptr;
        }
        blocks.capacity = 0;
    }
}

static FORCEINLINE void Write(Save* save, List<Block>& blocks)
{
    static FieldOps operations;
    SaveContext context = {&blocks, nullptr, nullptr};
    operations.methods->Write(&operations, &context, save);
}
}

// @decomp va=0x140c11930 symbol=WriteBlockHeaders_140C11930 status=cleaned name=CSaveRestoreBlockSet::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void WriteBlockHeaders_140C11930(BlockSet* set, Save* save)
{
    int base = save->methods->Position(save);
    int placeholder = -1;
    List<Block> temp;
    temp.data = nullptr;
    temp.capacity = 0;
    temp.grow = 0;
    temp.size = 0;
    Resize_140C8F810(&temp, 0, set->blocks.size);
    Clear_14119FFD0(temp.data, 0xff, temp.size * sizeof(Block));
    save->methods->WriteInt(save, &placeholder, 1);
    save->methods->WriteInt(save, &placeholder, 1);
    Write(save, temp);
    for (int i = 0; i < set->handlers.size; ++i)
    {
        Block& block = set->blocks.data[i];
        block.headerOffset = save->methods->Position(save) - base;
        Handler* handler = set->handlers.data[i];
        handler->methods->WriteHeaders(handler, save);
    }
    set->headerSize = save->methods->Position(save) - base;
    int end = save->methods->Position(save);
    save->methods->Seek(save, base);
    save->methods->WriteInt(save, &set->headerSize, 1);
    save->methods->WriteInt(save, &set->bodySize, 1);
    Write(save, set->blocks);
    save->methods->Seek(save, end);
    temp.size = 0;
    Purge(temp);
    Purge(temp);
}
