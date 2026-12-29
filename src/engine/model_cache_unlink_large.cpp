// Source Engine: Unlinks a record from the CMDLCache tracking structures.
#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct Record
{
    u8 reserved[0x870];
    void* data;
    Record* previous;
    Record* next;
    u16 handle;
};

struct Entry
{
    u8 reserved[0x58];
    Record* first;
    u8 pad[0x20];
    u8 lock[1];
};
struct Slot
{
    u8 reserved[0x10];
    Entry* entry;
};
}

extern "C" Slot* g_modelSlots_14172E0A0;
extern "C" u8 g_modelLock_14172E0C8[];
extern "C" __declspec(dllimport) void EnterCriticalSection(void*);
extern "C" __declspec(dllimport) void LeaveCriticalSection(void*);
extern "C" void Enter_1401E2FB0(void*);
extern "C" void Leave_1401E30A0(void*);

// @decomp va=0x1401e76f0 symbol=ModelCache_UnlinkRecord_1401E76F0 status=cleaned name=CMDLCache::vfunc_44 subsys=engine_core
extern "C" DECOMP_NOINLINE void ModelCache_UnlinkRecord_1401E76F0(void*, Record* record)
{
    u16 handle = record->handle;
    EnterCriticalSection(g_modelLock_14172E0C8);
    Entry* entry = g_modelSlots_14172E0A0[handle].entry;
    LeaveCriticalSection(g_modelLock_14172E0C8);

    Enter_1401E2FB0(entry->lock);
    record->handle = 0xffff;
    if (record->previous)
        record->previous->next = record->next;
    else
        entry->first = record->next;
    if (Record* next = record->next)
        next->previous = record->previous;
    record->data = nullptr;
    u64 lockAddr;
    _addcarry_u64(0, (u64)entry->lock, 0, &lockAddr);
    Leave_1401E30A0((void*)lockAddr);
}
