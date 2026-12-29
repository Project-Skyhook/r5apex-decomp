// Tier0 XLog save routine
#include "tier0/platform.h"

namespace XLogX
{
struct Record
{
    const char* name;
    byte* buffer;
    size_t capacity;
    size_t read, write;
    size_t reserved0;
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
    byte storage[0x10];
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

extern "C" void WriteBuffer_140468500(Record*, size_t, bool);

static FORCEINLINE void CloseFile(Record* record)
{
    if (record->file)
    {
        WriteHeader_140468230(record);
        CloseHandle(record->file);
        record->file = nullptr;
        record->position = 0;
    }
}

// @decomp va=0x140468f70 symbol=Save_140468F70 status=cleaned name=Save subsys=engine_core
extern "C" DECOMP_NOINLINE bool Save_140468F70(Record* record)
{
    Guard guard(record);
    if (record->state != 1)
        return false;
    CloseFile(record);
    Open_1404682E0(record);
    WriteBuffer_140468500(record, record->capacity, true);
    CloseFile(record);
    return true;
}
