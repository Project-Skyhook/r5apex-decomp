// Source Engine rtech: FS_CloseAsyncFile implementation.
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
extern "C" u64 g_AsyncFiles_167215200[];
extern "C" byte g_AsyncFilePool_16721D200[];
extern "C" byte g_AsyncFileLock_16721D220[];
extern "C" __declspec(dllimport) int CloseHandle(void*);
extern "C" void (*Acquire_141296960)(void*);
extern "C" void (*Release_141296968)(void*);
extern "C" void FreeRequest_140436450(void*, int);
}

// @decomp va=0x140439400 symbol=ReleaseFile_140439400 status=cleaned name=FS_CloseAsyncFile subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void ReleaseFile_140439400(int handle)
{
    const size_t slot = 2 * static_cast<size_t>(handle & 0x3ff);
    auto& users = reinterpret_cast<volatile long*>(&g_AsyncFiles_167215200[slot])[1];
    if (_InterlockedDecrement(&users) <= 0)
    {
        CloseHandle(reinterpret_cast<void*>(g_AsyncFiles_167215200[slot + 1]));
        g_AsyncFiles_167215200[slot + 1] = ~0ull;
        Acquire_141296960(g_AsyncFileLock_16721D220);
        FreeRequest_140436450(g_AsyncFilePool_16721D200, handle & 0x3ff);
        Release_141296968(g_AsyncFileLock_16721D220);
    }
}
