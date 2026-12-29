// Tier0 XLog writing and closed state query helpers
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

// @decomp va=0x140469060 symbol=XLog_IsWriting_140469060 status=cleaned name=XLog_IsWriting subsys=engine_core
extern "C" DECOMP_NOINLINE bool XLog_IsWriting_140469060(Record* record)
{
    Guard guard(record);
    return record->state == 0;
}

// @decomp va=0x1404690d0 symbol=XLog_IsClosed_1404690D0 status=cleaned name=XLog_IsClosed subsys=engine_core
extern "C" DECOMP_NOINLINE bool XLog_IsClosed_1404690D0(Record* record)
{
    Guard guard(record);
    return record->state == 2;
}
