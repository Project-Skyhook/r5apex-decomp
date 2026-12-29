// Source Engine: Copies an indexed client record entry when its identifier matches.
#include "tier0/platform.h"

namespace
{
struct Record
{
    bool active;
    int id;
    u8 data[0x27];
    bool copied;
    u8 tail[0xcc8];
};
struct Slot
{
    int count;
    u8 pad[12];
    Record* records[13];
};
struct Table
{
    u8 pad[0x81d0];
    Slot slots[];
};
}

extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(void*);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(void*);
extern "C" void* g_lock_14C063640;
extern "C" Table g_table_1670FD9D0;

// @decomp va=0x140200ee0 symbol=EngineClient_CopyRecord status=cleaned name=CEngineClient::vfunc_434 subsys=engine_core
extern "C" DECOMP_NOINLINE bool EngineClient_CopyRecord(void*, int index, int id, Record* out)
{
    AcquireSRWLockExclusive(&g_lock_14C063640);
    for (int i = 0; i < g_table_1670FD9D0.slots[index].count; ++i)
    {
        Record* record = g_table_1670FD9D0.slots[index].records[i];
        if (record->active && record->id == id)
        {
            *out = *record;
            out->copied = true;
            ReleaseSRWLockExclusive(&g_lock_14C063640);
            return true;
        }
    }
    ReleaseSRWLockExclusive(&g_lock_14C063640);
    return false;
}
