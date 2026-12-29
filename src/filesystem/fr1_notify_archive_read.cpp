// Source Engine filesystem: NotifyArchiveRead implementation.
#include "tier0/platform.h"

namespace
{
struct ReadRequest
{
    byte reserved[0x68];
    bool pending;
};

extern "C" byte g_ReadLock_14C199F00[];
extern "C" byte g_ReadCondition_14C199EC0[];
extern "C" int g_PendingReads_14C199F44;
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(void*);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(void*);
extern "C" __declspec(dllimport) void WakeConditionVariable(void*);
}

// @decomp va=0x1403988d0 symbol=NotifyArchiveRead_1403988D0 status=cleaned name=NotifyArchiveRead subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void NotifyArchiveRead_1403988D0(ReadRequest* request, bool pending)
{
    bool signal = false;
    AcquireSRWLockExclusive(g_ReadLock_14C199F00);
    if (g_PendingReads_14C199F44 == 0)
        signal = true;
    ++g_PendingReads_14C199F44;
    request->pending = pending;
    ReleaseSRWLockExclusive(g_ReadLock_14C199F00);
    if (signal)
        WakeConditionVariable(g_ReadCondition_14C199EC0);
}
