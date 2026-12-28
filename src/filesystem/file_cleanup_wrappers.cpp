// @decomp-flags /d2ssa-sdsu-trees-
#include "tier0/platform.h"

namespace BufferCleanup
{
// CUtlMemory uses a negative grow size for externally owned storage.
struct Buffer
{
    void* data;
    u64 allocationCount;
    s64 growSize;
};

struct IMemAlloc
{
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Free(void* data) = 0;
};

extern IMemAlloc* g_pMemAlloc; // 0x14d40b538
extern IMemAlloc* CreateGlobalMemAlloc(); // 0x140462930

static FORCEINLINE void Purge(Buffer& buffer)
{
    if (buffer.growSize < 0)
        return;

    if (buffer.data)
    {
        if (!g_pMemAlloc)
            g_pMemAlloc = CreateGlobalMemAlloc();
        g_pMemAlloc->Free(buffer.data);
        buffer.data = nullptr;
    }
    buffer.allocationCount = 0;
}
}

extern BufferCleanup::Buffer g_buffer_1635A3BA0;

// @decomp va=0x14038db20 symbol=File_PurgeBuffer_1635A3BA0 status=cleaned name=File::PurgeBuffer_1635A3BA0 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void File_PurgeBuffer_1635A3BA0()
{
    BufferCleanup::Purge(g_buffer_1635A3BA0);
}
