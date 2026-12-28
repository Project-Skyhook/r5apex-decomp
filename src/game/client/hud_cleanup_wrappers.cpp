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

extern BufferCleanup::Buffer g_buffer_1655B4848;

// @decomp va=0x140950850 symbol=Hud_PurgeBuffer_1655B4848 status=cleaned name=Hud::PurgeBuffer_1655B4848 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void Hud_PurgeBuffer_1655B4848()
{
    BufferCleanup::Purge(g_buffer_1655B4848);
}

extern BufferCleanup::Buffer g_buffer_1655B4A78;

// @decomp va=0x140951800 symbol=Hud_PurgeBuffer_1655B4A78 status=cleaned name=Hud::PurgeBuffer_1655B4A78 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void Hud_PurgeBuffer_1655B4A78()
{
    BufferCleanup::Purge(g_buffer_1655B4A78);
}
