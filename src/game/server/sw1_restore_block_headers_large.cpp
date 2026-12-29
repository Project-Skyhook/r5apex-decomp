// Server CSaveRestoreBlockSet helper: restore block headers.
// @decomp-flags /GA
// @decomp-remove-flags /GT
#include "tier0/platform.h"
#include <intrin.h>
#include <cstring>

namespace
{
struct Restore
{
    struct Methods
    {
        int (*Position)(Restore*);
        void (*Seek)(Restore*, int);
        void* reserved[13];
        void (*ReadInt)(Restore*, int*, int, int);
    }* methods;
};

struct Handler
{
    struct Methods
    {
        const char* (*Name)(Handler*);
        void* reserved[5];
        void (*ReadHeaders)(Handler*, Restore*);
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

struct RestoreContext
{
    List<Block>* blocks;
    void* owner;
    void* field;
};

struct FieldOps;
struct Methods
{
    void* reserved;
    void (*Read)(FieldOps*, RestoreContext*, Restore*);
};

extern "C" Methods g_Methods_1414F5038;
struct FieldOps
{
    Methods* methods;
    FieldOps() { _ReadWriteBarrier(); methods = &g_Methods_1414F5038; }
};

}

// @decomp va=0x140c11ce0 symbol=RestoreBlockHeaders_140C11CE0 status=cleaned name=CSaveRestoreBlockSet::vfunc_6 subsys=server_and_world
extern "C" DECOMP_NOINLINE void RestoreBlockHeaders_140C11CE0(BlockSet* set, Restore* restore)
{
    int base = restore->methods->Position(restore);
    int* header = &set->headerSize;
    restore->methods->ReadInt(restore, header, 1, 0);
    restore->methods->ReadInt(restore, &set->bodySize, 1, 0);

    {
        static FieldOps operations;
        RestoreContext context = {&set->blocks, nullptr, nullptr};
        operations.methods->Read(&operations, &context, restore);
    }
    for (int i = 0; i < set->handlers.size; ++i)
    {
        Handler* handler = set->handlers.data[i];
        const char* name = handler->methods->Name(handler);
        for (int j = 0; j < set->blocks.size; ++j)
        {
            if (std::strcmp(set->blocks.data[j].name, name) == 0)
            {
                int offset = set->blocks.data[j].headerOffset;
                if (offset != -1)
                {
                    restore->methods->Seek(restore, base + offset);
                    handler = set->handlers.data[i];
                    handler->methods->ReadHeaders(handler, restore);
                }
                break;
            }
        }
    }
    restore->methods->Seek(restore, base + *header);
}
