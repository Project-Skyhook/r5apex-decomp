// @decomp-flags /GA
#include "tier0/platform.h"
#include <intrin.h>

struct AsyncFileEntry
{
    u32 id;
    volatile long refCount;
    void* handle;
};
extern "C" AsyncFileEntry g_FileEntries_167215200[];

namespace AsyncFileRefCount
{

// Atomically increments the reference count on async file table slot (slot & 0x3FF).
// @decomp va=0x1404393e0 symbol=FS_AddRefAsyncEntry_1404393E0 status=cleaned name=FS_AddRefAsyncEntry subsys=rendering
extern "C" void FS_AddRefAsyncEntry_1404393E0(u32 slot)
{
    _InterlockedIncrement(&g_FileEntries_167215200[slot & 0x3FFu].refCount);
}

} // namespace AsyncFileRefCount
