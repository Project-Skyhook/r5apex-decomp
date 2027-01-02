#include "tier0/wide_bits.h"
#include "tier0/pointer_bits.h"
#include <cstring>
#include "tier0/platform.h"

namespace XLogX
{
struct Record
{
    const char* name;
    byte* buffer;
    size_t capacity;
    size_t read, write;
    size_t itemSize;
    int state;
    int mode;
    byte reserved[0x10];
    void* header;
    size_t length;
    void (*update)(void*, size_t, size_t, void*);
    void* context;
    byte* external;
    const char* extension;
    size_t reserved1;
    void* file;
    size_t position;
    size_t sequence;
    size_t total;
    byte storage[8];
    size_t pending;
    char path[260];
};
static_assert(sizeof(Record) == 0x1b8, "File buffer layout");
struct Lock
{
    byte storage[64];
};
extern "C" Record g_Records_14D40BB20[];
extern "C" Lock g_Locks_1641E4480[];
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(Lock*);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(Lock*);
extern "C" void Open_1404682E0(Record*);
extern "C" void Drain_140468940(Record*, int);
extern "C" void WriteHeader_140468230(Record*);
extern "C" __declspec(dllimport) int FlushFileBuffers(void*);
extern "C" __declspec(dllimport) int CloseHandle(void*);

struct Guard
{
    Lock* lock;
    explicit Guard(Record* record) : lock(&g_Locks_1641E4480[record - g_Records_14D40BB20])
    {
        AcquireSRWLockExclusive(lock);
    }
    ~Guard() { ReleaseSRWLockExclusive(lock); }
};
}
using namespace XLogX;

extern "C" bool WriteBuffer_140468500(Record*, size_t, bool);
extern "C" void* Copy_14119E100(void*, const void*, size_t);

struct Segment
{
    byte* data;
    size_t length;
};

static FORCEINLINE int GetSegments(Record* record, size_t size, Segment* segments)
{
    size_t start = record->write;
    size_t mask = record->capacity - 1;
    size_t begin = WideOps::ThroughCarry(start & mask);
    size_t end = (start + size) & mask;
    segments[0].data = record->buffer + begin;
    if (end <= begin && end)
    {
        segments[0].length = record->capacity - begin;
        segments[1].data = record->buffer;
        segments[1].length = size - segments[0].length;
        return 2;
    }
    segments[0].length = size;
    return 1;
}

// @decomp va=0x140468ca0 symbol=Append_140468CA0 status=cleaned name=sub_140468ca0 subsys=engine_core
extern "C" DECOMP_NOINLINE void Append_140468CA0(Record* record, const byte* data, size_t size)
{
    Guard guard(PointerOps::ThroughSimd(record));
    if (record->state == 2)
        return;
    size_t length, bytes;
    if (!record->itemSize)
    {
        length = size + 4;
        bytes = (length + 3) & ~size_t(3);
    }
    else
        bytes = length = size;
    if (!WriteBuffer_140468500(record, bytes, record->state == 0))
        return;
    Segment segments[2];
    int count = GetSegments(record, length, segments);
    if (!record->itemSize)
    {
        const unsigned payloadSize = static_cast<unsigned>(size);
        std::memcpy(segments[0].data, &payloadSize, sizeof(payloadSize));
        segments[0].data += 4;
        segments[0].length -= 4;
    }
    Copy_14119E100(segments[0].data, data, segments[0].length);
    if (count == 2)
        Copy_14119E100(segments[1].data, data + segments[0].length, segments[1].length);
    record->write += bytes;
    record->total += size;
}
