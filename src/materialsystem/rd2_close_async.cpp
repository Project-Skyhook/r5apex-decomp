// Source Engine materialsystem: CloseAsyncRequest implementation.
#include "tier0/platform.h"

namespace
{
struct SRWLock
{
    void* state;
};
struct FixedArray;
struct AsyncRequest
{
    byte reserved[12];
    u32 file;
    byte padding[46];
    volatile byte closeFile;
    byte state;
};

extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(SRWLock*);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(SRWLock*);
extern "C" AsyncRequest g_AsyncRequests_167215200[512];
extern "C" SRWLock g_AsyncLock_16721D280;
extern "C" SRWLock g_FreeRequestsLock_16721D260;
extern "C" FixedArray g_FreeRequests_16721D240;
extern "C" void Mat_WaitSlotReady(u32);
extern "C" void FS_CloseAsyncFile(u32);
extern "C" void RFixedArray_FreeSlot(FixedArray*, u32);
}

// @decomp va=0x1404398b0 symbol=CloseAsyncRequest_1404398B0 status=cleaned name=CloseAsyncRequest subsys=rendering
extern "C" DECOMP_NOINLINE void CloseAsyncRequest_1404398B0(u32 handle)
{
    const s64 offset = static_cast<s64>(static_cast<u8>(handle)) * sizeof(AsyncRequest);
    AcquireSRWLockExclusive(&g_AsyncLock_16721D280);
    AsyncRequest& request = *reinterpret_cast<AsyncRequest*>(reinterpret_cast<byte*>(g_AsyncRequests_167215200 + 256) + offset);
    if (request.state == 1)
        request.state = 3;
    ReleaseSRWLockExclusive(&g_AsyncLock_16721D280);
    Mat_WaitSlotReady(handle);
    if (request.closeFile)
    {
        FS_CloseAsyncFile(request.file);
        AcquireSRWLockExclusive(&g_FreeRequestsLock_16721D260);
        RFixedArray_FreeSlot(&g_FreeRequests_16721D240, static_cast<u32>(offset >> 6));
        ReleaseSRWLockExclusive(&g_FreeRequestsLock_16721D260);
    }
}
