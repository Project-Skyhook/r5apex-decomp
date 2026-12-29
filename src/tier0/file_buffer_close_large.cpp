// Tier0 buffered file flush and close routines
#include "tier0/platform.h"

namespace FileBuffer
{
struct Record
{
    byte prefix[0x34];
    int mode;
    byte reserved[0x10];
    void* header;
    size_t length;
    void (*update)(void*, size_t, size_t, void*);
    void* context;
    byte padding[0x18];
    void* file;
    size_t position;
    byte storage[0x18];
    size_t pending;
    byte tail[0x108];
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
using namespace FileBuffer;

// @decomp va=0x140468e10 symbol=Flush_140468E10 status=cleaned name=Flush subsys=engine_core
extern "C" DECOMP_NOINLINE void Flush_140468E10(Record* record)
{
    Guard guard(record);
    if (!record->file)
        Open_1404682E0(record);
    Drain_140468940(record, 0);
    if (record->file)
    {
        WriteHeader_140468230(record);
        FlushFileBuffers(record->file);
        record->pending = 0;
    }
}

// @decomp va=0x140468ec0 symbol=Close_140468EC0 status=cleaned name=Close subsys=engine_core
extern "C" DECOMP_NOINLINE void Close_140468EC0(Record* record)
{
    Guard guard(record);
    Drain_140468940(record, record->mode ? 2 : 1);
    if (record->file)
    {
        WriteHeader_140468230(record);
        CloseHandle(record->file);
        record->file = nullptr;
        record->position = 0;
    }
}
