// @decomp-flags /d2SSAOptimizer-
#include <intrin.h>
#include <stddef.h>

#include "tier0/platform.h"

namespace
{
struct Request
{
    u8 pad[0x120];
    int slot;
    u8 reserved;
    bool done;
};
struct FileSlot
{
    u8 pad[63];
    u8 state;
};
struct FileTable
{
    u8 pad[0x4000];
    FileSlot slots[256];
};
extern "C" FileTable g_FileTable_167215200;
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(void*);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(void*);
extern "C" void* g_FileLock_16721D280;
extern "C" int CSOM_MilesAsync_FileStatus_140959060(Request*, int);
}

namespace { struct RequestHandle { Request* request; }; }
// @decomp va=0x1409591d0 symbol=CSOM_MilesAsync_FileCancel_1409591D0 status=cleaned subsys=audio_and_miles
extern "C" DECOMP_NOINLINE int CSOM_MilesAsync_FileCancel_1409591D0(RequestHandle handle)
{
    auto* self = handle.request;
    int index = self->slot;

    if (index == -1)
        return 1;
    if (!self->done)
    {
        u64 slotIndex = u8(index);
        u64 offset;
        _addcarry_u64(0, slotIndex * sizeof(FileSlot), 0, &offset);
        AcquireSRWLockExclusive(&g_FileLock_16721D280);
        auto* table = &g_FileTable_167215200;

        u64 address;
        _addcarry_u64(0, offset, reinterpret_cast<u64>(table), &address);
        auto* slot = reinterpret_cast<FileSlot*>(address + offsetof(FileTable, slots));
        if (slot->state == 1)
            slot->state = 3;
        ReleaseSRWLockExclusive(&g_FileLock_16721D280);
    }
    return CSOM_MilesAsync_FileStatus_140959060(self, -1);
}
