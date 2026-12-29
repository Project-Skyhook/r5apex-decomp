#include "tier0/platform.h"
#include <intrin.h>

namespace
{
static FORCEINLINE u64 ByteOffset(u64 value)
{
    u64 result;
    _addcarry_u64(0, value, 0, &result);
    return result;
}

struct Record
{
    u16 symbol;
    int length;
    void* data;
    u64 offset;
    int type;
    u64 user;
    u64 owner;
};

struct Node
{
    int left;
    int right;
    int parent;
    int color;
    Record record;
};

struct Directory
{
    bool (*less)(const Record*, const Record*);
    Node* nodes;
    byte reserved[16];
    int root;
    int count;
    int firstFree;
};

struct Zip
{
    byte reserved[16];
    Directory directory;
};

union Lock
{
    struct
    {
        volatile long state;
        u32 owner;
    };
    volatile u64 word;
};

struct Symbols
{
    byte reserved[0x60];
    Lock lock;
};

struct Allocator
{
    struct Methods
    {
        void* reserved[5];
        void (*Free)(Allocator*, void*);
    }* methods;
};
}

extern "C" void InitSymbol_14047FE40(u16*, const char*);
extern "C" const char g_EmptyPath_141324120[];
extern "C" void GlobalTable47f_InitOnce_w6e();
extern "C" Symbols* g_Symbols_14D40E7D0;
extern "C" u32 (*CurrentThreadId_141296978)();
extern "C" void LockSlow_1404630A0(Lock*);
extern "C" void FindSymbol_140480280(void*, u16*, const char*);
extern "C" int ZipTree_Find_392850(Directory*, const Record*);
extern "C" Record* FileRecord_Copy_38F480(Record*, const Record*);
extern "C" void ZipTree_Unlink_140392D20(Directory*, int);
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc();

namespace
{
FORCEINLINE void Release(Record& record)
{
    void* data = record.data;
    if (data)
    {
        Allocator* allocator = g_Allocator_14D40B538;
        if (!allocator)
        {
            allocator = CreateGlobalMemAlloc();
            data = record.data;
            g_Allocator_14D40B538 = allocator;
        }
        allocator->methods->Free(allocator, data);
    }
}
}

// @decomp va=0x1403911e0 symbol=Zip_RemoveFile_1403911E0 status=cleaned name=Zip_RemoveFile subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void Zip_RemoveFile_1403911E0(Zip* zip, const char* name)
{
    Record key;
    key.symbol = 0xffff;
    InitSymbol_14047FE40(&key.symbol, g_EmptyPath_141324120);
    key.length = 0;
    key.data = nullptr;
    key.offset = 0;
    key.type = 0;
    key.user = 0;
    key.owner = 0;

    GlobalTable47f_InitOnce_w6e();
    Symbols* symbols = g_Symbols_14D40E7D0;
    Lock& lock = symbols->lock;
    if (!(lock.state & 0x10000) && _InterlockedCompareExchange(&lock.state, 0x10000, 0) == 0)
        lock.owner = CurrentThreadId_141296978();
    else
        LockSlow_1404630A0(&lock);
    u16 symbol;
    FindSymbol_140480280(symbols, &symbol, name);
    u16 value = symbol;
    lock.word = 0;
    key.symbol = value;

    Directory& tree = zip->directory;
    int index = ZipTree_Find_392850(&tree, &key);
    if (index != -1)
    {
        Record copy;
        FileRecord_Copy_38F480(&copy, &tree.nodes[index].record);
        index = ZipTree_Find_392850(&tree, &copy);
        if (index != -1)
        {
            ZipTree_Unlink_140392D20(&tree, index);
            const u64 nodes = reinterpret_cast<u64>(tree.nodes);
            const u64 offset = ByteOffset(s64(index) * sizeof(Node));
            void* data = reinterpret_cast<Node*>(ByteOffset(nodes) + offset)->record.data;
            if (data)
            {
                Allocator* allocator = g_Allocator_14D40B538;
                if (!allocator)
                {
                    allocator = CreateGlobalMemAlloc();
                    data = reinterpret_cast<Node*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(nodes)) + offset)->record.data;
                    g_Allocator_14D40B538 = allocator;
                }
                allocator->methods->Free(allocator, data);
            }
            byte* current = reinterpret_cast<byte*>(tree.nodes);
            reinterpret_cast<Node*>(current + offset)->left = index;
            reinterpret_cast<Node*>(reinterpret_cast<byte*>(tree.nodes) + offset)->right = tree.firstFree;
            --tree.count;
            tree.firstFree = index;
        }
        Release(copy);
    }
    Release(key);
}
