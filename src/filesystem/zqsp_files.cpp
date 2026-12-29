// @decomp-flags /volatile:iso
#include "tier0/platform.h"
#include <string.h>
#include <intrin.h>

namespace BaseFileSystem
{
struct CommandLine
{
    struct VTable
    {
        void* reserved[11];
        int (*FindParm)(CommandLine*, const char*);
    }* table;
};
struct Option
{
    struct VTable
    {
        void* reserved[16];
        void (*SetValue)(Option*, int);
    }* table;
};
struct Buffer
{
    __m128i storage;
    u64 size;
    int count;
};
struct Lock
{
    byte critical[40];
    u32 owner;
    u16 recursion;
    byte active;
};
struct FileSystem
{
    void* table;
    void* secondary;
    Buffer paths, files;
    Lock pathsLock;
    Buffer packages, mounts;
    __m128i slots;
    u64 capacity;
    int invalid, index, head;
    void* tree;
    Buffer pending;
    Lock pendingLock;
    Buffer cache;
    void* request;
    bool enabled;
    u32 reserved;
    struct Statistics
    {
        u32 state, flags;
        u64 values[2];
        u32 used, reserved;
    } stats;
    Lock cacheLock;
    Buffer handles;
    u32 serial;
    void* context;
    byte indexData[0xa8];
    void* queue;
    __m128i counters;
    int error;
    void (*callback)();
    __m128i work;
    u64 position;
    int last, count;
    s64 end;
    void* next;
};
static_assert(offsetof(FileSystem, indexData) == 0x1f0, "index offset");
extern "C" FileSystem Base_1635A3C90;
extern "C" FileSystem* Current_14D40B390;
extern "C" byte Table_1413560A0[], Secondary_141355FA8[];
extern "C" void InitIndex_140480680(void*);
extern "C" void Callback_1401B3420();
extern "C" __declspec(dllimport) int InitializeCriticalSectionAndSpinCount(void*, u32);
extern "C" CommandLine Command_141F07600;
extern "C" bool Ready_167208B0D;
extern "C" Option* Report_141876898;

static FORCEINLINE void InitBuffer(Buffer& b, __m128i zero)
{
    b.storage = zero;
    b.size = 0;
    b.count = 0;
}
static FORCEINLINE void InitLock(Lock& lock)
{
    InitializeCriticalSectionAndSpinCount(lock.critical, 4000);
    lock.recursion = 0;
    lock.owner = 0;
    lock.active = 0;
}
}
using namespace BaseFileSystem;

// @decomp va=0x14037e2f0 symbol=InitBaseFileSystem status=cleaned name=sub_14037e2f0 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE FileSystem* InitBaseFileSystem()
{
    FileSystem& fs = Base_1635A3C90;
    fs.table = Table_1413560A0;
    fs.secondary = Secondary_141355FA8;
    __m128i pathZero = _mm_xor_si128(fs.paths.storage, fs.paths.storage);
    InitBuffer(fs.paths, pathZero);
    InitBuffer(fs.files, pathZero);

    InitLock(fs.pathsLock);
    __m128i packageZero = _mm_xor_si128(fs.packages.storage, fs.packages.storage);
    InitBuffer(fs.packages, packageZero);
    InitBuffer(fs.mounts, packageZero);
    fs.slots = packageZero;
    fs.capacity = 0;
    fs.head = 0xffff0000;
    fs.invalid = -1;
    fs.index = 0xffff;
    fs.tree = nullptr;
    InitBuffer(fs.pending, packageZero);

    InitializeCriticalSectionAndSpinCount(fs.pendingLock.critical, 4000);
    _WriteBarrier();
    fs.cache.size = 0;
    fs.cache.count = 0;
    fs.cache.storage = _mm_xor_si128(fs.cache.storage, fs.cache.storage);
    *reinterpret_cast<volatile u32*>(&fs.stats.state) = 0;
    fs.stats.flags = 0;
    fs.stats.values[0] = 0;
    *reinterpret_cast<volatile u64*>(&fs.stats.values[1]) = 0;
    fs.stats.used = 0;

    InitLock(fs.cacheLock);
    __m128i handleZero = _mm_xor_si128(fs.handles.storage, fs.handles.storage);
    InitBuffer(fs.handles, handleZero);
    InitIndex_140480680(fs.indexData);
    fs.queue = nullptr;
    fs.error = 0;
    fs.callback = Callback_1401B3420;
    memset(&fs.stats, 0, sizeof(fs.stats));
    fs.counters = _mm_xor_si128(fs.counters, fs.counters);
    fs.work = _mm_xor_si128(fs.work, fs.work);
    fs.position = 0;
    fs.last = -1;
    fs.count = 0;
    *reinterpret_cast<volatile s64*>(&fs.end) = -1;
    fs.next = nullptr;

    Current_14D40B390 = &fs;
    fs.serial = 1;
    fs.context = nullptr;
    fs.request = nullptr;
    _ReadBarrier();
    fs.enabled = false;
    fs.pendingLock.owner = 0;

    if (Ready_167208B0D && Command_141F07600.table->FindParm(&Command_141F07600, "-reportbadopen"))
        Report_141876898->table->SetValue(Report_141876898, 1);
    return &fs;
}
