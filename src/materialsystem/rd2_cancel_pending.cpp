// Source Engine materialsystem: CancelPendingRequest implementation.
#include "tier0/platform.h"

namespace
{
struct SRWLock
{
    void* state;
};

struct RequestEntry
{
    byte state;
    byte reserved[63];
};

extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(SRWLock*);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(SRWLock*);
extern "C" SRWLock g_RequestLock_16721D280;
extern "C" RequestEntry g_RequestEntries_16721923F[256];
}

// @decomp va=0x140439870 symbol=CancelPendingRequest_140439870 status=cleaned name=CancelPendingRequest subsys=rendering
extern "C" DECOMP_NOINLINE void CancelPendingRequest_140439870(u32 handle)
{
    AcquireSRWLockExclusive(&g_RequestLock_16721D280);
    RequestEntry& entry = g_RequestEntries_16721923F[handle & 255];
    if (entry.state == 1)
        entry.state = 3;
    ReleaseSRWLockExclusive(&g_RequestLock_16721D280);
}
